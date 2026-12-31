/*
 * Copyright (C) 2026 Johan Dykstrom
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * core.c - Core functions of the JCC BASIC standard library
 *
 * See jccbas/core.h for the public API. The platform helpers at the top of
 * this file are static, so the library exports nothing but the public API.
 */

/* Request POSIX.1-2008 visibility, so glibc declares nanosleep() and
 * localtime_r() under -std=c11. macOS does not need this (its headers are
 * permissive), but it is harmless there and on MinGW. Must be defined before
 * any system header is included. */
#define _POSIX_C_SOURCE 200809L

#include "jccbas/core.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>
#endif

#include "mem_util.h"
#include "stdin_util.h"

// ---- Platform helpers ----

// Returns true if a key has been pressed, without waiting for one.
static bool key_pressed(void) {
#ifdef _WIN32
  return _kbhit();
#else
  bas_unbuffer_stdin();
  // Check if stdin is a terminal
  if (!isatty(STDIN_FILENO)) {
    // Not a terminal - use select() directly without terminal manipulation
    struct timeval tv = {0, 0};
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    return select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv) > 0;
  }

  struct termios oldt, newt;

  if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
    return false;  // Failed to get terminal attributes
  }

  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  struct timeval tv = {0, 0};
  fd_set readfds;
  FD_ZERO(&readfds);
  FD_SET(STDIN_FILENO, &readfds);

  int result = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  return result > 0;
#endif
}

// Reads a character from the keyboard without echo.
static int read_key(void) {
#ifdef _WIN32
  return _getch();
#else
  bas_unbuffer_stdin();
  if (!isatty(STDIN_FILENO)) {
    return getchar();
  }

  struct termios oldt, newt;
  int ch;

  if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
    return getchar();
  }
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  ch = getchar();

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  return ch;
#endif
}

// Sleeps for the specified number of milliseconds.
static void sleep_millis(unsigned int milliseconds) {
#ifdef _WIN32
  Sleep(milliseconds);
#else
  // usleep() was removed in POSIX.1-2008, so glibc hides it under -std=c11
  struct timespec ts = {milliseconds / 1000, (milliseconds % 1000) * 1000000L};
  nanosleep(&ts, NULL);
#endif
}

// Fills t with the current local time, and returns the millisecond component.
static unsigned system_time(struct tm *t) {
#ifdef _WIN32
  return _getsystime(t);
#else
  struct timeval tv;
  gettimeofday(&tv, NULL);
  localtime_r(&tv.tv_sec, t);
  return tv.tv_usec / 1000; // Convert microseconds to milliseconds
#endif
}

// Gets the current cursor position (1-based coordinates).
// Returns true on success, false on failure.
// On success, *row and *col are set to the cursor position.
// On failure, *row and *col are set to 1.
static bool cursor_position(int *row, int *col) {
  // Set default values
  *row = 1;
  *col = 1;

#ifdef _WIN32
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
    *row = csbi.dwCursorPosition.Y + 1;
    *col = csbi.dwCursorPosition.X + 1;
    return true;
  }
  return false;
#else
  // Check if stdout is a terminal
  if (!isatty(STDOUT_FILENO)) {
    return false;
  }

  struct termios oldt, newt;

  // Save current terminal settings
  if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
    return false;
  }

  // Set terminal to raw mode for reading response
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  // Query cursor position using ANSI escape sequence
  // Send: ESC[6n (Device Status Report)
  // Response: ESC[row;colR
  printf("\033[6n");
  fflush(stdout);

  char buf[32];
  int i = 0;
  char ch;

  // Read response
  while (i < (int)sizeof(buf) - 1) {
    if (read(STDIN_FILENO, &ch, 1) != 1) {
      break;
    }
    buf[i++] = ch;
    if (ch == 'R') {
      break;
    }
  }
  buf[i] = '\0';

  // Restore terminal settings
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  // Parse response: ESC[row;colR
  if (i > 2 && buf[0] == '\033' && buf[1] == '[') {
    if (sscanf(buf + 2, "%d;%d", row, col) == 2) {
      return true;
    }
  }

  // Reset to defaults on parse failure
  *row = 1;
  *col = 1;
  return false;
#endif
}

// ---- Keyboard and screen ----

char *bas_inkey() {
  if (key_pressed()) {
    char *result = bas_malloc(2);
    result[0] = read_key();
    result[1] = 0;
    return result;
  } else {
    char *result = bas_malloc(1);
    result[0] = 0;
    return result;
  }
}

int64_t bas_pos_i64(int64_t dummy) {
  (void)dummy;
  int row, col;
  cursor_position(&row, &col);
  return (int64_t)col;
}

int64_t bas_csrlin() {
  int row, col;
  cursor_position(&row, &col);
  return (int64_t)row;
}

// ---- Date and time ----

char *bas_date() {
  struct tm t;
  system_time(&t);

  int length = snprintf(0, 0, "%02d-%02d-%04d", t.tm_mon + 1, t.tm_mday, t.tm_year + 1900);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "%02d-%02d-%04d", t.tm_mon + 1, t.tm_mday, t.tm_year + 1900);
  return result;
}

char *bas_time() {
  struct tm t;
  system_time(&t);

  int length = snprintf(0, 0, "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  return result;
}

// Returns the number of seconds since midnight, with millisecond precision
static double seconds_since_midnight(void) {
  struct tm t;
  unsigned millis = system_time(&t);
  return t.tm_hour * 60 * 60 + t.tm_min * 60 + t.tm_sec + millis / 1000.0;
}

float bas_timer() {
  return (float) seconds_since_midnight();
}

void bas_sleep_f64(const double seconds) {
  // Empty keyboard buffer
  while (key_pressed()) {
    read_key();
  }

  if (seconds == 0.0) {
    // Loop until a key has been pressed
    while (!key_pressed()) {
      sleep_millis(100);
    }

  } else if (seconds < 0.05) {
    // If time is less than 50 millis, don't bother checking for keypress
    sleep_millis((unsigned int) (seconds * 1000.0));

  } else {
    const double start = seconds_since_midnight();
    // Loop until the time is up, or a key has been pressed
    while (seconds_since_midnight() - start < seconds) {
      sleep_millis(10);
      if (key_pressed()) {
        break;
      }
    }
  }
}

// ---- Random numbers ----

// The algorithm is the 24-bit linear congruential generator used by
// QuickBASIC 4.5: seed = (seed * 16598013 + 12820163) mod 2^24.
// RND returns seed / 2^24.

#define RND_MULTIPLIER 16598013u
#define RND_INCREMENT 12820163u
#define RND_MASK 0xFFFFFFu
#define RND_MODULUS 16777216.0f

// The current seed, initialized to the same value as in QuickBASIC 4.5
static uint32_t seed = 327680u;

void bas_randomize_f64(double n) {
  // Use the high 32 bits of the double, folded into 16 bits,
  // as the middle 16 bits of the seed, and keep the low byte
  uint64_t bits;
  memcpy(&bits, &n, sizeof(bits));
  uint32_t m = (uint32_t) (bits >> 32);
  m ^= m >> 16;
  seed = ((m & 0xFFFFu) << 8) | (seed & 0xFFu);
}

float bas_rnd() {
  return bas_rnd_f32(1.0f);
}

float bas_rnd_f32(float n) {
  if (n < 0.0f) {
    // Use the bits of the single precision float as the new seed
    uint32_t m;
    memcpy(&m, &n, sizeof(m));
    seed = (m & RND_MASK) + (m >> 24);
  }

  if (n != 0.0f) {
    seed = (seed * RND_MULTIPLIER + RND_INCREMENT) & RND_MASK;
  }

  return seed / RND_MODULUS;
}

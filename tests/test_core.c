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

/* Request POSIX.1-2008 visibility so localtime_r() is declared in <time.h>
 * under -std=c11 on glibc. Must precede every system header include. */
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#ifndef _WIN32
#include <sys/wait.h>
#endif

#include "assert.h"
#include "jccbas.h"

// ---- Random numbers ----

#define MAX_NUMBERS 100000
#define DELTA (MAX_NUMBERS / 100.0)

// Converts a 24-bit seed to the number RND returns for that seed
#define SEED_TO_RND(seed) ((seed) / 16777216.0f)

// Expected values below come from the QuickBASIC 4.5 algorithm. The golden
// tests must run first, and in order, because they depend on the initial seed.

static void rndZeroShouldReturnInitialSeed(void) {
  assert_equals_f32_f32(SEED_TO_RND(327680), bas_rnd_f32(0.0f));
}

static void rndShouldReturnQuickBasicSequence(void) {
  assert_equals_f32_f32(SEED_TO_RND(11837123), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(8949370), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(9722709), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(4858052), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(5065847), bas_rnd());
}

static void rndNegativeShouldReturnQuickBasicSequence(void) {
  assert_equals_f32_f32(SEED_TO_RND(3758214), bas_rnd_f32(-1.0f));
  assert_equals_f32_f32(SEED_TO_RND(601393), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(1448752), bas_rnd());
}

static void randomizeShouldReturnQuickBasicSequence(void) {
  bas_rnd_f32(-1.0f);
  bas_randomize_f64(10);
  assert_equals_f32_f32(SEED_TO_RND(2410801), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(3360560), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(8554803), bas_rnd());

  bas_rnd_f32(-1.0f);
  bas_randomize_f64(-5);
  assert_equals_f32_f32(SEED_TO_RND(6617393), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(3323696), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(4471091), bas_rnd());

  bas_rnd_f32(-1.0f);
  bas_randomize_f64(1234.5);
  assert_equals_f32_f32(SEED_TO_RND(4291633), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(6893104), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(3986483), bas_rnd());

  assert_equals_f32_f32(SEED_TO_RND(9870467), bas_rnd_f32(-3.5f));
}

static void randomizeTwiceShouldKeepLowByteOfSeed(void) {
  bas_randomize_f64(10);
  assert_equals_f32_f32(SEED_TO_RND(2948410), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(13766421), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(1049988), bas_rnd());

  bas_randomize_f64(10);
  assert_equals_f32_f32(SEED_TO_RND(2769207), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(15890206), bas_rnd());
  assert_equals_f32_f32(SEED_TO_RND(3551593), bas_rnd());
}

static void randomNumbersShouldBeRandom(void) {
  bas_randomize_f64(bas_timer());
  float a = bas_rnd();
  float b = bas_rnd();
  float c = bas_rnd();
  assert_not_equals_f32_f32(a, b);
  assert_not_equals_f32_f32(a, c);
  assert_not_equals_f32_f32(b, c);
}

static void sameSeedShouldGiveSameNumbers(void) {
  static float random_numbers1[MAX_NUMBERS];
  static float random_numbers2[MAX_NUMBERS];

  bas_rnd_f32(-1.0f);
  bas_randomize_f64(10);
  for (int i = 0; i < MAX_NUMBERS; i++) {
    random_numbers1[i] = bas_rnd();
  }

  bas_rnd_f32(-1.0f);
  bas_randomize_f64(10);
  for (int i = 0; i < MAX_NUMBERS; i++) {
    random_numbers2[i] = bas_rnd();
  }

  assert_array_equals_f32_f32(random_numbers1, random_numbers2, MAX_NUMBERS);
}

static void differentSeedShouldGiveDifferentNumbers(void) {
  static float random_numbers1[MAX_NUMBERS];
  static float random_numbers2[MAX_NUMBERS];

  bas_randomize_f64(10);
  for (int i = 0; i < MAX_NUMBERS; i++) {
    random_numbers1[i] = bas_rnd();
  }

  bas_randomize_f64(20);
  for (int i = 0; i < MAX_NUMBERS; i++) {
    random_numbers2[i] = bas_rnd();
  }

  assert_array_not_equals_f32_f32(random_numbers1, random_numbers2, MAX_NUMBERS);
}

static void numbersShouldBeEquallyProbable(void) {
  int bound = 7;
  int count[7] = {0};

  bas_randomize_f64(bas_timer());
  for (int i = 0; i < MAX_NUMBERS; i++) {
    count[(int) (bas_rnd() * bound)]++;
  }

  double expected = (double) MAX_NUMBERS / bound;
  for (int i = 0; i < bound; i++) {
    assert_equals_f64_f64_f64(expected, count[i], DELTA);
  }
}

static void seedEqZeroShouldReturnLastNumber(void) {
  bas_randomize_f64(bas_timer());
  float expected = bas_rnd();
  assert_equals_f32_f32(expected, bas_rnd_f32(0.0f));
  assert_equals_f32_f32(expected, bas_rnd_f32(0.0f));
  assert_equals_f32_f32(expected, bas_rnd_f32(0.0f));
}

static void seedGtZeroShouldReturnNextNumber(void) {
  bas_randomize_f64(bas_timer());
  float unexpected = bas_rnd();
  assert_not_equals_f32_f32(unexpected, bas_rnd_f32(1.0f));
}

static void seedLtZeroShouldReseedRNG(void) {
  bas_randomize_f64(bas_timer());
  bas_rnd();
  assert_equals_f32_f32(SEED_TO_RND(3758214), bas_rnd_f32(-1.0f));
  bas_rnd();
  assert_equals_f32_f32(SEED_TO_RND(3758214), bas_rnd_f32(-1.0f));
}

static void allNumbersShouldBeInValidRange(void) {
  bas_randomize_f64(bas_timer());
  bool all_in_range = true;
  for (int i = 0; i < MAX_NUMBERS; i++) {
    float value = bas_rnd();
    if (value < 0.0 || value >= 1.0) {
      all_in_range = false;
      break;
    }
  }
  assert_true_bool(all_in_range);
}

static void test_randomize_rnd(void) {
  rndZeroShouldReturnInitialSeed();
  rndShouldReturnQuickBasicSequence();
  rndNegativeShouldReturnQuickBasicSequence();
  randomizeShouldReturnQuickBasicSequence();
  randomizeTwiceShouldKeepLowByteOfSeed();
  randomNumbersShouldBeRandom();
  sameSeedShouldGiveSameNumbers();
  differentSeedShouldGiveDifferentNumbers();
  numbersShouldBeEquallyProbable();
  seedEqZeroShouldReturnLastNumber();
  seedGtZeroShouldReturnNextNumber();
  seedLtZeroShouldReseedRNG();
  allNumbersShouldBeInValidRange();
}

// ---- Date and time ----

static void test_timer(void) {
  float time0 = bas_timer();
  float time1 = bas_timer();

  assert_true_bool(time0 > 0.0);
  assert_true_bool(time1 > 0.0);

  assert_true_bool(time1 >= time0);
}

static void test_date_time(void) {
  // Get current system time for comparison
  time_t now = time(NULL);
  struct tm local_time;
#ifdef _WIN32
  localtime_s(&local_time, &now);
#else
  localtime_r(&now, &local_time);
#endif

  // Test bas_date()
  char *actual = bas_date();
  assert_equals_i64_i64(10, strlen(actual));
  assert_true_bool(actual[2] == '-');
  assert_true_bool(actual[5] == '-');

  // Parse the date string (format: MM-DD-YYYY) and verify it matches system date
  int month, day, year;
  int parsed = sscanf(actual, "%d-%d-%d", &month, &day, &year);
  assert_equals_i64_i64(3, parsed);

  assert_equals_i64_i64(local_time.tm_mon + 1, month);
  assert_equals_i64_i64(local_time.tm_mday, day);
  assert_equals_i64_i64(local_time.tm_year + 1900, year);

  free(actual);

  // Test bas_time()
  actual = bas_time();
  assert_equals_i64_i64(8, strlen(actual));
  assert_true_bool(actual[2] == ':');
  assert_true_bool(actual[5] == ':');

  // Parse the time string (format: HH:MM:SS) and verify it matches system time
  int hour, min, sec;
  parsed = sscanf(actual, "%d:%d:%d", &hour, &min, &sec);
  assert_equals_i64_i64(3, parsed);

  // Verify the time matches the current system time (within 2 seconds tolerance)
  // This accounts for the time between getting system time and calling bas_time()
  int expected_total_sec = local_time.tm_hour * 3600 + local_time.tm_min * 60 + local_time.tm_sec;
  int actual_total_sec = hour * 3600 + min * 60 + sec;
  int diff = actual_total_sec - expected_total_sec;

  // Allow for small time differences (up to 2 seconds)
  assert_true_bool(diff >= 0 && diff <= 2);

  free(actual);
}

static void test_sleep(void) {
  // Skip test if stdin is not a terminal (e.g., in CI/automation environments)
  // because bas_sleep_f64 checks for keyboard input which requires a terminal
  if (!isatty(STDIN_FILENO)) {
    printf("Skipping test_sleep: stdin is not a terminal\n");
    return;
  }

  // A float timer value late in the day is off by up to about 4 ms
  const float tolerance = 0.01f;
  float start, stop;

  start = bas_timer();
  bas_sleep_f64(0.1);
  stop = bas_timer();
  assert_true_bool(stop - start >= 0.1f - tolerance);
  assert_true_bool(stop - start < 0.2f);

  start = bas_timer();
  bas_sleep_f64(0.5);
  stop = bas_timer();
  assert_true_bool(stop - start >= 0.5f - tolerance);
  assert_true_bool(stop - start < 0.6f);
}

// ---- Keyboard and screen ----

static void should_not_wait(void) {
  char *actual = bas_inkey();
  assert_equals_str_str("", actual);
  free(actual);
}

static void test_inkey(void) {
  // Skip test if stdin is not a terminal (e.g., in CI/automation environments)
  if (!isatty(STDIN_FILENO)) {
    printf("Skipping test_inkey: stdin is not a terminal\n");
    return;
  }

  should_not_wait();
}

#ifndef _WIN32
static void run_with_piped_stdin(const char *input, void (*fn)(void)) {
  int fds[2];
  assert_true_bool(pipe(fds) == 0);
  size_t len = strlen(input);
  assert_true_bool(write(fds[1], input, len) == (ssize_t)len);

  fflush(stdout);
  pid_t pid = fork();
  assert_true_bool(pid >= 0);
  if (pid == 0) {
    dup2(fds[0], STDIN_FILENO);
    close(fds[0]);
    // Keep fds[1] open in the parent (close in child) so the pipe does not
    // signal EOF immediately after the buffered bytes are consumed.
    close(fds[1]);
    fn();
    fflush(stdout);
    _exit(0);
  }

  close(fds[0]);
  int status = 0;
  assert_true_bool(waitpid(pid, &status, 0) == pid);
  close(fds[1]);
  assert_true_bool(WIFEXITED(status) && WEXITSTATUS(status) == 0);
}

static void assert_inkey_eq(const char *expected) {
  char *actual = bas_inkey();
  assert_equals_str_str(expected, actual);
  free(actual);
}

static void check_inkey_after_read_line_pipe(void) {
  char *first = bas_read_line();
  assert_equals_str_str("go", first);
  free(first);

  assert_inkey_eq("s");
  assert_inkey_eq("t");
  assert_inkey_eq("o");

  char *second = bas_read_line();
  assert_equals_str_str("p", second);
  free(second);

  assert_inkey_eq("");
}

static void check_inkey_multiple_chars_pipe(void) {
  assert_inkey_eq("a");
  assert_inkey_eq("b");
  assert_inkey_eq("c");
  assert_inkey_eq("");
}

static void check_sleep_drains_buffered_pipe(void) {
  char *first = bas_read_line();
  assert_equals_str_str("go", first);
  free(first);

  bas_sleep_f64(0.05);
  assert_inkey_eq("");
}

static void test_inkey_piped(void) {
  run_with_piped_stdin("go\nstop\n", check_inkey_after_read_line_pipe);
  run_with_piped_stdin("abc", check_inkey_multiple_chars_pipe);
  run_with_piped_stdin("go\nstop\n", check_sleep_drains_buffered_pipe);
}
#endif

static void should_return_column_at_start(void) {
  // At the start of a line, POS should return 1
  printf("\n");
  fflush(stdout);
  int64_t actual = bas_pos_i64(0);
  assert_equals_i64_i64(1, actual);
}

static void should_return_column_after_text(void) {
  // After printing 5 characters, POS should return 6
  printf("\nHello");
  fflush(stdout);
  int64_t actual = bas_pos_i64(0);
  assert_equals_i64_i64(6, actual);
}

static void should_ignore_parameter(void) {
  // The parameter should be ignored
  printf("\n");
  fflush(stdout);
  int64_t actual1 = bas_pos_i64(0);
  int64_t actual2 = bas_pos_i64(99);
  assert_equals_i64_i64(actual1, actual2);
}

static void test_pos(void) {
  // Skip test if stdout is not a terminal (e.g., in CI/automation environments)
  if (!isatty(STDOUT_FILENO)) {
    printf("Skipping test_pos: stdout is not a terminal\n");
    return;
  }

  should_return_column_at_start();
  should_return_column_after_text();
  should_ignore_parameter();

  printf("\n");
}

static void should_return_positive_row(void) {
  // CSRLIN should always return a positive row number
  int64_t actual = bas_csrlin();
  assert_true_bool(actual > 0);
}

static void should_increase_after_newline(void) {
  // CSRLIN should increase by 1 after printing a newline
  int64_t row1 = bas_csrlin();
  printf("\n");
  fflush(stdout);
  int64_t row2 = bas_csrlin();
  // Note: If terminal scrolls, row might stay the same instead of increasing
  // So we just check that row2 is still positive and >= row1
  assert_true_bool(row2 >= row1);
}

static void test_csrlin(void) {
  // Skip test if stdout is not a terminal (e.g., in CI/automation environments)
  if (!isatty(STDOUT_FILENO)) {
    printf("Skipping test_csrlin: stdout is not a terminal\n");
    return;
  }

  should_return_positive_row();
  should_increase_after_newline();

  printf("\n");
}

int main(void) {
  // Must run first, because the golden tests depend on the initial seed
  test_randomize_rnd();
  test_timer();
  test_date_time();
  test_sleep();
  test_inkey();
#ifndef _WIN32
  test_inkey_piped();
#endif
  test_pos();
  test_csrlin();
  return 0;
}

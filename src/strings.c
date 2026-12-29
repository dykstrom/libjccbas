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
 * strings.c - String functions of the JCC BASIC standard library
 *
 * See jccbas/strings.h for the public API.
 */

#include "jccbas/strings.h"

#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mem_util.h"

// ---- Helpers ----

// Returns a new, empty string. Never a shared constant, because the caller
// frees whatever it gets.
static char *empty_string(void) {
  char *result = bas_malloc(1);
  result[0] = '\0';
  return result;
}

// ---- Concatenation ----

char *bas_add_str_str(const char *s1, const char *s2) {
  size_t len1 = strlen(s1);
  size_t len2 = strlen(s2);

  char *result = bas_malloc(len1 + len2 + 1);
  strcpy(result, s1);
  strcat(result, s2);

  return result;
}

// ---- Substrings ----

char *bas_left_str_i64(const char *s, int64_t n) {
  if (n < 0) {
    printf("Error: Illegal function call: left$(\"%s\", %" PRId64 ")", s, n);
    exit(1);
  }

  if (n == 0) {
    return empty_string();
  }

  size_t len = strlen(s);
  size_t copy_len = (size_t)n < len ? (size_t)n : len;

  char *result = bas_malloc(copy_len + 1);
  strncpy(result, s, copy_len);
  result[copy_len] = '\0';

  return result;
}

char *bas_right_str_i64(const char *s, int64_t n) {
  if (n < 0) {
    printf("Error: Illegal function call: right$(\"%s\", %" PRId64 ")", s, n);
    exit(1);
  }

  if (n == 0) {
    return empty_string();
  }

  size_t len = strlen(s);
  size_t copy_len = (size_t)n < len ? (size_t)n : len;
  size_t start_pos = len - copy_len;

  char *result = bas_malloc(copy_len + 1);
  strcpy(result, s + start_pos);

  return result;
}

// Internal helper function that performs the actual substring extraction.
// Parameters:
//   s: the string to extract from
//   start: 1-based start position (assumed to be >= 1)
//   length: number of characters to extract, or -1 to extract to end of string
// Returns a newly allocated string containing the substring.
static char *mid_impl(const char *s, int64_t start, int64_t length) {
  size_t len = strlen(s);

  // If start is beyond the string length, return empty string
  if ((size_t)start > len) {
    return empty_string();
  }

  // Convert 1-based to 0-based index
  size_t start_index = (size_t)(start - 1);
  size_t remaining = len - start_index;

  // Calculate copy length
  size_t copy_len;
  if (length < 0) {
    // Extract to end of string
    copy_len = remaining;
  } else if ((size_t)length < remaining) {
    copy_len = (size_t)length;
  } else {
    copy_len = remaining;
  }

  char *result = bas_malloc(copy_len + 1);
  if (copy_len > 0) {
    strncpy(result, s + start_index, copy_len);
  }
  result[copy_len] = '\0';
  return result;
}

char *bas_mid_str_i64(const char *s, int64_t start) {
  if (start < 1) {
    printf("Error: Illegal function call: mid$(\"%s\", %" PRId64 ")", s, start);
    exit(1);
  }

  return mid_impl(s, start, -1);
}

char *bas_mid_str_i64_i64(const char *s, int64_t start, int64_t length) {
  if (start < 1) {
    printf("Error: Illegal function call: mid$(\"%s\", %" PRId64 ", %" PRId64 ")", s, start, length);
    exit(1);
  }

  if (length < 0) {
    printf("Error: Illegal function call: mid$(\"%s\", %" PRId64 ", %" PRId64 ")", s, start, length);
    exit(1);
  }

  if (length == 0) {
    return empty_string();
  }

  return mid_impl(s, start, length);
}

char *bas_ltrim_str(const char *s) {
  while ((s[0] != 0) && isspace(s[0])) {
    s++;
  }
  char *result = bas_malloc(strlen(s) + 1);
  return strcpy(result, s);
}

char *bas_rtrim_str(const char *s) {
  int index = strlen(s) - 1;

  // Walk backwards from the end while we only see whitespace
  while ((index >= 0) && isspace(s[index])) {
    index--;
  }

  // index is now length of substring - 1 (for empty strings it is -1)
  char *result = bas_malloc(index + 2);

  if (index != -1) {
    strncpy(result, s, index + 1);
  }

  result[index + 1] = 0;
  return result;
}

// ---- Writing in place ----

// Returns the length of s, or max if s is longer than that.
static size_t min_length(const char *s, int64_t max) {
  size_t len = strlen(s);
  return len < (size_t)max ? len : (size_t)max;
}

// The functions below use memmove, and copy before they fill, because src may
// be the same buffer as dst.

void bas_lset(char *dst, int64_t len, const char *src) {
  size_t copy_len = min_length(src, len);

  memmove(dst, src, copy_len);
  memset(dst + copy_len, ' ', (size_t)len - copy_len);
}

void bas_rset(char *dst, int64_t len, const char *src) {
  size_t copy_len = min_length(src, len);
  size_t fill_len = (size_t)len - copy_len;

  memmove(dst + fill_len, src, copy_len);
  memset(dst, ' ', fill_len);
}

void bas_mid_set(char *dst, int64_t dst_len, int64_t start, int64_t length, const char *src) {
  if (start < 1 || start > dst_len || length < 0) {
    printf("Error: Illegal function call: mid$(\"%s\", %" PRId64 ", %" PRId64 ")", dst, start, length);
    exit(1);
  }

  int64_t remaining = dst_len - start + 1;
  int64_t max_len = length < remaining ? length : remaining;

  memmove(dst + start - 1, src, min_length(src, max_len));
}

// ---- Searching ----

// Internal helper function that performs the actual substring search.
// Parameters:
//   s1: the string to search in
//   s2: the string to search for
//   start: 1-based start position (assumed to be >= 1)
// Returns the 1-based position of the first occurrence, or 0 if not found.
static int64_t instr_impl(const char *s1, const char *s2, int64_t start) {
  size_t len1 = strlen(s1);
  size_t len2 = strlen(s2);

  // If s2 is empty, return start position
  if (len2 == 0) {
    return start;
  }

  // If s1 is empty or start is beyond s1 length, return 0
  if (len1 == 0 || (size_t)start > len1) {
    return 0;
  }

  // Convert 1-based to 0-based index
  size_t start_index = (size_t)(start - 1);

  // Search for s2 in s1 starting from start_index
  const char *found = strstr(s1 + start_index, s2);

  if (found == NULL) {
    return 0;
  }

  // Calculate 1-based position
  return (int64_t)(found - s1) + 1;
}

int64_t bas_instr_str_str(const char *s1, const char *s2) {
  return instr_impl(s1, s2, 1);
}

int64_t bas_instr_i64_str_str(int64_t start, const char *s1, const char *s2) {
  if (start < 1) {
    printf("Error: Illegal function call: instr(%" PRId64 ", \"%s\", \"%s\")", start, s1, s2);
    exit(1);
  }

  return instr_impl(s1, s2, start);
}

// ---- Case conversion ----

char *bas_lcase_str(const char *s) {
  size_t len = strlen(s);
  char *result = bas_malloc(len + 1);

  for (size_t i = 0; i < len; i++) {
    result[i] = tolower((unsigned char)s[i]);
  }
  result[len] = '\0';

  return result;
}

char *bas_ucase_str(const char *s) {
  size_t len = strlen(s);
  char *result = bas_malloc(len + 1);

  for (size_t i = 0; i < len; i++) {
    result[i] = toupper((unsigned char)s[i]);
  }
  result[len] = '\0';

  return result;
}

// ---- Building strings ----

char *bas_chr_i64(int64_t code) {
  if (code < 0 || code > 255) {
    printf("Error: Illegal function call: chr$(%" PRId64 ")", code);
    exit(1);
  }

  char *result = bas_malloc(2);
  result[0] = code;
  result[1] = 0;
  return result;
}

char *bas_space_i64(int64_t n) {
  if (n < 0 || n > 32767) {
    printf("Error: Illegal function call: space$(%" PRId64 ")", n);
    exit(1);
  }

  char *result = bas_malloc(n + 1);
  memset(result, ' ', n);
  result[n] = 0;
  return result;
}

char *bas_string_i64_i64(int64_t len, int64_t code) {
  if (len < 0 || code < 0 || code > 255) {
    printf("Error: Illegal function call: string$(%" PRId64 ", %" PRId64 ")", len, code);
    exit(1);
  }

  char *result = bas_malloc(len + 1);
  memset(result, code, len);
  result[len] = 0;
  return result;
}

char *bas_string_i64_str(int64_t len, const char *s) {
  if (len < 0 || strlen(s) < 1) {
    printf("Error: Illegal function call: string$(%" PRId64 ", \"%s\")", len, s);
    exit(1);
  }

  char *result = bas_malloc(len + 1);
  memset(result, s[0], len);
  result[len] = 0;
  return result;
}

// ---- Number formatting ----

char *bas_str_i64(int64_t number) {
  int length = snprintf(0, 0, "% " PRId64, number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "% " PRId64, number);
  return result;
}

char *bas_str_i32(int32_t number) {
  int length = snprintf(0, 0, "% " PRId32, number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "% " PRId32, number);
  return result;
}

char *bas_str_f64(double number) {
  int length = snprintf(0, 0, "% f", number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "% f", number);
  return result;
}

char *bas_str_f32(float number) {
  int length = snprintf(0, 0, "% f", number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "% f", number);
  return result;
}

char *bas_hex_i64(int64_t number) {
  int length = snprintf(0, 0, "%" PRIX64, number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "%" PRIX64, number);
  return result;
}

char *bas_hex_i32(int32_t number) {
  int length = snprintf(0, 0, "%" PRIX32, (uint32_t) number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "%" PRIX32, (uint32_t) number);
  return result;
}

char *bas_oct_i64(int64_t number) {
  int length = snprintf(0, 0, "%" PRIo64, number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "%" PRIo64, number);
  return result;
}

char *bas_oct_i32(int32_t number) {
  int length = snprintf(0, 0, "%" PRIo32, (uint32_t) number);
  char *result = bas_malloc(length + 1);
  snprintf(result, length + 1, "%" PRIo32, (uint32_t) number);
  return result;
}

// ---- Binary conversion ----

char *bas_mkd_f64(double number) {
  char *result = bas_malloc(9);
  memcpy(result, &number, 8);
  result[8] = 0;
  return result;
}

double bas_cvd_str(const char *s) {
  double result;
  memcpy(&result, s, 8);
  return result;
}

char *bas_mks_f32(float number) {
  char *result = bas_malloc(5);
  memcpy(result, &number, 4);
  result[4] = 0;
  return result;
}

float bas_cvs_str(const char *s) {
  float result;
  memcpy(&result, s, 4);
  return result;
}

char *bas_mki_i64(int64_t number) {
  char *result = bas_malloc(9);
  memcpy(result, &number, 8);
  result[8] = 0;
  return result;
}

int64_t bas_cvi_str(const char *s) {
  int64_t result;
  memcpy(&result, s, 8);
  return result;
}

char *bas_mkl_i32(int32_t number) {
  char *result = bas_malloc(5);
  memcpy(result, &number, 4);
  result[4] = 0;
  return result;
}

int32_t bas_cvl_str(const char *s) {
  int32_t result;
  memcpy(&result, s, 4);
  return result;
}

// ---- Command line ----

// The command line returned by bas_command, or NULL if not initialized
static char *cached_command_line = NULL;

void bas_init_command_line(int argc, char *argv[]) {
  free(cached_command_line);

  if (argc <= 1 || argv == NULL) {
    cached_command_line = empty_string();
    return;
  }

  // Skip argv[0], the program name, like QuickBASIC does
  size_t total_len = 0;
  for (int i = 1; i < argc; i++) {
    total_len += strlen(argv[i]) + 1; // Argument plus a space or the terminator
  }

  char *line = bas_malloc(total_len);
  char *p = line;
  for (int i = 1; i < argc; i++) {
    if (i > 1) {
      *p++ = ' ';
    }
    size_t len = strlen(argv[i]);
    memcpy(p, argv[i], len);
    p += len;
  }
  *p = '\0';

  // QuickBASIC converts all letters to upper case
  for (p = line; *p != '\0'; p++) {
    *p = (char) toupper((unsigned char) *p);
  }

  // QuickBASIC removes all leading blanks
  size_t skip = strspn(line, " \t");
  if (skip > 0) {
    memmove(line, line + skip, strlen(line + skip) + 1);
  }

  cached_command_line = line;
}

char *bas_command() {
  if (cached_command_line == NULL) {
    return empty_string();
  }
  char *result = bas_malloc(strlen(cached_command_line) + 1);
  return strcpy(result, cached_command_line);
}

// ---- Line input ----

char *bas_read_line(void) {
  // A caller reading our output through a pipe may be waiting for a prompt.
  fflush(stdout);

  int length = 0;
  int size = 64;
  char *buffer = bas_malloc(size);

  while (1) {
    int c = getchar();
    if (c == '\n' || c == EOF) {
      break;
    }
    buffer[length++] = c;

    if (length >= size) {
      size *= 2;
      buffer = bas_realloc(buffer, size);
    }
  }
  buffer[length] = 0;

  return buffer;
}

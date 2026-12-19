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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "assert.h"
#include "jccbas.h"

#define ARGC(argv) ((int) (sizeof(argv) / sizeof(argv[0])))

// ---- Concatenation ----

static void test_add(void) {
  char *actual;

  actual = bas_add_str_str("", "");
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_add_str_str("abc", "");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_add_str_str("", "def");
  assert_equals_str_str("def", actual);
  free(actual);

  actual = bas_add_str_str("abc", "def");
  assert_equals_str_str("abcdef", actual);
  free(actual);

  actual = bas_add_str_str("Hello, ", "world!");
  assert_equals_str_str("Hello, world!", actual);
  free(actual);

  actual = bas_add_str_str("123", "456");
  assert_equals_str_str("123456", actual);
  free(actual);

  actual = bas_add_str_str("The quick brown fox ", "jumps over the lazy dog");
  assert_equals_str_str("The quick brown fox jumps over the lazy dog", actual);
  free(actual);
}

// ---- Substrings ----

static void test_left(void) {
  char *actual;

  // Test with empty string
  actual = bas_left_str_i64("", 5);
  assert_equals_str_str("", actual);
  free(actual);

  // Test with zero length
  actual = bas_left_str_i64("hello", 0);
  assert_equals_str_str("", actual);
  free(actual);

  // Test normal case - left 3 characters
  actual = bas_left_str_i64("hello", 3);
  assert_equals_str_str("hel", actual);
  free(actual);

  // Test when n equals string length
  actual = bas_left_str_i64("hello", 5);
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test when n exceeds string length
  actual = bas_left_str_i64("hello", 10);
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test with single character
  actual = bas_left_str_i64("hello", 1);
  assert_equals_str_str("h", actual);
  free(actual);

  // Test with longer string
  actual = bas_left_str_i64("QuickBASIC", 5);
  assert_equals_str_str("Quick", actual);
  free(actual);
}

static void test_right(void) {
  char *actual;

  // Test with empty string
  actual = bas_right_str_i64("", 5);
  assert_equals_str_str("", actual);
  free(actual);

  // Test with zero length
  actual = bas_right_str_i64("hello", 0);
  assert_equals_str_str("", actual);
  free(actual);

  // Test normal case - right 3 characters
  actual = bas_right_str_i64("hello", 3);
  assert_equals_str_str("llo", actual);
  free(actual);

  // Test when n equals string length
  actual = bas_right_str_i64("hello", 5);
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test when n exceeds string length
  actual = bas_right_str_i64("hello", 10);
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test with single character
  actual = bas_right_str_i64("hello", 1);
  assert_equals_str_str("o", actual);
  free(actual);

  // Test with longer string
  actual = bas_right_str_i64("QuickBASIC", 5);
  assert_equals_str_str("BASIC", actual);
  free(actual);
}

static void test_mid(void) {
  char *actual;

  // Test bas_mid_str_i64 - two argument version

  // Test with empty string
  actual = bas_mid_str_i64("", 1);
  assert_equals_str_str("", actual);
  free(actual);

  // Test starting at position 1
  actual = bas_mid_str_i64("hello", 1);
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test starting at position 2
  actual = bas_mid_str_i64("hello", 2);
  assert_equals_str_str("ello", actual);
  free(actual);

  // Test starting at last character
  actual = bas_mid_str_i64("hello", 5);
  assert_equals_str_str("o", actual);
  free(actual);

  // Test starting beyond string length
  actual = bas_mid_str_i64("hello", 10);
  assert_equals_str_str("", actual);
  free(actual);

  // Test bas_mid_str_i64_i64 - three argument version

  // Test with empty string
  actual = bas_mid_str_i64_i64("", 1, 5);
  assert_equals_str_str("", actual);
  free(actual);

  // Test with zero length
  actual = bas_mid_str_i64_i64("hello", 1, 0);
  assert_equals_str_str("", actual);
  free(actual);

  // Test normal case - middle 3 characters
  actual = bas_mid_str_i64_i64("hello", 2, 3);
  assert_equals_str_str("ell", actual);
  free(actual);

  // Test from start with length
  actual = bas_mid_str_i64_i64("hello", 1, 3);
  assert_equals_str_str("hel", actual);
  free(actual);

  // Test when length exceeds remaining string
  actual = bas_mid_str_i64_i64("hello", 3, 10);
  assert_equals_str_str("llo", actual);
  free(actual);

  // Test single character extraction
  actual = bas_mid_str_i64_i64("hello", 3, 1);
  assert_equals_str_str("l", actual);
  free(actual);

  // Test when start equals string length
  actual = bas_mid_str_i64_i64("hello", 5, 2);
  assert_equals_str_str("o", actual);
  free(actual);

  // Test when start is beyond string length
  actual = bas_mid_str_i64_i64("hello", 10, 5);
  assert_equals_str_str("", actual);
  free(actual);

  // Test with longer string
  actual = bas_mid_str_i64_i64("QuickBASIC", 6, 5);
  assert_equals_str_str("BASIC", actual);
  free(actual);

  // Test entire string extraction
  actual = bas_mid_str_i64_i64("hello", 1, 5);
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test length exceeding string length from start
  actual = bas_mid_str_i64_i64("hello", 1, 100);
  assert_equals_str_str("hello", actual);
  free(actual);
}

static void test_ltrim(void) {
  char *actual;

  actual = bas_ltrim_str("");
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_ltrim_str(" \t\n ");
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_ltrim_str("abc");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_ltrim_str(" abc");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_ltrim_str("          abc");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_ltrim_str("\tabc");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_ltrim_str("abc ");
  assert_equals_str_str("abc ", actual);
  free(actual);
}

static void test_rtrim(void) {
  char *actual;

  actual = bas_rtrim_str("");
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_rtrim_str(" \t\n ");
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_rtrim_str("abc");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_rtrim_str("abc ");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_rtrim_str("abc     ");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_rtrim_str("abc\t\n");
  assert_equals_str_str("abc", actual);
  free(actual);

  actual = bas_rtrim_str("   abc");
  assert_equals_str_str("   abc", actual);
  free(actual);
}

// ---- Writing in place ----

#define MAX_FIXED_LEN 32767

// Static, because the default stack on Windows is only 1 MB
static char long_dst[MAX_FIXED_LEN + 2];
static char long_src[MAX_FIXED_LEN + 2];
static char long_expected[MAX_FIXED_LEN + 2];

// Fills s with len copies of c, and adds the final NUL.
static void fill(char *s, char c, int len) {
  memset(s, c, len);
  s[len] = '\0';
}

static void should_lset(const char *target, const char *src, const char *expected) {
  // The byte after the final NUL must not change either
  char dst[16];
  memset(dst, '#', sizeof(dst));
  strcpy(dst, target);
  int len = (int) strlen(target);

  bas_lset(dst, len, src);

  assert_equals_str_str(expected, dst);
  assert_equals_i32_i32('#', dst[len + 1]);
}

static void should_rset(const char *target, const char *src, const char *expected) {
  char dst[16];
  memset(dst, '#', sizeof(dst));
  strcpy(dst, target);
  int len = (int) strlen(target);

  bas_rset(dst, len, src);

  assert_equals_str_str(expected, dst);
  assert_equals_i32_i32('#', dst[len + 1]);
}

static void should_mid_set(int64_t start, int64_t length, const char *src, const char *expected) {
  char dst[] = "abcde";
  bas_mid_set(dst, 5, start, length, src);
  assert_array_equals_char_char((char *) expected, dst, 6);
}

static void test_lset(void) {
  // Shorter, equal, longer and empty values
  should_lset("abcde", "ab", "ab   ");
  should_lset("abcde", "vwxyz", "vwxyz");
  should_lset("abcde", "vwxyz12", "vwxyz");
  should_lset("abcde", "", "     ");

  // Length 1
  should_lset("a", "", " ");
  should_lset("a", "x", "x");
  should_lset("a", "xy", "x");

  // Empty target
  should_lset("", "ab", "");

  // Fresh fixed-length string: no NUL bytes left
  char fresh[6] = {0};
  bas_lset(fresh, 5, "ab");
  assert_array_equals_char_char("ab   ", fresh, 6);

  // Same buffer as target and value
  char same[] = "abcde";
  bas_lset(same, 5, same);
  assert_equals_str_str("abcde", same);

  // Same buffer, with a value that ends before the end of the buffer
  char same_short[6] = {'a', 'b', 0, 0, 0, 0};
  bas_lset(same_short, 5, same_short);
  assert_array_equals_char_char("ab   ", same_short, 6);

  // Maximum length: shorter, equal and longer values
  fill(long_dst, 'a', MAX_FIXED_LEN);
  fill(long_expected, ' ', MAX_FIXED_LEN);
  long_expected[0] = 'x';
  bas_lset(long_dst, MAX_FIXED_LEN, "x");
  assert_true_bool(strcmp(long_expected, long_dst) == 0);

  fill(long_expected, 'x', MAX_FIXED_LEN);
  for (int extra = 0; extra <= 1; extra++) {
    fill(long_dst, 'a', MAX_FIXED_LEN);
    fill(long_src, 'x', MAX_FIXED_LEN + extra);
    bas_lset(long_dst, MAX_FIXED_LEN, long_src);
    assert_true_bool(strcmp(long_expected, long_dst) == 0);
  }
}

static void test_rset(void) {
  // Shorter, equal, longer and empty values. A longer value keeps its first characters
  should_rset("abcde", "ab", "   ab");
  should_rset("abcde", "vwxyz", "vwxyz");
  should_rset("abcde", "vwxyz12", "vwxyz");
  should_rset("abcde", "", "     ");

  // Length 1
  should_rset("a", "", " ");
  should_rset("a", "x", "x");
  should_rset("a", "xy", "x");

  // Empty target
  should_rset("", "ab", "");

  // Fresh fixed-length string: no NUL bytes left
  char fresh[6] = {0};
  bas_rset(fresh, 5, "ab");
  assert_array_equals_char_char("   ab", fresh, 6);

  // Same buffer as target and value
  char same[] = "abcde";
  bas_rset(same, 5, same);
  assert_equals_str_str("abcde", same);

  // Same buffer, with a value that overlaps its new position
  char same_short[6] = {'a', 'b', 'c', 0, 0, 0};
  bas_rset(same_short, 5, same_short);
  assert_array_equals_char_char("  abc", same_short, 6);

  // Maximum length: shorter, equal and longer values
  fill(long_dst, 'a', MAX_FIXED_LEN);
  fill(long_expected, ' ', MAX_FIXED_LEN);
  long_expected[MAX_FIXED_LEN - 1] = 'x';
  bas_rset(long_dst, MAX_FIXED_LEN, "x");
  assert_true_bool(strcmp(long_expected, long_dst) == 0);

  fill(long_expected, 'x', MAX_FIXED_LEN);
  for (int extra = 0; extra <= 1; extra++) {
    fill(long_dst, 'a', MAX_FIXED_LEN);
    fill(long_src, 'x', MAX_FIXED_LEN + extra);
    bas_rset(long_dst, MAX_FIXED_LEN, long_src);
    assert_true_bool(strcmp(long_expected, long_dst) == 0);
  }
}

static void test_mid_set(void) {
  // Value equal to, shorter than and longer than length
  should_mid_set(2, 2, "XY", "aXYde");
  should_mid_set(2, 3, "XY", "aXYde");
  should_mid_set(2, 1, "XYZ", "aXcde");

  // No length in the BASIC statement: the caller passes the target length
  should_mid_set(2, 5, "XY", "aXYde");
  should_mid_set(4, 5, "XYZ", "abcXY");

  // Cut at the end of the target
  should_mid_set(4, 3, "XYZ", "abcXY");
  should_mid_set(5, 5, "XY", "abcdX");
  should_mid_set(1, 5, "UVWXYZ", "UVWXY");

  // Zero length and empty value change nothing
  should_mid_set(2, 0, "XY", "abcde");
  should_mid_set(2, 1, "", "abcde");

  // Large lengths
  should_mid_set(2, 32767, "XY", "aXYde");
  should_mid_set(2, INT64_MAX, "XY", "aXYde");

  // Fresh fixed-length string: only the replaced bytes change
  char fresh[6] = {0};
  char fresh_expected[6] = {0, 'X', 'Y', 0, 0, 0};
  bas_mid_set(fresh, 5, 2, 2, "XY");
  assert_array_equals_char_char(fresh_expected, fresh, 6);

  // Same buffer as target and value
  char same[] = "abcde";
  bas_mid_set(same, 5, 2, 5, same);
  assert_equals_str_str("aabcd", same);

  // Target length 1
  char one[] = "a";
  bas_mid_set(one, 1, 1, 1, "XY");
  assert_equals_str_str("X", one);

  // Maximum target length: last character, and the entire target
  fill(long_dst, 'a', MAX_FIXED_LEN);
  fill(long_expected, 'a', MAX_FIXED_LEN);
  long_expected[MAX_FIXED_LEN - 1] = 'X';
  bas_mid_set(long_dst, MAX_FIXED_LEN, MAX_FIXED_LEN, MAX_FIXED_LEN, "XY");
  assert_true_bool(strcmp(long_expected, long_dst) == 0);

  fill(long_src, 'x', MAX_FIXED_LEN + 1);
  fill(long_expected, 'x', MAX_FIXED_LEN);
  bas_mid_set(long_dst, MAX_FIXED_LEN, 1, MAX_FIXED_LEN, long_src);
  assert_true_bool(strcmp(long_expected, long_dst) == 0);
}

// ---- Searching ----

static void test_instr(void) {
  // Test bas_instr_str_str - two argument version (search from position 1)

  // Test finding substring at the beginning
  assert_equals_i64_i64(1, bas_instr_str_str("hello world", "hello"));

  // Test finding substring in the middle
  assert_equals_i64_i64(7, bas_instr_str_str("hello world", "world"));

  // Test finding substring at the end
  assert_equals_i64_i64(9, bas_instr_str_str("QuickBASIC", "IC"));

  // Test finding single character
  assert_equals_i64_i64(5, bas_instr_str_str("hello", "o"));

  // Test substring not found
  assert_equals_i64_i64(0, bas_instr_str_str("hello", "xyz"));

  // Test with empty string1
  assert_equals_i64_i64(0, bas_instr_str_str("", "hello"));

  // Test with empty string2 (should return 1)
  assert_equals_i64_i64(1, bas_instr_str_str("hello", ""));

  // Test with both strings empty
  assert_equals_i64_i64(1, bas_instr_str_str("", ""));

  // Test finding first occurrence when multiple exist
  assert_equals_i64_i64(2, bas_instr_str_str("banana", "a"));

  // Test case sensitivity
  assert_equals_i64_i64(0, bas_instr_str_str("Hello", "hello"));

  // Test longer string2 than string1
  assert_equals_i64_i64(0, bas_instr_str_str("hi", "hello"));

  // Test identical strings
  assert_equals_i64_i64(1, bas_instr_str_str("test", "test"));

  // Test bas_instr_i64_str_str - three argument version (search from specified position)

  // Test starting at position 1 (should match two-arg version)
  assert_equals_i64_i64(7, bas_instr_i64_str_str(1, "hello world", "world"));

  // Test starting at position 2
  assert_equals_i64_i64(2, bas_instr_i64_str_str(2, "banana", "a"));

  // Test starting after first occurrence to find second
  assert_equals_i64_i64(4, bas_instr_i64_str_str(3, "banana", "a"));

  // Test starting after second occurrence to find third
  assert_equals_i64_i64(6, bas_instr_i64_str_str(5, "banana", "a"));

  // Test starting beyond string length
  assert_equals_i64_i64(0, bas_instr_i64_str_str(20, "hello", "o"));

  // Test starting at last character
  assert_equals_i64_i64(5, bas_instr_i64_str_str(5, "hello", "o"));

  // Test starting at exact position where substring exists
  assert_equals_i64_i64(7, bas_instr_i64_str_str(7, "hello world", "world"));

  // Test starting just after substring position
  assert_equals_i64_i64(0, bas_instr_i64_str_str(8, "hello world", "world"));

  // Test with empty string2 and valid start position
  assert_equals_i64_i64(3, bas_instr_i64_str_str(3, "hello", ""));

  // Test with empty string1
  assert_equals_i64_i64(0, bas_instr_i64_str_str(1, "", "test"));

  // Test with both strings empty
  assert_equals_i64_i64(1, bas_instr_i64_str_str(1, "", ""));

  // Test finding substring when start position is in the middle
  assert_equals_i64_i64(9, bas_instr_i64_str_str(5, "QuickBASIC", "IC"));

  // Test not finding substring when start position is after its location
  assert_equals_i64_i64(0, bas_instr_i64_str_str(2, "hello world", "hello"));

  // Test with start at string length
  assert_equals_i64_i64(0, bas_instr_i64_str_str(5, "hello", "lo"));

  // Test with start at string length and single char match
  assert_equals_i64_i64(11, bas_instr_i64_str_str(11, "hello world", "d"));
}

// ---- Case conversion ----

static void test_lcase(void) {
  char *actual;

  // Test with empty string
  actual = bas_lcase_str("");
  assert_equals_str_str("", actual);
  free(actual);

  // Test with lowercase string
  actual = bas_lcase_str("hello");
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test with uppercase string
  actual = bas_lcase_str("HELLO");
  assert_equals_str_str("hello", actual);
  free(actual);

  // Test with mixed case string
  actual = bas_lcase_str("Hello World");
  assert_equals_str_str("hello world", actual);
  free(actual);

  // Test with numbers and symbols
  actual = bas_lcase_str("ABC123xyz!@#");
  assert_equals_str_str("abc123xyz!@#", actual);
  free(actual);

  // Test with all uppercase
  actual = bas_lcase_str("QUICKBASIC");
  assert_equals_str_str("quickbasic", actual);
  free(actual);

  // Test with single character
  actual = bas_lcase_str("A");
  assert_equals_str_str("a", actual);
  free(actual);
}

static void test_ucase(void) {
  char *actual;

  // Test with empty string
  actual = bas_ucase_str("");
  assert_equals_str_str("", actual);
  free(actual);

  // Test with lowercase string
  actual = bas_ucase_str("hello");
  assert_equals_str_str("HELLO", actual);
  free(actual);

  // Test with uppercase string
  actual = bas_ucase_str("HELLO");
  assert_equals_str_str("HELLO", actual);
  free(actual);

  // Test with mixed case string
  actual = bas_ucase_str("Hello World");
  assert_equals_str_str("HELLO WORLD", actual);
  free(actual);

  // Test with numbers and symbols
  actual = bas_ucase_str("abc123xyz!@#");
  assert_equals_str_str("ABC123XYZ!@#", actual);
  free(actual);

  // Test with all lowercase
  actual = bas_ucase_str("quickbasic");
  assert_equals_str_str("QUICKBASIC", actual);
  free(actual);

  // Test with single character
  actual = bas_ucase_str("a");
  assert_equals_str_str("A", actual);
  free(actual);
}

// ---- Building strings ----

static void test_chr(void) {
  char *actual;

  actual = bas_chr_i64(45);
  assert_equals_str_str("-", actual);
  free(actual);

  actual = bas_chr_i64(97);
  assert_equals_str_str("a", actual);
  free(actual);
}

static void test_space(void) {
  char *actual;

  actual = bas_space_i64(0);
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_space_i64(1);
  assert_equals_str_str(" ", actual);
  free(actual);

  actual = bas_space_i64(10);
  assert_equals_str_str("          ", actual);
  free(actual);
}

static void test_string(void) {
  char *actual;

  actual = bas_string_i64_i64(0, 45);
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_string_i64_i64(3, 97);
  assert_equals_str_str("aaa", actual);
  free(actual);

  actual = bas_string_i64_i64(7, 48);
  assert_equals_str_str("0000000", actual);
  free(actual);

  actual = bas_string_i64_str(0, "abc");
  assert_equals_str_str("", actual);
  free(actual);

  actual = bas_string_i64_str(2, "abc");
  assert_equals_str_str("aa", actual);
  free(actual);

  actual = bas_string_i64_str(5, " ");
  assert_equals_str_str("     ", actual);
  free(actual);
}

// ---- Number formatting ----

static void test_str(void) {
  char *actual;

  // Integer version
  actual = bas_str_i64(0);
  assert_equals_str_str(" 0", actual);
  free(actual);

  actual = bas_str_i64(4711);
  assert_equals_str_str(" 4711", actual);
  free(actual);

  actual = bas_str_i64(-9000);
  assert_equals_str_str("-9000", actual);
  free(actual);

  // MAXINT is 2_147_483_647
  actual = bas_str_i64(2147483700);
  assert_equals_str_str(" 2147483700", actual);
  free(actual);

  // Long version
  actual = bas_str_i32(0);
  assert_equals_str_str(" 0", actual);
  free(actual);

  actual = bas_str_i32(4711);
  assert_equals_str_str(" 4711", actual);
  free(actual);

  actual = bas_str_i32(-9000);
  assert_equals_str_str("-9000", actual);
  free(actual);

  actual = bas_str_i32(INT32_MAX);
  assert_equals_str_str(" 2147483647", actual);
  free(actual);

  actual = bas_str_i32(INT32_MIN);
  assert_equals_str_str("-2147483648", actual);
  free(actual);

  // Float version
  actual = bas_str_f64(0.0);
  assert_equals_str_str(" 0.000000", actual);
  free(actual);

  actual = bas_str_f64(123456.123456);
  assert_equals_str_str(" 123456.123456", actual);
  free(actual);

  actual = bas_str_f64(-539.33);
  assert_equals_str_str("-539.330000", actual);
  free(actual);

  // Single version, formatted after widening to double
  actual = bas_str_f32(0.0f);
  assert_equals_str_str(" 0.000000", actual);
  free(actual);

  actual = bas_str_f32(0.1f);
  assert_equals_str_str(" 0.100000", actual);
  free(actual);

  actual = bas_str_f32(-539.33f);
  assert_equals_str_str("-539.330017", actual);
  free(actual);
}

static void test_hex(void) {
  char *actual;

  actual = bas_hex_i64(0);
  assert_equals_str_str("0", actual);
  free(actual);

  actual = bas_hex_i64(10);
  assert_equals_str_str("A", actual);
  free(actual);

  actual = bas_hex_i64(255);
  assert_equals_str_str("FF", actual);
  free(actual);

  actual = bas_hex_i64(-1);
  assert_equals_str_str("FFFFFFFFFFFFFFFF", actual);
  free(actual);

  actual = bas_hex_i64(123456789);
  assert_equals_str_str("75BCD15", actual);
  free(actual);

  actual = bas_hex_i32(0);
  assert_equals_str_str("0", actual);
  free(actual);

  actual = bas_hex_i32(255);
  assert_equals_str_str("FF", actual);
  free(actual);

  actual = bas_hex_i32(-1);
  assert_equals_str_str("FFFFFFFF", actual);
  free(actual);

  actual = bas_hex_i32(INT32_MIN);
  assert_equals_str_str("80000000", actual);
  free(actual);
}

static void test_oct(void) {
  char *actual;

  actual = bas_oct_i64(0);
  assert_equals_str_str("0", actual);
  free(actual);

  actual = bas_oct_i64(10);
  assert_equals_str_str("12", actual);
  free(actual);

  actual = bas_oct_i64(255);
  assert_equals_str_str("377", actual);
  free(actual);

  actual = bas_oct_i64(-1);
  assert_equals_str_str("1777777777777777777777", actual);
  free(actual);

  actual = bas_oct_i64(123456789);
  assert_equals_str_str("726746425", actual);
  free(actual);

  actual = bas_oct_i32(0);
  assert_equals_str_str("0", actual);
  free(actual);

  actual = bas_oct_i32(255);
  assert_equals_str_str("377", actual);
  free(actual);

  actual = bas_oct_i32(-1);
  assert_equals_str_str("37777777777", actual);
  free(actual);

  actual = bas_oct_i32(INT32_MIN);
  assert_equals_str_str("20000000000", actual);
  free(actual);
}

// ---- Binary conversion ----

static void test_mkd_cvd(void) {
  bas_randomize_f64(bas_timer());

  for (int i = 0; i < 10; i++) {
    double value = 1000.0 * bas_rnd() * bas_rnd() - 1000.0 * bas_rnd() * bas_rnd();
    char *s = bas_mkd_f64(value);
    assert_equals_f64_f64_f64(value, bas_cvd_str(s), 0.00001);
    free(s);
  }
}

static void test_mks_cvs(void) {
  char *actual;

  actual = bas_mks_f32(0.0f);
  assert_array_equals_char_char("\0\0\0\0", actual, 5);
  free(actual);

  actual = bas_mks_f32(1.0f);
  assert_array_equals_char_char("\0\0\x80\x3F", actual, 5);
  free(actual);

  assert_equals_f32_f32(1.0f, bas_cvs_str("\0\0\x80\x3F"));

  float values[] = {0.0f, 1.0f, -1.0f, 0.1f, -539.33f, 3.4028235e38f, 1.17549435e-38f};
  for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
    char *s = bas_mks_f32(values[i]);
    assert_equals_f32_f32(values[i], bas_cvs_str(s));
    free(s);
  }
}

static void test_mki_cvi(void) {
  char *actual;

  // Test bas_mki_i64
  actual = bas_mki_i64(0x0);
  assert_array_equals_char_char("\0\0\0\0\0\0\0\0", actual, 8);
  free(actual);

  actual = bas_mki_i64(0x61);
  assert_array_equals_char_char("a\0\0\0\0\0\0\0", actual, 8);
  free(actual);

  actual = bas_mki_i64(0x6261);
  assert_array_equals_char_char("ab\0\0\0\0\0\0", actual, 8);
  free(actual);

  // Test bas_cvi_str
  assert_equals_i64_i64(0x6261, bas_cvi_str("ab\0\0\0\0\0\0"));

  // Test converting to a string and then back again
  int64_t values[] = {0, 1, -1, 4711, INT32_MAX, INT32_MIN, INT64_MAX, INT64_MIN};
  for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
    char *s = bas_mki_i64(values[i]);
    assert_equals_i64_i64(values[i], bas_cvi_str(s));
    free(s);
  }
}

static void test_mkl_cvl(void) {
  char *actual;

  actual = bas_mkl_i32(0x0);
  assert_array_equals_char_char("\0\0\0\0", actual, 5);
  free(actual);

  actual = bas_mkl_i32(0x6261);
  assert_array_equals_char_char("ab\0\0", actual, 5);
  free(actual);

  actual = bas_mkl_i32(-1);
  assert_array_equals_char_char("\xFF\xFF\xFF\xFF", actual, 5);
  free(actual);

  assert_equals_i32_i32(0x6261, bas_cvl_str("ab\0\0"));

  int32_t values[] = {0, 1, -1, 4711, INT32_MAX, INT32_MIN};
  for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
    char *s = bas_mkl_i32(values[i]);
    assert_equals_i32_i32(values[i], bas_cvl_str(s));
    free(s);
  }
}

// ---- Command line ----

static void assert_command(const char *expected) {
  char *actual = bas_command();
  assert_equals_str_str(expected, actual);
  free(actual);
}

// Must run before any other test calls bas_init_command_line
static void test_command(void) {
  // Init never called
  assert_command("");

  // Program name only
  char *only_program[] = {"prog"};
  bas_init_command_line(ARGC(only_program), only_program);
  assert_command("");

  // No argv at all
  bas_init_command_line(0, NULL);
  assert_command("");

  // Program name dropped, letters in upper case
  char *mixed_case[] = {"/path/PROG.exe", "foo", "Bar"};
  bas_init_command_line(ARGC(mixed_case), mixed_case);
  assert_command("FOO BAR");

  // Leading spaces and tabs removed
  char *leading_blanks[] = {"prog", " \t foo", "bar"};
  bas_init_command_line(ARGC(leading_blanks), leading_blanks);
  assert_command("FOO BAR");

  // Inner and trailing blanks kept
  char *inner_trailing_blanks[] = {"prog", "a  ", "b "};
  bas_init_command_line(ARGC(inner_trailing_blanks), inner_trailing_blanks);
  assert_command("A   B ");

  // Non-ASCII bytes unchanged
  char *non_ascii[] = {"prog", "a\xc3\xa5"};
  bas_init_command_line(ARGC(non_ascii), non_ascii);
  assert_command("A\xc3\xa5");

  // A later call replaces the line
  char *first[] = {"prog", "one"};
  char *second[] = {"prog", "two"};
  bas_init_command_line(ARGC(first), first);
  bas_init_command_line(ARGC(second), second);
  assert_command("TWO");

  // Each call returns a new copy
  char *copy1 = bas_command();
  char *copy2 = bas_command();
  assert_true_bool(copy1 != copy2);
  free(copy1);
  assert_equals_str_str("TWO", copy2);
  free(copy2);
}

// ---- Line input ----

static void should_read_line(const char *input, const char *expected) {
  // Create a temporary file with the input
  const char *filename = "test_read_line.tmp";
  FILE *temp = fopen(filename, "w");
  if (temp == NULL) {
    perror("Failed to create temporary file");
    exit(1);
  }
  fputs(input, temp);
  fclose(temp);

  // Redirect stdin to the temporary file
  // Note: stdin cannot be assigned to on Windows, so we use freopen
  if (freopen(filename, "r", stdin) == NULL) {
    perror("Failed to redirect stdin");
    remove(filename);
    exit(1);
  }

  char *line = bas_read_line();

  assert_not_null(line);
  assert_equals_str_str(expected, line);

  free(line);

  // Close stdin to release the file lock, then remove the file
  fclose(stdin);
  remove(filename);
}

// Must run last, because it closes stdin
static void test_read_line(void) {
  // Skip test if not running in a terminal (CI environments)
  if (!isatty(STDIN_FILENO)) {
    printf("Skipping test_read_line (not in terminal)\n");
    return;
  }

  should_read_line("Hello, World!\n", "Hello, World!");
}

int main(void) {
  test_command();
  test_add();
  test_left();
  test_right();
  test_mid();
  test_ltrim();
  test_rtrim();
  test_lset();
  test_rset();
  test_mid_set();
  test_instr();
  test_lcase();
  test_ucase();
  test_chr();
  test_space();
  test_string();
  test_str();
  test_hex();
  test_oct();
  test_mkd_cvd();
  test_mks_cvs();
  test_mki_cvi();
  test_mkl_cvl();
  test_read_line();
  return 0;
}

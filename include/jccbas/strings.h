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
 * strings.h - String functions of the JCC BASIC standard library
 *
 * The BASIC string functions, the + operator on strings, the conversions
 * between numbers and strings, COMMAND$, and line input.
 *
 * bas_lset, bas_rset and bas_mid_set write into a buffer that the caller owns.
 * Every function that returns a string returns a newly allocated block.
 * It is the caller's responsibility to free this memory. If an allocation
 * fails, the function prints an error message to stderr and exits with
 * status 1 instead of returning NULL.
 */

#ifndef JCCBAS_STRINGS_H
#define JCCBAS_STRINGS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// ---- Concatenation ----

// Concatenates two strings and returns the result.
// This function is used to implement the + operator for strings.
char *bas_add_str_str(const char *s1, const char *s2);

// ---- Substrings ----

// Returns a string containing the leftmost n characters of the given string.
// If n is greater than or equal to the length of the string, the entire string is returned.
// If n is zero, an empty string is returned.
// If n is negative, an "Illegal function call" error is raised and the program exits.
char *bas_left_str_i64(const char *s, int64_t n);

// Returns a string containing the rightmost n characters of the given string.
// If n is greater than or equal to the length of the string, the entire string is returned.
// If n is zero, an empty string is returned.
// If n is negative, an "Illegal function call" error is raised and the program exits.
char *bas_right_str_i64(const char *s, int64_t n);

// Returns a substring of the given string starting at the specified position (1-based).
// If start is greater than the length of the string, an empty string is returned.
// If start is less than 1, an "Illegal function call" error is raised and the program exits.
char *bas_mid_str_i64(const char *s, int64_t start);

// Returns a substring of the given string starting at the specified position (1-based)
// with the specified length.
// If start is greater than the length of the string, an empty string is returned.
// If start is less than 1, an "Illegal function call" error is raised and the program exits.
// If length is negative, an "Illegal function call" error is raised and the program exits.
// If length is zero, an empty string is returned.
// If start + length exceeds the string length, returns from start to end of string.
char *bas_mid_str_i64_i64(const char *s, int64_t start, int64_t length);

// Returns a copy of the given string, with leading whitespace removed.
char *bas_ltrim_str(const char *s);

// Returns a copy of the given string, with trailing whitespace removed.
char *bas_rtrim_str(const char *s);

// ---- Writing in place ----

// These functions write into dst, a buffer of len characters plus a final NUL.
// They never write the final NUL, and never change the length of the string.
// The length is a parameter, because a fixed-length string that has not been
// assigned holds only NUL bytes. src may be the same buffer as dst.

// Copies src to the start of dst, and fills the rest of dst with spaces.
// If src is longer than len, only the first len characters are copied.
// This function is used to implement LSET and assignment to fixed-length strings.
void bas_lset(char *dst, int64_t len, const char *src);

// Copies src to the end of dst, and fills the start of dst with spaces.
// If src is longer than len, only the first len characters are copied, like in bas_lset.
// This function is used to implement RSET.
void bas_rset(char *dst, int64_t len, const char *src);

// Replaces characters in dst with the first characters of src, starting at the
// specified position (1-based). Replaces at most length characters, and stops
// at the end of src or dst. If the BASIC statement has no length, pass dst_len.
// If start is less than 1 or greater than dst_len, an "Illegal function call" error
// is raised and the program exits.
// If length is negative, an "Illegal function call" error is raised and the program exits.
// This function is used to implement the MID$ statement.
void bas_mid_set(char *dst, int64_t dst_len, int64_t start, int64_t length, const char *src);

// ---- Searching ----

// Searches for the first occurrence of s2 in s1 starting at position 1.
// Returns the position (1-based) of the first occurrence, or 0 if not found.
// If s1 is empty, returns 0.
// If s2 is empty, returns 1.
int64_t bas_instr_str_str(const char *s1, const char *s2);

// Searches for the first occurrence of s2 in s1 starting at the specified position.
// Returns the position (1-based) of the first occurrence, or 0 if not found.
// If start is less than 1, an "Illegal function call" error is raised and the program exits.
// If start is greater than the length of s1, returns 0.
// If s1 is empty, returns 0.
// If s2 is empty, returns start (if valid).
int64_t bas_instr_i64_str_str(int64_t start, const char *s1, const char *s2);

// ---- Case conversion ----

// Converts a string to lowercase.
char *bas_lcase_str(const char *s);

// Converts a string to uppercase.
char *bas_ucase_str(const char *s);

// ---- Building strings ----

// Returns a one-character string whose ASCII code is the argument.
char *bas_chr_i64(int64_t code);

// Returns a string of spaces of length n.
char *bas_space_i64(int64_t n);

// Returns a string whose characters all have a given ASCII code.
char *bas_string_i64_i64(int64_t len, int64_t code);

// Returns a string whose characters are all the first character of a string
// expression.
char *bas_string_i64_str(int64_t len, const char *s);

// ---- Number formatting ----

// Returns a string representation of the given integer value.
char *bas_str_i64(int64_t number);

// Returns a string representation of the given long integer value.
char *bas_str_i32(int32_t number);

// Returns a string representation of the given floating point value.
char *bas_str_f64(double number);

// Returns a string representation of the given single precision value.
// The value is formatted like in bas_str_f64, after widening it to a double.
char *bas_str_f32(float number);

// Converts a numeric expression to a hexadecimal string.
char *bas_hex_i64(int64_t number);

// Converts a long integer to a hexadecimal string of at most 8 digits.
char *bas_hex_i32(int32_t number);

// Converts a numeric expression to an octal string.
char *bas_oct_i64(int64_t number);

// Converts a long integer to an octal string of at most 11 digits.
char *bas_oct_i32(int32_t number);

// ---- Binary conversion ----

// Converts a double to an eight-byte string. Note that the returned
// string may contain null characters.
char *bas_mkd_f64(double number);

// Convert a string containing a numeric value to a double.
// This function is the inverse of bas_mkd_f64.
double bas_cvd_str(const char *s);

// Converts a float to a four-byte string. Note that the returned
// string may contain null characters.
char *bas_mks_f32(float number);

// Convert a four-byte string containing a numeric value to a float.
// This function is the inverse of bas_mks_f32.
float bas_cvs_str(const char *s);

// Converts an integer to a two-byte (actually eight-byte) string.
// Note that the returned string may contain null characters. For
// example, the call bas_mki_i64(0) will return a string that contains
// eight null characters, followed by the ending null character.
char *bas_mki_i64(int64_t number);

// Convert a string containing a numeric value to an integer.
// This function is the inverse of bas_mki_i64.
int64_t bas_cvi_str(const char *s);

// Converts a long integer to a four-byte string. Note that the returned
// string may contain null characters.
char *bas_mkl_i32(int32_t number);

// Convert a four-byte string containing a numeric value to a long integer.
// This function is the inverse of bas_mkl_i32.
int32_t bas_cvl_str(const char *s);

// ---- Command line ----

// Returns the arguments after the program name, like COMMAND$ in QuickBASIC 4.5.
// The arguments are joined with single spaces, letters are converted to upper
// case, and leading blanks are removed. Returns an empty string if there are no
// arguments or if bas_init_command_line has not been called.
char *bas_command();

// Stores the command line for bas_command. The main function must call this
// function on every OS. A later call replaces the stored command line.
void bas_init_command_line(int argc, char *argv[]);

// ---- Line input ----

// Read a line from standard input. Reads characters from stdin until
// a newline or EOF is encountered. The returned string is null-terminated
// and does not include the newline.
char *bas_read_line(void);

#ifdef __cplusplus
}
#endif

#endif /* JCCBAS_STRINGS_H */

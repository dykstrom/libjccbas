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
 * core.h - Core functions of the JCC BASIC standard library
 *
 * Keyboard and screen (INKEY$, POS, CSRLIN), date and time (DATE$, TIME$,
 * TIMER, SLEEP), and random numbers (RANDOMIZE, RND).
 *
 * Every function that returns a string returns a newly allocated block.
 * It is the caller's responsibility to free this memory. If an allocation
 * fails, the function prints an error message to stderr and exits with
 * status 1 instead of returning NULL.
 */

#ifndef JCCBAS_CORE_H
#define JCCBAS_CORE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// ---- Keyboard and screen ----

// Returns a one- or two-byte string containing a character read from the
// keyboard. An empty string is returned if no character is waiting there.
//
// Note: The current version of this function can only handle "normal"
// keys, not function keys, arrow keys, etc.
char *bas_inkey();

// Returns the current column position of the cursor (1-based).
// The dummy parameter is ignored and exists for QB compatibility.
int64_t bas_pos_i64(int64_t dummy);

// Returns the current row position of the cursor (1-based).
int64_t bas_csrlin();

// ---- Date and time ----

// Returns the current date as a string with format mm-dd-yyyy.
char *bas_date();

// Returns the current time as a string with format hh:mm:ss.
char *bas_time();

// Returns the number of seconds since midnight, as a single precision
// value. Late in the day, a float can only resolve about 8 milliseconds.
float bas_timer();

// Suspends the program for a number of seconds, or until a key is pressed.
void bas_sleep_f64(double seconds);

// ---- Random numbers ----
//
// The random number generator uses the same algorithm as QuickBASIC 4.5,
// and returns the same sequence of numbers for the same seeds.

// Reseeds the random number generator. Like in QuickBASIC 4.5, the low
// byte of the old seed is kept, so calling bas_randomize_f64 twice with the same
// seed does not restart the sequence. To restart a sequence, call
// bas_rnd_f32 with a negative number before calling bas_randomize_f64.
void bas_randomize_f64(double seed);

// Returns the next pseudo-random number in the sequence.
float bas_rnd();

// Returns the next pseudo-random number in the sequence, after possibly
// reseeding the random number generator. Depending on the specified seed,
// the following can happen:
//   seed < 0.0   reseeds the random number generator, and returns the
//                next pseudo-random number in the sequence; the same
//                seed always returns the same number
//   seed = 0.0   returns the last number generated
//   seed > 0.0   returns the next pseudo-random number in the sequence
float bas_rnd_f32(float seed);

#ifdef __cplusplus
}
#endif

#endif /* JCCBAS_CORE_H */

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

#ifndef STDIN_UTIL_H_
#define STDIN_UTIL_H_

// Ensures stdin is unbuffered before the library's first read on POSIX
// systems, so select() in key_pressed() sees bytes that would otherwise sit
// in the stdio buffer. No-op on Windows, which uses _kbhit() and _getch().
void bas_unbuffer_stdin(void);

#endif /* STDIN_UTIL_H_ */

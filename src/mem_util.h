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

#ifndef MEM_UTIL_H_
#define MEM_UTIL_H_

#include <stddef.h>

// Memory allocation utility functions
// Every allocation in the library, except in the garbage collector, goes
// through these functions. A NULL from malloc would be returned to JCC-generated
// code, which registers it with the GC and crashes later in unrelated code.
// Failing here names the actual problem instead.

// Allocate size bytes. Never returns NULL: prints an error message to
// stderr and exits with status 1 if the memory cannot be allocated.
void *bas_malloc(size_t size);

// Resize the block p to size bytes. Never returns NULL: frees p, prints an
// error message to stderr, and exits with status 1 if the memory cannot be
// allocated.
void *bas_realloc(void *p, size_t size);

#endif /* MEM_UTIL_H_ */

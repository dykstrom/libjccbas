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

#include "mem_util.h"

static void out_of_memory(void)
{
  fprintf(stderr, "libjccbas: out of memory\n");
  exit(1);
}

void *bas_malloc(size_t size)
{
  void *p = malloc(size);
  if (p == NULL) {
    out_of_memory();
  }
  return p;
}

void *bas_realloc(void *p, size_t size)
{
  void *grown = realloc(p, size);
  if (grown == NULL) {
    // Release the old block even though we exit, so both paths out of
    // this function look the same to a leak checker
    free(p);
    out_of_memory();
  }
  return grown;
}

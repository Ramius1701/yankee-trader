/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTTYPES.H - Basic types, used by every shared source file.             *
 *                                                                           *
 *    Original author: Alan D. Davenport (QuickBASIC, 1989-1994)             *
 *    C version:       Rick Hadsall, December 2026                           *
 *                                                                           *
 * Copyright (C) 2026 Elwynor Technologies.  All Rights Reserved.            *
 *                                                                           *
 * This program is free software: you can redistribute it and/or modify      *
 * it under the terms of the GNU Affero General Public License as published  *
 * by the Free Software Foundation, either version 3 of the License, or      *
 * (at your option) any later version.                                       *
 *                                                                           *
 * This program is distributed in the hope that it will be useful,           *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the              *
 * GNU Affero General Public License for more details.                       *
 *                                                                           *
 * You should have received a copy of the GNU Affero General Public License  *
 * along with this program. If not, see <https://www.gnu.org/licenses/>.     *
 *                                                                           *
 ****************************************************************************/

#ifndef YTTYPES_H
#define YTTYPES_H

/* The game logic builds as a door (DOS, Windows, Linux) and is written so   */
/* that it can also be built inside a BBS, where gcomm.h has these types.    */

#ifdef YT_BBS
#include "gcomm.h"
#define yt_alloc(n) alczer((UINT)(n))  /* memory set to zero                 */
#define yt_free(p)  galfree(p)
#else
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
#define yt_alloc(n) calloc((size_t)(n),1)
#define yt_free(p)  free(p)
typedef int GBOOL;
#ifndef _WINNT_                        /* windows.h has the same names       */
typedef char CHAR;
typedef unsigned char UCHAR;
typedef short SHORT;
typedef unsigned short USHORT;
#if INT_MAX > 32767
typedef int LONG;                      /* 32 bits on every target            */
typedef unsigned int ULONG;
#else
typedef long LONG;
typedef unsigned long ULONG;
#endif
typedef int INT;
typedef void VOID;
typedef float FLOAT;
typedef double DOUBLE;
#endif
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif
#endif

/* Shared code uses SHORT where the original has an integer (%), LONG for    */
/* counts that can pass 32767, FLOAT for its singles and DOUBLE for doubles. */
/* INT appears only where a library function wants it.                       */

/* Tables are small, but the numbers that go through them are often LONG     */
#define IDX(n) ((SHORT)(n))

/* Compile-time check                                                        */
#define YT_ASSERT(tag,cond) typedef CHAR yt_assert_##tag[(cond) ? 1 : -1]

YT_ASSERT(short,sizeof(SHORT) == 2);
YT_ASSERT(long,sizeof(LONG) == 4);
YT_ASSERT(float,sizeof(FLOAT) == 4);
YT_ASSERT(double,sizeof(DOUBLE) == 8);

#endif                                 /* YTTYPES_H                          */

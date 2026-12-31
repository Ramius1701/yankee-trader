/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTUTIL.H - Numbers and strings, and their run-time errors.             *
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

#ifndef YTUTIL_H
#define YTUTIL_H

#include <stdarg.h>
#include "YTTYPES.H"

/* ---- Run-time error numbers and how they are reported ------------------- */

#define YTE_ILLEGAL 5                  /* illegal function call              */
#define YTE_OVERFLOW 6
#define YTE_SUBSCR  9                  /* subscript out of range             */
#define YTE_DIVZERO 11
#define YTE_TYPE    13                 /* type mismatch                      */
#define YTE_BADREC  63                 /* bad record number                  */

/* The arithmetic and string routines leave the number of the first error    */
/* here.  Code that can raise one tests it right after the call; the engine  */
/* clears it before each step and applies the game's error trap.             */

extern SHORT yterr;

VOID ytu_error(SHORT err);

/* ---- Arithmetic with the results of the original's run-time ------------- */

/* A double as the original keeps it: 56 bits of mantissa, one more byte     */
/* than C has.  m[3] is the top word with the leading 1 stored, the low      */
/* byte of m[0] is zero.  The value is 0.m * 2^(e-128); e = 0 is zero.       */

typedef struct {
     USHORT m[4];
     SHORT e;
     SHORT neg;
} YTDBL;

/* Single precision, one operation per call                                  */
FLOAT sadd(FLOAT a,FLOAT b);
FLOAT ssub(FLOAT a,FLOAT b);
FLOAT smul(FLOAT a,FLOAT b);
FLOAT sdiv(FLOAT a,FLOAT b);
FLOAT sint(FLOAT a);                   /* INT()                              */
FLOAT sfix(FLOAT a);                   /* FIX()                              */
FLOAT dtos(DOUBLE d);                  /* double to single                   */
SHORT scint(DOUBLE d);                 /* to integer, half away from zero    */
SHORT sidx(DOUBLE d);                  /* the same, for subscripts           */
LONG srec(DOUBLE d);                   /* record number: cut, at least 1     */
DOUBLE dint(DOUBLE d);                 /* INT() of a double                  */
DOUBLE dfrac(DOUBLE d,FLOAT c);        /* INT(d * c), c not a whole number   */

/* 56-bit helpers, used by the text conversions too                          */
VOID qd_from(YTDBL *q,DOUBLE d);
DOUBLE qd_to(const YTDBL *q);          /* extra bits kept as a sticky bit    */
VOID qd_mul(YTDBL *r,const YTDBL *a,const YTDBL *b);
VOID qd_div(YTDBL *r,const YTDBL *a,const YTDBL *b);
VOID qd_prod(USHORT *p,const YTDBL *a,const YTDBL *b);  /* all 128 bits      */
VOID qd_norm(YTDBL *q,SHORT sticky);   /* normalize and round to 56 bits     */

/* ---- The original's number format in the data files --------------------- */

FLOAT mbf2s(const UCHAR *p);           /* 4 stored bytes to single (CVS)     */
VOID s2mbf(UCHAR *p,FLOAT f);          /* single to 4 stored bytes (MKS$)    */

/* ---- The original's random numbers -------------------------------------- */

#define YTRND_START 5L                 /* seed when a program starts         */

FLOAT ytu_rnd(ULONG *seed);             /* RND: 0 or more, less than 1        */
VOID ytu_randomize(ULONG *seed,FLOAT x);

/* ---- Numbers to text, text to numbers, string functions ----------------- */

/* Every routine that builds a string takes the size of the destination and  */
/* always leaves it terminated.  Those that return a CHAR * return dst.      */

CHAR *ytu_strs(CHAR *dst,USHORT size,FLOAT f);       /* STR$ of a single      */
CHAR *ytu_strd(CHAR *dst,USHORT size,DOUBLE d);      /* STR$ of a double      */
CHAR *ytu_strx(CHAR *dst,USHORT size,const YTDBL *q);
DOUBLE ytu_val(const CHAR *s);                       /* VAL                   */
VOID ytu_valx(YTDBL *q,const CHAR *s);

/* PRINT USING.  types has one letter per value: f single (passed as a       */
/* double), d double, x YTDBL *, s string, p two doubles, a / b * 100.       */
CHAR *ytu_using(CHAR *dst,USHORT size,const CHAR *fmt,const CHAR *types,...);
CHAR *ytu_vusing(CHAR *dst,USHORT size,const CHAR *fmt,const CHAR *types,
     va_list ap);

CHAR *ytu_copy(CHAR *dst,USHORT size,const CHAR *src);
CHAR *ytu_cat(CHAR *dst,USHORT size,const CHAR *src);
CHAR *ytu_left(CHAR *dst,USHORT size,const CHAR *src,SHORT n);
CHAR *ytu_right(CHAR *dst,USHORT size,const CHAR *src,SHORT n);
CHAR *ytu_mid(CHAR *dst,USHORT size,const CHAR *src,SHORT pos,SHORT n);
SHORT ytu_instr(SHORT start,const CHAR *s,const CHAR *what);
SHORT ytu_len(const CHAR *s);
VOID ytu_trims(CHAR *s);                /* name into standard form, in place  */
VOID ytu_upper(CHAR *s);                /* to upper case, in place            */

#endif                                 /* YTUTIL_H                           */

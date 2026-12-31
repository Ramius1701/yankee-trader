/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTUTIL.C - Numbers: the arithmetic, stored formats and random numbers. *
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

#include <math.h>
#include "YTUTIL.H"

/* ---- Arithmetic with the results of the original's run-time ------------- */

SHORT yterr = 0;

VOID
ytu_error(                              /* note an error, the first one wins  */
SHORT err)
{
     if (yterr == 0) {
          yterr = err;
     }
}

static FLOAT
topack(                                /* round to single, check the range   */
DOUBLE d)                              /*   to nearest, a tie to the even    */
{                                      /*   one; not left to the compiler,   */
     DOUBLE m,r;                       /*   whose libraries differ           */
     LONG i;
     INT x;

     if (d == 0.0) {
          return 0.0f;
     }
     m = frexp(fabs(d),&x) * 16777216.0;
     i = (LONG)m;
     r = m - (DOUBLE)i;
     if (r > 0.5 || (r == 0.5 && (i & 1))) {
          i++;
     }
     if (i == 16777216L) {
          i = 8388608L;
          x++;
     }
     if (x > 127) {
          ytu_error(YTE_OVERFLOW);
          return 0.0f;
     }
     if (x < -127) {
          return 0.0f;
     }
     m = ldexp((DOUBLE)i,x - 24);
     return (FLOAT)(d < 0.0 ? -m : m);
}

FLOAT
sadd(                                  /* a + b                              */
FLOAT a,
FLOAT b)
{
     DOUBLE x,y;

     /* An operand more than 24 places smaller is dropped before rounding    */
     if (a != 0.0f && b != 0.0f) {
          INT ea,eb;

          (VOID)frexp((DOUBLE)a,&ea);
          (VOID)frexp((DOUBLE)b,&eb);
          if (ea - eb > 24) {
               return a;
          }
          if (eb - ea > 24) {
               return b;
          }
     }
     x = (DOUBLE)a;
     y = (DOUBLE)b;
     return topack(x + y);
}

FLOAT
ssub(                                  /* a - b                              */
FLOAT a,
FLOAT b)
{
     return sadd(a,-b);
}

FLOAT
smul(                                  /* a * b                              */
FLOAT a,
FLOAT b)
{
     return topack((DOUBLE)a * (DOUBLE)b);
}

FLOAT
sdiv(                                  /* a / b                              */
FLOAT a,
FLOAT b)
{
     if (b == 0.0f) {
          ytu_error(YTE_DIVZERO);
          return 0.0f;
     }
     return topack((DOUBLE)a / (DOUBLE)b);
}

FLOAT
sint(                                  /* INT: whole part, downward          */
FLOAT a)
{
     return (FLOAT)floor((DOUBLE)a);
}

FLOAT
sfix(                                  /* FIX: whole part, toward zero       */
FLOAT a)
{
     return (FLOAT)(a < 0.0f ? ceil((DOUBLE)a) : floor((DOUBLE)a));
}

FLOAT
dtos(                                  /* double to single                   */
DOUBLE d)
{
     return topack(d);
}

SHORT
scint(                                 /* value to integer                   */
DOUBLE d)
{
     DOUBLE w;

     w = floor(fabs(d) + 0.5);
     if (d < 0.0) {
          w = -w;
     }
     if (w < -32768.0 || w > 32767.0 || d <= -32768.5) {
          ytu_error(YTE_OVERFLOW);
          return 0;
     }
     return (SHORT)w;
}

SHORT
sidx(                                  /* value used as a subscript          */
DOUBLE d)
{
     return scint(d);
}

LONG
srec(                                  /* value used as a record number      */
DOUBLE d)
{
     if (d < 1.0 || d >= 2147483648.0) {
          ytu_error(YTE_BADREC);
          return 0L;
     }
     return (LONG)d;
}

DOUBLE
dint(                                  /* INT of a double                    */
DOUBLE d)
{
     return floor(d);
}

DOUBLE
dfrac(                                 /* INT(d * c)                         */
DOUBLE d,
FLOAT c)
{
     YTDBL a,b,r;

     qd_from(&a,d);
     qd_from(&b,(DOUBLE)c);
     qd_mul(&r,&a,&b);
     return floor(qd_to(&r));          /* the sticky bit keeps this exact    */
}

VOID
qd_from(                               /* C double to 56-bit double          */
YTDBL *q,
DOUBLE d)
{
     INT x;
     SHORT i;

     q->neg = (d < 0.0);
     for (i = 0 ; i < 4 ; i++) {
          q->m[i] = 0;
     }
     q->e = 0;
     if (d == 0.0) {
          return;
     }
     d = frexp(fabs(d),&x);
     if (x > 127) {
          ytu_error(YTE_OVERFLOW);
          return;
     }
     if (x < -127) {
          return;
     }
     q->e = (SHORT)(x + 128);
     for (i = 3 ; i >= 0 ; i--) {
          d *= 65536.0;
          q->m[i] = (USHORT)(ULONG)d;
          d -= (DOUBLE)q->m[i];
     }
}

DOUBLE
qd_to(                                 /* 56-bit double to C double          */
const YTDBL *q)
{
     DOUBLE d;
     USHORT lo;

     if (q->e == 0) {
          return 0.0;
     }
     lo = q->m[0];
     if (lo & 0x07FF) {                /* 53 bits kept, the rest is sticky   */
          lo = (USHORT)((lo & 0xF800) | 0x0800);
     }
     d = ((DOUBLE)q->m[3] * 65536.0 + (DOUBLE)q->m[2]) * 4294967296.0;
     d += (DOUBLE)q->m[1] * 65536.0 + (DOUBLE)lo;
     d = ldexp(d,(INT)q->e - 128 - 64);
     return q->neg ? -d : d;
}

VOID
qd_norm(                               /* normalize and round to 56 bits     */
YTDBL *q,                              /*   m as a 64-bit fraction           */
SHORT sticky)                          /*   nonzero bits were lost below it  */
{
     SHORT i;
     ULONG c;

     if ((q->m[0] | q->m[1] | q->m[2] | q->m[3]) == 0) {
          q->e = 0;
          return;
     }
     while ((q->m[3] & 0x8000) == 0) {
          for (i = 3 ; i > 0 ; i--) {
               q->m[i] = (USHORT)((q->m[i] << 1) | (q->m[i-1] >> 15));
          }
          q->m[0] = (USHORT)(q->m[0] << 1);
          q->e--;
     }
     if (sticky) {
          q->m[0] |= 1;
     }
     c = (ULONG)(q->m[0] & 0xFF);
     q->m[0] &= 0xFF00;
     if (c > 0x80 || (c == 0x80 && (q->m[0] & 0x0100))) {
          c = 0x0100;
          for (i = 0 ; i < 4 && c ; i++) {
               c += q->m[i];
               q->m[i] = (USHORT)(c & 0xFFFFUL);
               c >>= 16;
          }
          if (c) {
               q->m[3] = 0x8000;
               q->e++;
          }
     }
     if (q->e > 255) {
          ytu_error(YTE_OVERFLOW);
          q->e = 0;
     }
     else if (q->e < 0) {
          q->e = 0;
     }
}

VOID
qd_prod(                               /* the mantissas multiplied           */
USHORT *p,                             /*   8 words, lowest first            */
const YTDBL *a,
const YTDBL *b)
{
     SHORT i,j;
     ULONG c;

     for (i = 0 ; i < 8 ; i++) {
          p[i] = 0;
     }
     for (i = 0 ; i < 4 ; i++) {
          c = 0;
          for (j = 0 ; j < 4 ; j++) {
               c += (ULONG)a->m[i] * (ULONG)b->m[j] + (ULONG)p[i+j];
               p[i+j] = (USHORT)(c & 0xFFFFUL);
               c >>= 16;
          }
          p[i+4] = (USHORT)c;
     }
}

VOID
qd_mul(                                /* r = a * b                          */
YTDBL *r,
const YTDBL *a,
const YTDBL *b)
{
     USHORT p[8];
     SHORT i;
     YTDBL t;

     t = *a;
     t.neg = (SHORT)(a->neg != b->neg);
     t.e = (SHORT)(a->e + b->e - 128);
     if (a->e == 0 || b->e == 0) {
          t.e = 0;
          *r = t;
          return;
     }
     qd_prod(p,a,b);
     if ((p[7] & 0x8000) == 0) {       /* at most one place short            */
          for (i = 7 ; i > 0 ; i--) {
               p[i] = (USHORT)((p[i] << 1) | (p[i-1] >> 15));
          }
          p[0] = (USHORT)(p[0] << 1);
          t.e--;
     }
     for (i = 0 ; i < 4 ; i++) {
          t.m[i] = p[i+4];
     }
     qd_norm(&t,(SHORT)((p[0] | p[1] | p[2] | p[3]) != 0));
     *r = t;
}

VOID
qd_div(                                /* r = a / b, b not zero              */
YTDBL *r,
const YTDBL *a,
const YTDBL *b)
{
     USHORT n[5],q[5],d[5];
     SHORT i,k,ge;
     ULONG c;
     YTDBL t;

     if (b->e == 0) {
          ytu_error(YTE_DIVZERO);
          return;
     }
     t = *a;
     if (a->e == 0) {
          *r = t;
          return;
     }
     for (i = 0 ; i < 4 ; i++) {
          n[i] = a->m[i];
          d[i] = b->m[i];
          q[i] = 0;
     }
     n[4] = d[4] = q[4] = 0;
     for (k = 0 ; k < 65 ; k++) {      /* one bit at a time,
           first bit is 1's */
          ge = 1;
          for (i = 4 ; i >= 0 ; i--) {
               if (n[i] != d[i]) {
                    ge = (SHORT)(n[i] > d[i]);
                    break;
               }
          }
          for (i = 4 ; i > 0 ; i--) {
               q[i] = (USHORT)((q[i] << 1) | (q[i-1] >> 15));
          }
          q[0] = (USHORT)((q[0] << 1) | ge);
          if (ge) {
               c = 1;
               for (i = 0 ; i < 5 ; i++) {
                    c += (ULONG)n[i] + (ULONG)(USHORT)~d[i];
                    n[i] = (USHORT)(c & 0xFFFFUL);
                    c >>= 16;
               }
          }
          for (i = 4 ; i > 0 ; i--) {
               n[i] = (USHORT)((n[i] << 1) | (n[i-1] >> 15));
          }
          n[0] = (USHORT)(n[0] << 1);
     }
     ge = (SHORT)((n[0] | n[1] | n[2] | n[3] | n[4]) != 0);
     t.neg = (SHORT)(a->neg != b->neg);
     t.e = (SHORT)(a->e - b->e + 128);
     if (q[4]) {                       /* quotient is 1 or more              */
          ge |= (SHORT)(q[0] & 1);
          for (i = 0 ; i < 4 ; i++) {
               q[i] = (USHORT)((q[i] >> 1) | (q[i+1] << 15));
          }
          t.e++;
     }
     for (i = 0 ; i < 4 ; i++) {
          t.m[i] = q[i];
     }
     qd_norm(&t,ge);
     *r = t;
}

/* ---- The original's number format in the data files --------------------- */

/* Byte 3 is the exponent (0 means zero, whatever the other bytes hold), the */
/* top bit of byte 2 the sign, the other 23 bits the mantissa without its    */
/* leading 1, low byte first.                                                */

FLOAT
mbf2s(                                 /* stored bytes to single             */
const UCHAR *p)
{
     LONG m;
     DOUBLE d;

     if (p[3] == 0) {
          return 0.0f;
     }
     m = (LONG)p[0] | ((LONG)p[1] << 8) | ((LONG)(p[2] | 0x80) << 16);
     d = ldexp((DOUBLE)m,(INT)p[3] - 128 - 24);
     return (FLOAT)((p[2] & 0x80) ? -d : d);
}

VOID
s2mbf(                                 /* single to stored bytes             */
UCHAR *p,
FLOAT f)
{
     INT x;
     LONG m;
     DOUBLE d;

     p[0] = p[1] = p[2] = p[3] = 0;
     d = frexp(fabs((DOUBLE)f),&x);
     if (f == 0.0f || x < -127) {
          return;
     }
     if (x > 127) {
          ytu_error(YTE_OVERFLOW);
          return;
     }
     m = (LONG)(d * 16777216.0);
     p[0] = (UCHAR)(m & 0xFF);
     p[1] = (UCHAR)((m >> 8) & 0xFF);
     p[2] = (UCHAR)(((m >> 16) & 0x7F) | (f < 0.0f ? 0x80 : 0));
     p[3] = (UCHAR)(x + 128);
}

/* ---- The original's random numbers -------------------------------------- */

FLOAT
ytu_rnd(                                /* next random number                 */
ULONG *seed)                           /*   24 bits, one per player          */
{
     *seed = (*seed * 0x343FDUL + 0x1A9EC3UL) & 0xFFFFFFUL;
     return (FLOAT)((DOUBLE)*seed / 16777216.0);
}

VOID
ytu_randomize(                          /* RANDOMIZE x                        */
ULONG *seed,
FLOAT x)
{
     UCHAR b[4];

     s2mbf(b,x);
     *seed = (*seed & 0xFFUL) | ((ULONG)(b[0] ^ b[2]) << 8) |
             ((ULONG)(b[1] ^ b[3]) << 16);
}

/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTUTIL2.C - Strings: copying, searching and formatting.                *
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

#include <stdarg.h>
#include <string.h>
#include "YTUTIL.H"

static const SHORT p10idx[] = {        /* power of ten that brings a value  */
                                       /*   to 7-9 or 16-17 whole digits     */
     -30,-30,-30,-29,-29,-29,-28,-28,-28,-27,-27,-27,-27,-26,
     -26,-26,-25,-25,-25,-24,-24,-24,-24,-23,-23,-23,-22,-22,
     -22,-21,-21,-21,-21,-20,-20,-20,-19,-19,-19,-18,-18,-18,
     -18,-17,-17,-17,-16,-16,-16,-15,-15,-15,-15,-14,-14,-14,
     -13,-13,-13,-12,-12,-12,-12,-11,-11,-11,-10,-10,-10,-9,
     -9,-9,-9,-8,-8,-8,-7,-7,-7,-6,-6,-6,-6,-5,
     -5,-5,-4,-4,-4,-3,-3,-3,-3,-2,-2,-2,-1,-1,
     -1,0,0,0,0,1,1,1,2,2,2,3,3,3,
     4,4,4,4,5,5,5,6,6,6,7,7,7,7,
     8,8,8,9,9,9,10,10,10,10,11,11,11,12,
     12,12,13,13,13,13,14,14,14,15,15,15,16,16,
     16,16,17,17,17,18,18,18,19,19,19,19,20,20,
     20,21,21,21,22,22,22,22,23,23,23,24,24,24,
     25,25,25,25,26,26,26,27,27,27,28,28,28,28,
     29,29,29,30,30,30,31,31,31,32,32,32,32,33,
     33,33,34,34,34,35,35,35,35,36,36,36,37,37,
     37,38,38,38,38,39,39,39,40,40,40,41,41,41,
     41,42,42,42,43,43,43,44,44,44,44,45,45,45,
     46,46,46,47,47,47,47,48,48,48,49,49,49,50,
     50,50,50,51,51,51,52,52,52,53,53,53,53,54,
     54,54,55,55,55,56,56
};

static const USHORT p10tab[][5] = {    /* 1E-30 to 1E56: mantissa, exponent */
     {0xFC00,0x5E14,0x5FF7,0xA242,29},
     {0x3B00,0x359A,0xF7F5,0xCAD2,32},
     {0xCA00,0x8300,0xB5F2,0xFD87,35},
     {0x7E00,0x91E0,0xD1B7,0x9E74,39},
     {0x9E00,0x7658,0x0625,0xC612,42},
     {0xC500,0xD3EE,0x87AE,0xF796,45},
     {0x3B00,0x4475,0x14CD,0x9ABE,49},
     {0x8A00,0x9592,0x9A00,0xC16D,52},
     {0x2D00,0xBAF7,0x0080,0xF1C9,55},
     {0x7C00,0x74DA,0xA050,0x971D,59},
     {0x1B00,0x9211,0x0864,0xBCE5,62},
     {0x6200,0xB695,0x4A7D,0xEC1E,65},
     {0x5D00,0x921D,0xEE8E,0x9392,69},
     {0xB400,0x36A4,0xAA32,0xB877,72},
     {0xE100,0xC44D,0x94BE,0xE695,75},
     {0xAD00,0x3AB0,0x7CF7,0x901D,79},
     {0xD800,0x095C,0xDC35,0xB424,82},
     {0x0E00,0x4BB4,0x1342,0xE12E,85},
     {0x8900,0x6F50,0xCC09,0x8CBC,89},
     {0xAB00,0xCB24,0xFF0B,0xAFEB,92},
     {0xD600,0xBDED,0xFECE,0xDBE6,95},
     {0xA600,0x36B4,0x5F41,0x8970,99},
     {0xCF00,0x8461,0x7711,0xABCC,102},
     {0x4300,0xE57A,0x94D5,0xD6BF,105},
     {0x6A00,0xAF6C,0xBD05,0x8637,109},
     {0x8400,0x1B47,0xAC47,0xA7C5,112},
     {0x6500,0xE219,0x1758,0xD1B7,115},
     {0xDF00,0x8D4F,0x6E97,0x8312,119},
     {0xD700,0x70A3,0x0A3D,0xA3D7,122},
     {0xCD00,0xCCCC,0xCCCC,0xCCCC,125},
     {0x0000,0x0000,0x0000,0x8000,129},
     {0x0000,0x0000,0x0000,0xA000,132},
     {0x0000,0x0000,0x0000,0xC800,135},
     {0x0000,0x0000,0x0000,0xFA00,138},
     {0x0000,0x0000,0x0000,0x9C40,142},
     {0x0000,0x0000,0x0000,0xC350,145},
     {0x0000,0x0000,0x0000,0xF424,148},
     {0x0000,0x0000,0x8000,0x9896,152},
     {0x0000,0x0000,0x2000,0xBEBC,155},
     {0x0000,0x0000,0x2800,0xEE6B,158},
     {0x0000,0x0000,0xF900,0x9502,162},
     {0x0000,0x0000,0xB740,0xBA43,165},
     {0x0000,0x0000,0xA510,0xE8D4,168},
     {0x0000,0x0000,0xE72A,0x9184,172},
     {0x0000,0x8000,0x20F4,0xB5E6,175},
     {0x0000,0xA000,0xA931,0xE35F,178},
     {0x0000,0x0400,0xC9BF,0x8E1B,182},
     {0x0000,0xC500,0xBC2E,0xB1A2,185},
     {0x0000,0x7640,0x6B3A,0xDE0B,188},
     {0x0000,0x89E8,0x2304,0x8AC7,192},
     {0x0000,0xAC62,0xEBC5,0xAD78,195},
     {0x8000,0x177A,0x26B7,0xD8D7,198},
     {0x9000,0x6EAC,0x7832,0x8786,202},
     {0xB400,0x0A57,0x163F,0xA968,205},
     {0xA100,0xCCED,0x1BCE,0xD3C2,208},
     {0x8500,0x4014,0x5161,0x8459,212},
     {0xA600,0x9019,0xA5B9,0xA56F,215},
     {0x0F00,0xF420,0x8F27,0xCECB,218},
     {0x0A00,0xF894,0x3978,0x813F,222},
     {0x0C00,0x36B9,0x07D7,0xA18F,225},
     {0x4F00,0x0467,0xC9CD,0xC9F2,228},
     {0x2300,0x4581,0x7C40,0xFC6F,231},
     {0xB600,0x2B70,0xADA8,0x9DC5,235},
     {0xE300,0x364C,0x1912,0xC537,238},
     {0x1C00,0xC3E0,0xDF56,0xF684,241},
     {0x1100,0x3A6C,0x0B96,0x9A13,245},
     {0x1600,0xC907,0xCE7B,0xC097,248},
     {0xDB00,0xBB48,0xC21A,0xF0BD,251},
     {0x8900,0xB50D,0x9950,0x9676,255},
     {0xEB00,0xE250,0x3FA4,0xBC14,130},
     {0x2600,0x1AE5,0x4F8E,0xEB19,133},
     {0x3800,0xD0CF,0xD1B8,0x92EF,137},
     {0x0600,0x0503,0xC627,0xB7AB,140},
     {0xC700,0xC643,0xB7B0,0xE596,143},
     {0x5C00,0x7BEA,0x32CE,0x8F7E,147},
     {0xF400,0x1AE4,0xBF82,0xB35D,150},
     {0x3000,0xA19E,0x2F62,0xE035,153},
     {0xDE00,0xA502,0x3D9D,0x8C21,157},
     {0x9600,0x0E43,0x8D05,0xAF29,160},
     {0x7B00,0x51D4,0xF046,0xDAF3,163},
     {0xCD00,0xF324,0x762B,0x88D8,167},
     {0x0000,0xEFEE,0x93B6,0xAB0E,170},
     {0x8000,0xABE9,0x38A4,0xD5D2,173},
     {0xF000,0xEB71,0x6366,0x85A3,177},
     {0x6C00,0xA64E,0x3C40,0xA70C,180},
     {0x0700,0xCFE2,0x4B50,0xD0CF,183},
     {0x4500,0x81ED,0x8F12,0x8281,187}
};

#define P10IDX(e) (p10idx[(e) + 102])  /* first entry is for -102            */

#define DIGSIZ 32                      /* digits of a number, with headroom  */

typedef struct {
     CHAR neg;                         /* '-' or ' '                         */
     CHAR d[DIGSIZ];                   /* digits, no zero in front           */
     USHORT n;                         /* how many                           */
     USHORT x;                         /* times 10 to this power (signed)    */
} DIGITS;

typedef struct {                       /* output with a limit                */
     CHAR *p;
     USHORT left;
} YTOUT;

static VOID
put(                                   /* add one character                  */
YTOUT *o,
CHAR c)
{
     if (o->left > 1) {
          *o->p++ = c;
          *o->p = '\0';
          o->left--;
     }
}

static VOID
p10get(                                /* power of ten from the table        */
YTDBL *q,
SHORT n)
{
     SHORT i;

     for (i = 0 ; i < 4 ; i++) {
          q->m[i] = p10tab[n+30][i];
     }
     q->e = (SHORT)p10tab[n+30][4];
     q->neg = 0;
}

static VOID
decimal(                               /* whole number to digits             */
DIGITS *g,
USHORT *v)                             /*   four words, lowest first         */
{
     CHAR t[DIGSIZ];
     SHORT i,n;
     ULONG c;

     n = 0;
     while (v[0] | v[1] | v[2] | v[3]) {
          c = 0;
          for (i = 3 ; i >= 0 ; i--) {
               c = (c << 16) | v[i];
               v[i] = (USHORT)(c / 10);
               c %= 10;
          }
          t[n++] = (CHAR)('0' + (SHORT)c);
     }
     g->n = (USHORT)n;
     for (i = 0 ; i < n ; i++) {
          g->d[i] = t[n-1-i];
     }
}

static VOID
digits(                                /* number to decimal digits           */
DIGITS *g,
const YTDBL *q,
GBOOL dbl)                             /*   double (else single)             */
{
     YTDBL t;
     SHORT i,k,n;
     USHORT v[8],lo,hi,tl,th,frac;
     ULONG p;

     memset(g->d,'0',sizeof(g->d));
     if (q->e == 0) {
          g->neg = ' ';
          g->n = 1;
          g->x = 0;
          return;
     }
     g->neg = (CHAR)(q->neg ? '-' : ' ');
     n = P10IDX((dbl ? 185 : 153) - q->e);
     p10get(&t,n);
     k = (SHORT)((t.e + q->e) & 7);
     if (dbl) {
          qd_prod(v,q,&t);
          for (i = 0 ; i < 4 ; i++) {
               v[i] = v[i+4];
          }
          v[4] = 0;
          frac = (USHORT)((v[0] << k) & 0xFF);
          for (i = 0 ; i < 4 ; i++) {  /* down 8 places, less k              */
               p = ((ULONG)v[i+1] << 16) | v[i];
               v[i] = (USHORT)((p >> (8 - k)) & 0xFFFFUL);
          }
     }
     else {                            /* 24 by 32 bits                      */
          lo = (USHORT)((q->m[3] << 8) | (q->m[2] >> 8));
          hi = (USHORT)(q->m[3] >> 8);
          tl = (USHORT)((t.m[3] << 8) | (t.m[2] >> 8));
          th = (USHORT)(t.m[3] >> 8);
          p = (ULONG)lo * (ULONG)tl;
          i = (SHORT)((p & 0xFFFFUL) != 0);
          p = (p >> 16) + (ULONG)th * (ULONG)lo + (ULONG)hi * (ULONG)tl;
          if (i) {
               p |= 1UL;
          }
          p += ((ULONG)hi * (ULONG)th) << 16;
          p += ((ULONG)hi * (ULONG)(t.m[2] & 0xFF)) >> 8;
          frac = (USHORT)((p << k) & 0xFFUL);
          p >>= 8 - k;
          v[0] = (USHORT)(p & 0xFFFFUL);
          v[1] = (USHORT)(p >> 16);
          v[2] = v[3] = 0;
     }
     if (frac > 0x80 || (frac == 0x80 && (v[0] & 1))) {
          p = 1;
          for (i = 0 ; i < 4 ; i++) {
               p += v[i];
               v[i] = (USHORT)(p & 0xFFFFUL);
               p >>= 16;
          }
     }
     decimal(g,v);
     g->x = (USHORT)(-n);
}

static VOID
roundto(                               /* keep n digits, drop zeros behind   */
DIGITS *g,
USHORT n)
{
     CHAR c;
     USHORT i,was;

     i = g->n;
     if (n < g->n) {
          g->x = (USHORT)(g->x + g->n - n);
          g->n = i = n;
          c = g->d[i];
          g->d[i] = '0';
          if (c >= '5') {
               for (;;) {
                    if (g->n == 0) {
                         g->n = 1;
                         g->d[0] = '1';
                         i = 1;
                         break;
                    }
                    c = (CHAR)(g->d[--i] + 1);
                    if (c <= '9') {
                         g->d[i++] = c;
                         break;
                    }
                    g->x++;
                    g->n--;
               }
          }
     }
     was = g->n;
     while (g->n > 0) {
          g->n--;
          if (g->d[--i] != '0') {
               break;
          }
     }
     g->n++;
     g->x = (USHORT)(g->x + ((was - g->n) & 0xFF));
}

static VOID
expon(                                 /* two or three digits of exponent    */
YTOUT *o,
CHAR mark,
SHORT x)
{
     put(o,mark);
     put(o,(CHAR)(x < 0 ? '-' : '+'));
     if (x < 0) {
          x = (SHORT)-x;
     }
     if (x >= 100) {
          put(o,(CHAR)('0' + x / 100));
          x %= 100;
     }
     put(o,(CHAR)('0' + x / 10));
     put(o,(CHAR)('0' + x % 10));
}

static VOID
strnum(                                /* STR$                               */
CHAR *dst,
USHORT size,
const YTDBL *q,
GBOOL dbl)
{
     DIGITS g;
     YTOUT o;
     SHORT prec,x,pt,i,n;

     o.p = dst;
     o.left = size;
     *dst = '\0';
     prec = (SHORT)(dbl ? 16 : 7);
     digits(&g,q,dbl);
     roundto(&g,(USHORT)prec);
     put(&o,g.neg);
     x = (SHORT)g.x;
     n = (SHORT)g.n;
     pt = (SHORT)(x + n);              /* digits before the point            */
     if (x > prec || x < -prec || pt > prec) {
          put(&o,g.d[0]);
          if (n > 1) {
               put(&o,'.');
               for (i = 1 ; i < n ; i++) {
                    put(&o,g.d[i]);
               }
          }
          expon(&o,(CHAR)(dbl ? 'D' : 'E'),(SHORT)(pt - 1));
          return;
     }
     for (i = 0 ; i < pt ; i++) {
          put(&o,(CHAR)(i < n ? g.d[i] : '0'));
     }
     if (i < n) {
          put(&o,'.');
          for ( ; pt < 0 ; pt++) {
               put(&o,'0');
          }
          for ( ; i < n ; i++) {
               put(&o,g.d[i]);
          }
     }
}

CHAR *
ytu_strs(                               /* STR$ of a single                   */
CHAR *dst,
USHORT size,
FLOAT f)
{
     YTDBL q;

     qd_from(&q,(DOUBLE)f);
     strnum(dst,size,&q,FALSE);
     return dst;
}

CHAR *
ytu_strd(                               /* STR$ of a double                   */
CHAR *dst,
USHORT size,
DOUBLE d)
{
     YTDBL q;

     qd_from(&q,d);
     strnum(dst,size,&q,TRUE);
     return dst;
}

CHAR *
ytu_strx(                               /* STR$ of a 56-bit double            */
CHAR *dst,
USHORT size,
const YTDBL *q)
{
     strnum(dst,size,q,TRUE);
     return dst;
}

/*---------------------------------------------------------------------------*/
/* VAL                                                                       */
/*---------------------------------------------------------------------------*/

static CHAR
nextch(                                /* next character, blanks skipped     */
const CHAR **s)                        /*   letters as upper case            */
{
     CHAR c;

     while (**s == ' ' || **s == '\t' || **s == '\n') {
          (*s)++;
     }
     c = **s;
     if (c != '\0') {
          (*s)++;
     }
     if (c >= 'a' && c <= 'z') {
          c = (CHAR)(c - 32);
     }
     return c;
}

static SHORT
getsign(                               /* optional sign: 1 if minus          */
const CHAR **s)
{
     const CHAR *t;
     CHAR c;

     t = *s;
     c = nextch(&t);
     if (c == '-' || c == '+') {
          *s = t;
     }
     return (SHORT)(c == '-');
}

static VOID
scale(                                 /* q times 10 to the power x          */
YTDBL *q,
LONG x)
{
     YTDBL t;
     SHORT n;

     if (x == 0) {
          return;
     }
     if (x > 38) {
          ytu_error(YTE_OVERFLOW);
          return;
     }
     if (x < -55) {
          q->e = 0;
          return;
     }
     n = (SHORT)(x < 0 ? -x : x);
     p10get(&t,n);
     if (n > 38) {                     /* these are stored 2^128 too small   */
          q->e = (SHORT)((q->e - 128) & 0xFF);
     }
     if (x < 0) {
          qd_div(q,q,&t);
     }
     else {
          qd_mul(q,q,&t);
     }
}

VOID
ytu_valx(                               /* VAL, all 56 bits                   */
YTDBL *q,
const CHAR *s)
{
     const CHAR *start;
     CHAR c;
     SHORT i,neg,shift,max,step;
     GBOOL point,full,sticky;
     ULONG n;
     LONG x,ex;

     for (i = 0 ; i < 4 ; i++) {
          q->m[i] = 0;
     }
     q->neg = 0;
     q->e = 0;
     x = 0;
     neg = 0;
     sticky = FALSE;
     start = s;
     if (nextch(&s) == '&') {          /* &H hex, & or &O octal              */
          c = *s;
          shift = 3;
          max = 7;
          if (c == 'H' || c == 'h') {
               shift = 4;
               max = 15;
               s++;
          }
          else if (c == 'O' || c == 'o') {
               s++;
          }
          n = 0;
          for ( ; *s != '\0' ; s++) {
               c = *s;
               if (c >= 'a' && c <= 'z') {
                    c = (CHAR)(c - 32);
               }
               if (c >= '0' && c <= '9') {
                    i = (SHORT)(c - '0');
               }
               else if (c >= 'A' && c <= 'Z') {
                    i = (SHORT)(c - 'A' + 10);
               }
               else {
                    break;
               }
               if (i > max) {
                    break;
               }
               n = (n << shift) | (ULONG)i;
               if ((n & 0xFFFF0000UL) != 0 || ((n >> shift) & 0xE000UL) != 0) {
                    ytu_error(YTE_OVERFLOW);
                    return;
               }
          }
          if (n & 0x8000UL) {
               neg = 1;
               n = 0x10000UL - n;
          }
          q->m[0] = (USHORT)n;
     }
     else {
          s = start;
          neg = getsign(&s);
          point = full = FALSE;
          step = 0;
          for (;;) {
               const CHAR *t;

               t = s;
               c = nextch(&t);
               if (c == '.' && !point) {
                    s = t;
                    point = TRUE;
                    step--;
                    continue;
               }
               if (c < '0' || c > '9') {
                    break;
               }
               s = t;
               x += step;
               if (full) {
                    if (c != '0') {
                         sticky = TRUE;
                    }
                    continue;
               }
               n = (ULONG)(c - '0');
               for (i = 0 ; i < 4 ; i++) {
                    n += (ULONG)q->m[i] * 10UL;
                    q->m[i] = (USHORT)(n & 0xFFFFUL);
                    n >>= 16;
               }
               if (q->m[3] >= 0x1999) {
                    full = TRUE;
                    step++;
               }
          }
     }
     if (sticky) {
          q->m[0] |= 1;
     }
     q->e = 192;
     qd_norm(q,0);
     q->neg = neg;
     c = nextch(&s);
     if (c == 'E' || c == 'D') {
          neg = getsign(&s);
          ex = 0;
          while ((c = nextch(&s)) >= '0' && c <= '9') {
               if (ex < 32767L) {
                    ex = ex * 10 + (c - '0');
               }
          }
          x += neg ? -ex : ex;
     }
     scale(q,x);
}

DOUBLE
ytu_val(                                /* VAL                                */
const CHAR *s)                         /*   test yterr after typed input     */
{
     YTDBL q;

     ytu_valx(&q,s);
     return qd_to(&q);
}

/*---------------------------------------------------------------------------*/
/* PRINT USING                                                               */
/*---------------------------------------------------------------------------*/

#define F_EXP   1                      /* number shown with an exponent      */
#define F_WIDE  2                      /* and marked as too wide             */
#define F_COMMA 0x40

static VOID
field(                                 /* one number                         */
YTOUT *o,
const YTDBL *q,
GBOOL dbl,
USHORT flags,
USHORT whole,                          /*   places before the point          */
USHORT dec)                            /*   places after it, plus the point  */
{
     DIGITS g;
     USHORT ax,lead,sign,over,first,expo;
     SHORT pt,pad,i,nd,left;
     GBOOL zero,mark;

     /* The number of places is kept in the upper half of the power of ten   */
     /* when a number does not fit and is done again with an exponent; the   */
     /* exponent printed then is not the right one.  Kept as it was.         */

     digits(&g,q,dbl);
     sign = (USHORT)(g.neg == '-');
     lead = sign;                      /* places taken by the sign           */
     expo = 0;
     for (;;) {
          mark = FALSE;
          first = 0;
          if ((flags & F_EXP) == 0) {
               ax = (USHORT)(g.x + g.n);
               if (dec > 0) {
                    ax = (USHORT)(ax + dec - 1);
               }
               if ((SHORT)ax >= 0) {
                    roundto(&g,(USHORT)(ax & 0xFF));
               }
               if (g.d[0] == '0') {
                    g.x = 0xFFFF;
               }
               ax = (USHORT)(g.n + g.x);
               pt = (SHORT)(signed char)(ax & 0xFF);
               g.x = (USHORT)((g.x & 0xFF) | ((ax & 0xFF) << 8));
               over = 0;
               if ((SHORT)ax > 0) {
                    over = (USHORT)pt;
                    if (flags & F_COMMA) {
                         over = (USHORT)(pt + (pt - 1) / 3);
                         first = (USHORT)((pt - 1) % 3 + 1);
                    }
               }
          }
          else {
               i = (SHORT)(whole - 0);
               i--;                    /* a place for the sign               */
               if (i < 0) {
                    i = 0;
               }
               nd = (SHORT)(dec > 0 ? dec - 1 : 0);
               if (nd + i <= 0) {
                    nd = 1;
                    i++;
               }
               roundto(&g,(USHORT)(nd + i));
               if (g.d[0] == '0') {
                    ax = 0;
                    if (i != 0) {
                         i = 1;
                    }
               }
               else {
                    ax = (USHORT)(g.n + g.x - i);
               }
               expo = ax;
               pt = i;
               over = (USHORT)i;
               first = (USHORT)(ax >> 8);
          }
          pad = (SHORT)(over + lead - whole);
          if (pad <= 0) {
               break;
          }
          if (pad > 4) {
               flags |= F_EXP | F_WIDE;
               continue;
          }
          mark = TRUE;
          pad = 0;
          break;
     }
     if (flags & F_WIDE) {
          put(o,'%');
     }
     if (mark) {
          put(o,'%');
     }
     zero = FALSE;
     if (pad < 0 && pt <= 0) {
          pad++;
          zero = TRUE;
     }
     for ( ; pad < 0 ; pad++) {
          put(o,' ');
     }
     if (sign) {
          put(o,'-');
     }
     if (zero) {
          put(o,'0');
     }
     nd = 0;
     left = (SHORT)g.n;
     for (i = 0 ; i < pt ; i++) {
          if (i > 0 && --first == 0) {
               put(o,',');
               first = 3;
          }
          put(o,(CHAR)(left-- > 0 ? g.d[nd++] : '0'));
     }
     if (dec > 0) {
          put(o,'.');
          for (i = 1 ; i < (SHORT)dec ; i++) {
               if (pt < 0) {
                    put(o,'0');
                    pt++;
               }
               else {
                    put(o,(CHAR)(nd < (SHORT)g.n ? g.d[nd++] : '0'));
               }
          }
     }
     if (flags & F_EXP) {
          i = (SHORT)expo;
          put(o,(CHAR)(dbl ? 'D' : 'E'));
          put(o,(CHAR)(i < 0 ? '-' : '+'));
          if (i < 0) {
               i = (SHORT)-i;
          }
          put(o,(CHAR)(i >= 100 ? '%' : '0' + i / 10));
          put(o,(CHAR)('0' + i % 100 % 10));
     }
}

CHAR *
ytu_vusing(                             /* PRINT USING, no line end           */
CHAR *dst,
USHORT size,
const CHAR *fmt,
const CHAR *types,
va_list ap)
{
     YTOUT o;
     YTDBL a,b,q;
     const CHAR *p,*s;
     USHORT whole,dec,flags;
     SHORT i;

     o.p = dst;
     o.left = size;
     *dst = '\0';
     while (*fmt != '\0') {
          if (*fmt == '#') {
               if (*types == '\0') {
                    break;
               }
               whole = dec = flags = 0;
               for ( ; *fmt == '#' || *fmt == ',' ; fmt++) {
                    whole++;
                    if (*fmt == ',') {
                         flags = F_COMMA;
                    }
               }
               if (*fmt == '.') {
                    dec = 1;
                    for (fmt++ ; *fmt == '#' ; fmt++) {
                         dec++;
                    }
               }
               if (*types == 'x') {
                    q = *va_arg(ap,const YTDBL *);
               }
               else if (*types == 'p') {     /* two values: a / b * 100      */
                    qd_from(&a,va_arg(ap,DOUBLE));
                    qd_from(&b,va_arg(ap,DOUBLE));
                    q = a;
                    qd_div(&q,&a,&b);
                    qd_from(&b,100.0);
                    a = q;
                    qd_mul(&q,&a,&b);
               }
               else {
                    qd_from(&q,va_arg(ap,DOUBLE));
               }
               field(&o,&q,(GBOOL)(*types != 'f'),flags,whole,dec);
               types++;
               continue;
          }
          if (*fmt == '&' || *fmt == '\\') {
               p = fmt + 1;
               if (*fmt == '\\') {
                    while (*p == ' ') {
                         p++;
                    }
               }
               if (*fmt == '&' || *p == '\\') {
                    if (*types == '\0') {
                         break;
                    }
                    s = va_arg(ap,const CHAR *);
                    types++;
                    if (*fmt == '&') {
                         while (*s != '\0') {
                              put(&o,*s++);
                         }
                         fmt++;
                    }
                    else {
                         for (i = (SHORT)(p - fmt) ; i >= 0 ; i--) {
                              put(&o,(CHAR)(*s != '\0' ? *s++ : ' '));
                         }
                         fmt = p + 1;
                    }
                    continue;
               }
          }
          put(&o,*fmt++);
     }
     return dst;
}

CHAR *
ytu_using(                              /* the same with the values listed     */
CHAR *dst,
USHORT size,
const CHAR *fmt,
const CHAR *types,
...)
{
     va_list ap;

     va_start(ap,types);
     ytu_vusing(dst,size,fmt,types,ap);
     va_end(ap);
     return dst;
}

/*---------------------------------------------------------------------------*/
/* Strings                                                                   */
/*---------------------------------------------------------------------------*/

SHORT
ytu_len(                                /* LEN                                */
const CHAR *s)
{
     return (SHORT)strlen(s);
}

CHAR *
ytu_copy(                               /* dst = src                          */
CHAR *dst,
USHORT size,
const CHAR *src)
{
     size_t n;

     n = strlen(src);
     if (n >= size) {
          n = (size_t)size - 1;
     }
     memmove(dst,src,n);
     dst[n] = '\0';
     return dst;
}

CHAR *
ytu_cat(                                /* dst = dst + src                    */
CHAR *dst,
USHORT size,
const CHAR *src)
{
     size_t n;

     n = strlen(dst);
     if (n + 1 < size) {
          (VOID)ytu_copy(dst + n,(USHORT)(size - n),src);
     }
     return dst;
}

CHAR *
ytu_mid(                                /* MID$, first position is 1          */
CHAR *dst,                             /*   dst may be src                   */
USHORT size,
const CHAR *src,
SHORT pos,
SHORT n)
{
     size_t len,m;

     if (pos < 1 || n < 0) {
          ytu_error(YTE_ILLEGAL);
          n = 0;
          pos = 1;
     }
     len = strlen(src);
     if ((size_t)(pos - 1) > len) {
          pos = (SHORT)(len + 1);
     }
     len -= (size_t)(pos - 1);
     m = (size_t)n;
     if (m > len) {
          m = len;
     }
     if (m >= size) {
          m = (size_t)size - 1;
     }
     memmove(dst,src + pos - 1,m);
     dst[m] = '\0';
     return dst;
}

CHAR *
ytu_left(                               /* LEFT$                              */
CHAR *dst,
USHORT size,
const CHAR *src,
SHORT n)
{
     return ytu_mid(dst,size,src,1,n);
}

CHAR *
ytu_right(                              /* RIGHT$                             */
CHAR *dst,
USHORT size,
const CHAR *src,
SHORT n)
{
     SHORT len;

     len = ytu_len(src);
     if (n < 0) {
          return ytu_mid(dst,size,src,1,n);
     }
     if (n > len) {
          n = len;
     }
     return ytu_mid(dst,size,src,(SHORT)(len - n + 1),n);
}

SHORT
ytu_instr(                              /* INSTR: position from 1, or 0       */
SHORT start,
const CHAR *s,
const CHAR *what)
{
     const CHAR *p;

     if (start < 1) {
          ytu_error(YTE_ILLEGAL);
          return 0;
     }
     if (start > ytu_len(s)) {
          return 0;
     }
     p = strstr(s + start - 1,what);
     return p == NULL ? 0 : (SHORT)(p - s + 1);
}

VOID
ytu_trims(                              /* name into standard form            */
CHAR *s)
{
     SHORT i,j;
     USHORT c;
     GBOOL inword;

     for (i = 0 ; s[i] == ' ' ; i++) {
     }
     for (j = 0 ; s[i] != '\0' ; i++) {
          if (s[i] != ' ' || (s[i+1] != ' ' && s[i+1] != '\0')) {
               s[j++] = s[i];
          }
     }
     s[j] = '\0';
     inword = FALSE;
     for (i = 0 ; s[i] != '\0' ; i++) {
          c = (USHORT)(UCHAR)s[i];
          if (!inword && c > 96 && c < 123) {
               s[i] = (CHAR)(c - 32);
          }
          else if (inword && c > 64 && c < 91) {
               s[i] = (CHAR)(c + 32);
          }
          inword = (c >= 65 && c <= 90) || (c >= 96 && c <= 123) || c == 39;
     }
}

VOID
ytu_upper(                              /* to upper case                      */
CHAR *s)
{
     for ( ; *s != '\0' ; s++) {
          if ((UCHAR)*s > '@') {       /* above Z too, as the original       */
               *s = (CHAR)((UCHAR)*s & 0xDF);
          }
     }
}

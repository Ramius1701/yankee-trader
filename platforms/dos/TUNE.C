/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    TUNE.C - Music on the PC speaker, in the background.                   *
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

#include <conio.h>
#include <ctype.h>
#include <dos.h>
#include <stdlib.h>
#include "PLATDOS.H"

/* The game's tunes are strings for the PLAY statement of BASIC.  The notes  */
/* are put in a queue that the timer interrupt plays.  While music plays the */
/* timer runs FAST times as fast; the old handler still gets its 18.2 ticks. */

#define QSIZE   256
#define FAST    8
#define CLOCK   1193182.0
#define TICKS   (CLOCK / 65536.0 * FAST)

typedef struct {
     USHORT divisor;                   /* 0 = silence                        */
     USHORT ticks;
} NOTE;

static volatile NOTE queue[QSIZE];
static volatile USHORT head,tail;
static volatile USHORT left;           /* ticks of the note now playing      */
static USHORT count;                   /* for the old handler                */
static GBOOL running;
static VOID (__interrupt __far *oldvec)();

static SHORT tempo = 120;              /* these last from tune to tune       */
static SHORT length = 4;
static SHORT octave = 4;
static DOUBLE owed;                    /* part of a tick, carried over       */

static VOID
speaker(
USHORT divisor)
{
     if (divisor == 0) {
          outp(0x61,inp(0x61) & 0xFC);
     }
     else {
          outp(0x43,0xB6);
          outp(0x42,divisor & 0xFF);
          outp(0x42,divisor >> 8);
          outp(0x61,inp(0x61) | 3);
     }
}

static VOID
rate(                                  /* of the timer interrupt             */
USHORT divisor)
{
     outp(0x43,0x36);
     outp(0x40,divisor & 0xFF);
     outp(0x40,divisor >> 8);
}

static VOID __interrupt __far
tick(VOID)
{
     if (left > 0) {
          left--;
     }
     if (left == 0) {
          if (head != tail) {
               left = queue[head].ticks;
               speaker(queue[head].divisor);
               head = (head + 1) % QSIZE;
          }
          else {
               speaker(0);
          }
     }
     if (++count >= FAST) {
          count = 0;
          _chain_intr(oldvec);
     }
     outp(0x20,0x20);
}

VOID
tune_stop(VOID)
{
     if (running) {
          _disable();
          _dos_setvect(8,oldvec);
          rate(0);
          speaker(0);
          running = FALSE;
          _enable();
     }
     head = tail = left = 0;
}

static VOID
begin(VOID)
{
     if (!running) {
          _disable();
          oldvec = _dos_getvect(8);
          _dos_setvect(8,tick);
          rate((USHORT)(65536L / FAST));
          count = 0;
          running = TRUE;
          _enable();
     }
}

static VOID
add(                                   /* a note or a rest                   */
DOUBLE freq,
DOUBLE secs)
{
     USHORT next,n;

     owed += secs * TICKS;
     n = (USHORT)owed;
     owed -= n;
     if (n == 0) {
          return;
     }
     next = (tail + 1) % QSIZE;
     while (next == head) {            /* full: wait for a note to end       */
     }
     queue[tail].divisor = (USHORT)(freq > 0.0 ? CLOCK / freq : 0.0);
     queue[tail].ticks = n;
     tail = next;
}

static SHORT
number(                                /* number in a tune, or the default   */
const CHAR **p,
SHORT dflt)
{
     SHORT n;

     if (!isdigit((UCHAR)**p)) {
          return dflt;
     }
     n = 0;
     while (isdigit((UCHAR)**p)) {
          n = n * 10 + *(*p)++ - '0';
     }
     return n;
}

static DOUBLE
pitch(                                 /* of note n of an octave             */
SHORT n)
{
     DOUBLE f;

     n += octave * 12 - 33;            /* from the A of 440                  */
     f = 440.0;
     while (n > 0) {
          f *= 1.0594630943592953;
          n--;
     }
     while (n < 0) {
          f /= 1.0594630943592953;
          n++;
     }
     return f;
}

VOID
tune_play(
const CHAR *tune)
{
     static const SHORT step[7] = {9,11,0,2,4,5,7};     /* A to G            */
     SHORT n,len;
     DOUBLE secs;
     CHAR ch;

     begin();
     while (*tune != '\0') {
          ch = (CHAR)toupper((UCHAR)*tune++);
          switch (ch) {
          case 'M':                    /* MB: always in the background       */
               if (*tune != '\0') {
                    tune++;
               }
               break;
          case 'T':
               tempo = number(&tune,120);
               break;
          case 'L':
               length = number(&tune,4);
               break;
          case 'O':
               octave = number(&tune,4);
               break;
          case 'P':
               len = number(&tune,length);
               add(0.0,240.0 / tempo / len);
               break;
          default:
               if (ch < 'A' || ch > 'G') {
                    break;
               }
               n = step[ch - 'A'];
               if (*tune == '#' || *tune == '+') {
                    n++;
                    tune++;
               }
               else if (*tune == '-') {
                    n--;
                    tune++;
               }
               len = number(&tune,length);
               secs = 240.0 / tempo / len;
               add(pitch(n),secs * 7.0 / 8.0);
               add(0.0,secs / 8.0);
          }
     }
}

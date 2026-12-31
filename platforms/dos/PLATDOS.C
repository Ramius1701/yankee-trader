/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    PLATDOS.C - The door on DOS.                                           *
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bios.h>
#include <dos.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <process.h>
#include <share.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "YTUTIL.H"
#include "YTPLAT.H"
#include "PLATDOS.H"

#define ROWS    25
#define COLS    80
#define SECOND  18                     /* timer ticks, about                 */
#define CTRLC   3
#define MAXPAR  8                      /* numbers in an ANSI sequence        */

static const SERIAL *port;             /* NULL = local game                  */
static GBOOL started;
static UCHAR __far *video;
static UCHAR attr = 7;
static SHORT bottom = ROWS;            /* last row that scrolls              */
static SHORT lrow = 1,lcol = 1;

extern VOID halt(VOID);                /* sleep to the next interrupt        */
#pragma aux halt = "sti" "hlt";

/*--- start and end ---------------------------------------------------------*/

const CHAR *
plat_usage(VOID)
{
     return "YT DROPFILE [-nolock]\n"
            "  DROPFILE  DORINFO1.DEF or DOOR.SYS\n"
            "  -nolock   allow more than one copy at a time";
}

VOID
plat_option(                           /* no more options here               */
const CHAR *arg)
{
     (VOID)arg;
}

static INT __far
harderr(                               /* drive not ready and the like       */
unsigned deverr,
unsigned errcode,
unsigned __far *devhdr)
{
     (VOID)deverr;
     (VOID)errcode;
     (VOID)devhdr;
     _hardresume(_HARDERR_FAIL);
     return 0;
}

static VOID
cursor(                                /* the BIOS cursor to a place         */
SHORT row,
SHORT col)
{
     union REGS r;

     r.h.ah = 2;
     r.h.bh = 0;
     r.h.dh = (UCHAR)(row - 1);
     r.h.dl = (UCHAR)(col - 1);
     int86(0x10,&r,&r);
}

static VOID
findscreen(VOID)                       /* where the text screen is           */
{
     union REGS r;

     r.h.ah = 0x0F;
     int86(0x10,&r,&r);
     video = (UCHAR __far *)MK_FP(r.h.al == 7 ? 0xB000 : 0xB800,0);
     r.h.ah = 3;
     r.h.bh = 0;
     int86(0x10,&r,&r);
     lrow = r.h.dh + 1;
     lcol = r.h.dl + 1;
}

static ULONG
ticks(VOID)                            /* count of the timer                 */
{
     return *(volatile ULONG __far *)MK_FP(0x40,0x6C);
}

VOID
plat_stop(VOID)
{
     ULONG from;

     if (!started) {
          return;
     }
     started = FALSE;
     tune_stop();
     if (port != NULL) {
          from = ticks();
          while (port->carrier() && !port->empty()
            && ticks() - from < 2 * SECOND) {
          }
          port->stop();
     }
     attr = 7;
     cursor(ROWS - 1,1);
}

static VOID
done(VOID)
{
     plat_stop();
}

static SHORT
format(                                /* 8N1, or 7 bits as the BBS says     */
const CHAR *parity)
{
     if (strchr(parity,'7') == NULL) {
          return 0x03;
     }
     if (strchr(parity,'N') != NULL) {
          return 0x02;
     }
     return strchr(parity,'O') != NULL ? 0x0A : 0x1A;
}

GBOOL
plat_start(
const YTDROP *d,
GBOOL *local)
{
     CHAR parity[DROPLEN];

     *local = d->port == 0 && !d->sock;
     if (d->sock) {
          printf("This drop file is for a caller on a network socket.\n");
          return FALSE;
     }
     if (!*local) {
          ytu_copy(parity,sizeof(parity),d->parity);
          ytu_upper(parity);
          if (fossil.start(d->port,0)) {
               port = &fossil;
          }
          else if (uart.start(d->port,format(parity))) {
               port = &uart;
          }
          else {
               printf("There is no serial port COM%d.\n",d->port);
               return FALSE;
          }
     }
     started = TRUE;
     atexit(done);
     signal(SIGINT,SIG_IGN);
     signal(SIGBREAK,SIG_IGN);
     _harderr(harderr);
     findscreen();
     bottom = ROWS - 1;
     plat_lclear();
     return TRUE;
}

/*--- clock -----------------------------------------------------------------*/

FLOAT
plat_timer(VOID)
{
     struct dostime_t t;

     _dos_gettime(&t);
     return (FLOAT)(t.hour * 3600.0 + t.minute * 60.0 + t.second
          + t.hsecond / 100.0);
}

VOID
plat_date(
CHAR *buf)
{
     struct dosdate_t d;

     _dos_getdate(&d);
     sprintf(buf,"%02d-%02d-%04d",d.month,d.day,d.year);
}

VOID
plat_time(
CHAR *buf)
{
     struct dostime_t t;

     _dos_gettime(&t);
     sprintf(buf,"%02d:%02d:%02d",t.hour,t.minute,t.second);
}

/*--- files -----------------------------------------------------------------*/

FILE *
plat_open(
const CHAR *name,
SHORT mode)
{
     FILE *fp;

     if (mode == PLAT_WRITE) {
          return fopen(name,"w+b");
     }
     if (mode == PLAT_READ) {
          return fopen(name,"rb");
     }
     fp = fopen(name,"r+b");
     if (fp == NULL && access(name,F_OK) != 0) {
          fp = fopen(name,"w+b");
     }
     return fp;
}

VOID
plat_kill(                             /* delete a file                      */
const CHAR *name)
{
     remove(name);
}

VOID
plat_rename(
const CHAR *from,
const CHAR *to)
{
     rename(from,to);
}

GBOOL
plat_lock(                             /* held until the program ends        */
const CHAR *name)
{
     return sopen(name,O_RDWR | O_CREAT | O_BINARY,SH_DENYRW,
          S_IREAD | S_IWRITE) >= 0 || errno != EACCES;
}

/*--- keys ------------------------------------------------------------------*/

static SHORT
keyboard(VOID)                         /* a key at this machine, or -1       */
{
     union REGS r;

     if (_bios_keybrd(_KEYBRD_READY) == 0) {
          return -1;
     }
     r.h.ah = 0;
     int86(0x16,&r,&r);
     if (r.h.al != 0 && r.h.al != 0xE0) {
          return r.h.al;
     }
     if (r.h.ah >= 0x3B && r.h.ah <= 0x44) {
          return PLAT_F1 + r.h.ah - 0x3B;
     }
     return -1;
}

SHORT
plat_key(
SHORT ms,
SHORT *src)
{
     SHORT ch,pass;

     for (pass = 0 ; pass < 2 ; pass++) {
          if (pass == 1) {
               if (ms <= 0) {
                    break;
               }
               plat_idle();
          }
          *src = PLAT_REMOTE;
          ch = port != NULL ? port->get() : -1;
          if (ch < 0) {
               *src = PLAT_LOCAL;
               ch = keyboard();
          }
          if (ch >= 0) {
               return ch;
          }
     }
     return -1;
}

GBOOL
plat_typed(
SHORT src)
{
     if (src == PLAT_LOCAL) {
          return keyboard() >= 0;
     }
     return port != NULL && port->waiting();
}

VOID
plat_idle(VOID)                        /* until the next interrupt           */
{
     union REGS r;

     int86(0x28,&r,&r);
     r.x.ax = 0x1680;
     int86(0x2F,&r,&r);
     halt();
}

/*--- caller ----------------------------------------------------------------*/

GBOOL
plat_carrier(VOID)
{
     return port == NULL || port->carrier();
}

VOID
plat_out(
const CHAR *buf,
USHORT n)
{
     ULONG from;

     if (port == NULL) {
          return;
     }
     for ( ; n > 0 ; n--,buf++) {
          from = ticks();
          while (!port->put((UCHAR)*buf)) {
               if (!port->carrier() || ticks() - from > 65 * SECOND) {
                    return;            /* gone, or held back for too long    */
               }
          }
     }
}

/*--- local screen ----------------------------------------------------------*/

static VOID
blank(                                 /* rows become empty                  */
SHORT from,
SHORT to)
{
     USHORT i;

     for (i = (from - 1) * COLS * 2 ; i < to * COLS * 2 ; i += 2) {
          video[i] = ' ';
          video[i + 1] = attr;
     }
}

static VOID
newrow(VOID)                           /* cursor down, scroll at the end     */
{
     if (lrow < bottom) {
          lrow++;
     }
     else if (lrow == bottom) {
          _fmemmove(video,video + COLS * 2,(bottom - 1) * COLS * 2);
          blank(bottom,bottom);
     }
}

static VOID
putone(                                /* a character on the screen          */
CHAR ch)
{
     USHORT at;

     switch (ch) {
     case '\r':
          lcol = 1;
          break;
     case '\n':
          newrow();
          break;
     case '\b':
          if (lcol > 1) {
               lcol--;
          }
          break;
     case 7:
          plat_beep();
          break;
     default:
          at = ((lrow - 1) * COLS + lcol - 1) * 2;
          video[at] = (UCHAR)ch;
          video[at + 1] = attr;
          if (++lcol > COLS) {
               lcol = 1;
               newrow();
          }
     }
}

GBOOL
plat_screen(VOID)
{
     return TRUE;
}

VOID
plat_lout(
const CHAR *buf,
USHORT n)
{
     for ( ; n > 0 ; n--) {
          putone(*buf++);
     }
     cursor(lrow,lcol);
}

VOID
plat_lattr(
SHORT fg,
SHORT bg)
{
     attr = (UCHAR)((fg & 15) | ((bg & 7) << 4) | (fg & 16 ? 0x80 : 0));
}

VOID
plat_lgoto(
SHORT row,
SHORT col)
{
     lrow = row;
     lcol = col;
     cursor(lrow,lcol);
}

VOID
plat_lpos(
SHORT *row,
SHORT *col)
{
     *row = lrow;
     *col = lcol;
}

VOID
plat_lclear(VOID)
{
     attr = 7;
     blank(1,ROWS);
     lrow = lcol = 1;
     cursor(1,1);
}

static VOID
sequence(                              /* carry out an ANSI sequence         */
CHAR what,
const SHORT *par,
SHORT n)
{
     static const UCHAR map[8] = {0,4,2,6,1,5,3,7};
     static SHORT srow = 1,scol = 1;
     SHORT i,p,one;

     one = n > 0 && par[0] > 0 ? par[0] : 1;
     switch (what) {
     case 'H':
     case 'f':
          lrow = one > bottom ? bottom : one;
          lcol = n > 1 && par[1] > 0 ? par[1] : 1;
          break;
     case 'A':
          lrow = lrow - one < 1 ? 1 : lrow - one;
          break;
     case 'B':
          lrow = lrow + one > bottom ? bottom : lrow + one;
          break;
     case 'C':
          lcol += one;
          break;
     case 'D':
          lcol = lcol - one < 1 ? 1 : lcol - one;
          break;
     case 's':
          srow = lrow;
          scol = lcol;
          break;
     case 'u':
          lrow = srow;
          lcol = scol;
          break;
     case 'J':
          blank(1,bottom);
          lrow = lcol = 1;
          break;
     case 'K':
          for (i = lcol ; i <= COLS ; i++) {
               p = ((lrow - 1) * COLS + i - 1) * 2;
               video[p] = ' ';
               video[p + 1] = attr;
          }
          break;
     case 'm':
          for (i = 0 ; i < n || i == 0 ; i++) {
               p = n > 0 ? par[i] : 0;
               if (p == 0) {
                    attr = 7;
               }
               else if (p == 1) {
                    attr |= 8;
               }
               else if (p == 5) {
                    attr |= 0x80;
               }
               else if (p == 7) {
                    attr = 0x70;
               }
               else if (p >= 30 && p <= 37) {
                    attr = (UCHAR)((attr & 0xF8) | map[p - 30]);
               }
               else if (p >= 40 && p <= 47) {
                    attr = (UCHAR)((attr & 0x8F) | (map[p - 40] << 4));
               }
          }
          break;
     }
     if (lcol > COLS) {
          lcol = COLS;
     }
}

VOID
plat_ansi(
const CHAR *buf,
USHORT n)
{
     static SHORT state;               /* 1 after Esc, 2 after [             */
     static SHORT par[MAXPAR];
     static SHORT count;
     CHAR ch;

     for ( ; n > 0 ; n--) {
          ch = *buf++;
          if (state == 0) {
               if (ch == 27) {
                    state = 1;
               }
               else {
                    putone(ch);
               }
          }
          else if (state == 1) {
               state = ch == '[' ? 2 : 0;
               count = 0;
               memset(par,0,sizeof(par));
          }
          else if (ch >= '0' && ch <= '9') {
               if (count == 0) {
                    count = 1;
               }
               par[count - 1] = par[count - 1] * 10 + ch - '0';
          }
          else if (ch == ';') {
               if (count == 0) {
                    count = 1;
               }
               if (count < MAXPAR) {
                    count++;
               }
          }
          else if (ch >= '@') {
               state = 0;
               sequence(ch,par,count);
          }
     }
     cursor(lrow,lcol);
}

VOID
plat_play(
const CHAR *tune)
{
     tune_play(tune);
}

VOID
plat_beep(VOID)                        /* as the BIOS does it                */
{
     union REGS r;

     r.x.ax = 0x0E07;
     r.x.bx = 0;
     int86(0x10,&r,&r);
}

/*--- plain console, for the utilities --------------------------------------*/

VOID
plat_conput(
const CHAR *text)
{
     if (!isatty(1)) {
          fputs(text,stdout);
          return;
     }
     findscreen();
     for ( ; *text != '\0' ; text++) {
          if (*text == '\n') {
               putone('\r');
          }
          putone(*text);
     }
     cursor(lrow,lcol);
}

SHORT
plat_conkey(VOID)
{
     SHORT ch;

     fflush(stdout);
     if (!isatty(0)) {
          ch = getchar();
          return ch == EOF ? -1 : ch == '\n' ? '\r' : ch;
     }
     while ((ch = keyboard()) < 0) {
          plat_idle();
     }
     return ch == CTRLC ? -1 : ch >= PLAT_F1 ? 0 : ch;
}

GBOOL
plat_conline(
CHAR *buf,
USHORT size)
{
     CHAR one[2];
     USHORT n;
     SHORT ch;

     if (!isatty(0)) {
          return fgets(buf,size,stdin) != NULL;
     }
     n = 0;
     one[1] = '\0';
     while ((ch = plat_conkey()) != '\r') {
          if (ch < 0) {
               return FALSE;
          }
          if (ch == '\b' && n > 0) {
               n--;
               plat_conput("\b \b");
          }
          else if (ch >= ' ' && n < size - 1) {
               one[0] = buf[n++] = (CHAR)ch;
               plat_conput(one);
          }
     }
     buf[n] = '\0';
     plat_conput("\n");
     return TRUE;
}

VOID
plat_concls(VOID)
{
     if (isatty(1)) {
          findscreen();
          blank(1,ROWS);
          cursor(1,1);
     }
}

VOID
plat_concol(
SHORT fg)
{
     attr = (UCHAR)(fg < 0 ? 7 : fg & 15);
}

GBOOL
plat_rundoor(                          /* in place of this program, there is */
const CHAR *drop)                      /*     no memory for both             */
{
     execl("YT.EXE","YT.EXE",drop,NULL);
     return FALSE;
}

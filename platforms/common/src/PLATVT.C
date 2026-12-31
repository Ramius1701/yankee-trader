/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    PLATVT.C - Keys and screen on a terminal.                              *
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
#include <string.h>
#include "YTPLAT.H"
#include "PLATVT.H"

/* Keys, telnet and the local screen, for the systems whose screen is a      */
/* terminal: Linux and Windows.  The platform's file supplies vt_look,       */
/* vt_show and vt_send.                                                      */

#define ROWS    25
#define COLS    80
#define IAC     255                    /* telnet command                     */
#define TELSB   250
#define TELSE   240

VTKEYS vt_here,vt_away;                /* this terminal, the caller          */
GBOOL vt_screen;                       /* there is a local screen            */
GBOOL vt_sock;                         /* the caller is a socket: telnet     */

static SHORT telnet;                   /* state in a telnet command          */
static GBOOL status;                   /* the screen has a row 25            */
static GBOOL offrow;                   /* cursor is on a row that is not     */
static SHORT lrow = 1,lcol = 1;

/*--- keys ------------------------------------------------------------------*/

VOID
vt_addkey(
VTKEYS *k,
SHORT ch)
{
     USHORT next;

     next = (USHORT)((k->tail + 1) % VT_KEYS);
     if (next != k->head) {
          k->key[k->tail] = ch;
          k->tail = next;
     }
}

static SHORT
function(                              /* function key of a sequence, or -1  */
const CHAR *seq)
{
     static const struct {
          const CHAR *seq;
          SHORT num;
     } tab[] = {
          {"OP",1},{"OQ",2},{"OR",3},{"OS",4},{"[11~",1},{"[12~",2},
          {"[13~",3},{"[14~",4},{"[15~",5},{"[[D",4},{"[[E",5},{"[17~",6},
          {"[18~",7},{"[19~",8},{"[20~",9},{"[21~",10}
     };
     USHORT i;

     for (i = 0 ; i < sizeof(tab) / sizeof(tab[0]) ; i++) {
          if (strcmp(seq,tab[i].seq) == 0) {
               return (SHORT)(PLAT_F1 + tab[i].num - 1);
          }
     }
     return -1;
}

static VOID
onekey(                                /* a byte from a keyboard             */
VTKEYS *k,
UCHAR ch,
GBOOL func)                            /* look for function keys             */
{
     SHORT f;

     if (k->esc > 0) {
          k->seq[k->esc - 1] = (CHAR)ch;
          k->seq[k->esc] = '\0';
          k->esc++;
          if (k->esc == 2 && ch != '[' && ch != 'O') {
               k->esc = 0;
               vt_addkey(k,27);
               vt_addkey(k,ch);
               return;
          }
          f = function(k->seq);
          if (f >= 0) {
               k->esc = 0;
               vt_addkey(k,f);
          }
          else if ((k->esc > 2 && ((ch >= 'A' && ch <= 'Z') || ch == '~'))
            || k->esc >= (SHORT)sizeof(k->seq)) {
               k->esc = 0;             /* some other key                     */
          }
          return;
     }
     if (ch == 27 && func) {
          k->esc = 1;
          return;
     }
     if (ch == '\n' || ch == '\0') {   /* CR LF and CR NUL are one key       */
          if (!k->aftercr && ch == '\n') {
               vt_addkey(k,'\r');
          }
          k->aftercr = FALSE;
          return;
     }
     k->aftercr = ch == '\r';
     vt_addkey(k,(SHORT)(ch == 127 ? 8 : ch));
}

VOID
vt_caller(                             /* a byte from the caller             */
UCHAR ch)
{
     if (vt_sock) {
          switch (telnet) {
          case 0:
               if (ch == IAC) {
                    telnet = 1;
                    return;
               }
               break;
          case 1:                      /* after IAC                          */
               if (ch == IAC) {
                    telnet = 0;
                    break;
               }
               telnet = (SHORT)(ch == TELSB ? 3 : ch > TELSB ? 2 : 0);
               return;
          case 2:                      /* option number                      */
               telnet = 0;
               return;
          case 3:                      /* inside a subnegotiation            */
               if (ch == IAC) {
                    telnet = 4;
               }
               return;
          default:
               telnet = (SHORT)(ch == TELSE ? 0 : 3);
               return;
          }
     }
     onekey(&vt_away,ch,FALSE);
}

VOID
vt_local(                              /* a byte from this terminal          */
UCHAR ch)
{
     onekey(&vt_here,ch,TRUE);
}

static SHORT
takekey(
VTKEYS *k)
{
     SHORT ch;

     if (k->head == k->tail) {
          return -1;
     }
     ch = k->key[k->head];
     k->head = (USHORT)((k->head + 1) % VT_KEYS);
     return ch;
}

SHORT
plat_key(
SHORT ms,
SHORT *src)
{
     SHORT ch,pass;

     for (pass = 0 ; pass < 2 ; pass++) {
          if (pass == 0) {
               vt_look(0);
          }
          else if (ms > 0) {
               vt_look(ms);
          }
          *src = PLAT_REMOTE;
          ch = takekey(&vt_away);
          if (ch < 0) {
               *src = PLAT_LOCAL;
               ch = takekey(&vt_here);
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
     vt_look(0);
     if (src == PLAT_LOCAL) {
          return takekey(&vt_here) >= 0;
     }
     return vt_away.head != vt_away.tail;
}

/*--- caller ----------------------------------------------------------------*/

VOID
plat_out(
const CHAR *buf,
USHORT n)
{
     USHORT i,from;

     from = 0;
     if (vt_sock) {
          for (i = 0 ; i < n ; i++) {  /* 255 is sent twice                  */
               if ((UCHAR)buf[i] == IAC) {
                    vt_send(buf + from,(USHORT)(i + 1 - from));
                    from = i;
               }
          }
     }
     vt_send(buf + from,(USHORT)(n - from));
}

/*--- local screen ----------------------------------------------------------*/

VOID
vt_text(                               /* text as it is, to this terminal    */
const CHAR *text)
{
     vt_show(text,(USHORT)strlen(text));
}

VOID
vt_open(                               /* there is a terminal                */
SHORT rows)                            /* its height, 0 = not known          */
{
     CHAR work[40];

     vt_screen = TRUE;
     status = rows == 0 || rows >= ROWS;
     if (status) {
          sprintf(work,"\033[0m\033[2J\033[1;%dr\033[1;1H",ROWS - 1);
          vt_text(work);
     }
}

VOID
vt_close(VOID)
{
     if (vt_screen) {
          vt_text("\033[0m");
          if (status) {
               vt_text("\033[r\033[25;1H\033[K\033[24;1H");
          }
          vt_text("\r\n");
     }
}

GBOOL
plat_screen(VOID)
{
     return vt_screen;
}

static USHORT
utf8(                                  /* one character of code page 437     */
UCHAR ch,
CHAR *dst)
{
     static const USHORT high[128] = {
          0x00C7,0x00FC,0x00E9,0x00E2,0x00E4,0x00E0,0x00E5,0x00E7,
          0x00EA,0x00EB,0x00E8,0x00EF,0x00EE,0x00EC,0x00C4,0x00C5,
          0x00C9,0x00E6,0x00C6,0x00F4,0x00F6,0x00F2,0x00FB,0x00F9,
          0x00FF,0x00D6,0x00DC,0x00A2,0x00A3,0x00A5,0x20A7,0x0192,
          0x00E1,0x00ED,0x00F3,0x00FA,0x00F1,0x00D1,0x00AA,0x00BA,
          0x00BF,0x2310,0x00AC,0x00BD,0x00BC,0x00A1,0x00AB,0x00BB,
          0x2591,0x2592,0x2593,0x2502,0x2524,0x2561,0x2562,0x2556,
          0x2555,0x2563,0x2551,0x2557,0x255D,0x255C,0x255B,0x2510,
          0x2514,0x2534,0x252C,0x251C,0x2500,0x253C,0x255E,0x255F,
          0x255A,0x2554,0x2569,0x2566,0x2560,0x2550,0x256C,0x2567,
          0x2568,0x2564,0x2565,0x2559,0x2558,0x2552,0x2553,0x256B,
          0x256A,0x2518,0x250C,0x2588,0x2584,0x258C,0x2590,0x2580,
          0x03B1,0x00DF,0x0393,0x03C0,0x03A3,0x03C3,0x00B5,0x03C4,
          0x03A6,0x0398,0x03A9,0x03B4,0x221E,0x03C6,0x03B5,0x2229,
          0x2261,0x00B1,0x2265,0x2264,0x2320,0x2321,0x00F7,0x2248,
          0x00B0,0x2219,0x00B7,0x221A,0x207F,0x00B2,0x25A0,0x00A0
     };
     static const USHORT low[32] = {
          0x0020,0x263A,0x263B,0x2665,0x2666,0x2663,0x2660,0x2022,
          0x25D8,0x25CB,0x25D9,0x2642,0x2640,0x266A,0x266B,0x263C,
          0x25BA,0x25C4,0x2195,0x203C,0x00B6,0x00A7,0x25AC,0x21A8,
          0x2191,0x2193,0x2192,0x2190,0x221F,0x2194,0x25B2,0x25BC
     };
     USHORT u;

     if (ch >= 32 && ch < 128) {
          dst[0] = (CHAR)ch;
          return 1;
     }
     u = ch >= 128 ? high[ch - 128] : low[ch];
     if (u < 0x80) {
          dst[0] = (CHAR)u;
          return 1;
     }
     if (u < 0x800) {
          dst[0] = (CHAR)(0xC0 | (u >> 6));
          dst[1] = (CHAR)(0x80 | (u & 0x3F));
          return 2;
     }
     dst[0] = (CHAR)(0xE0 | (u >> 12));
     dst[1] = (CHAR)(0x80 | ((u >> 6) & 0x3F));
     dst[2] = (CHAR)(0x80 | (u & 0x3F));
     return 3;
}

static VOID
show(                                  /* text to the terminal               */
const CHAR *buf,
USHORT n,
GBOOL ansi)                            /* Esc starts a sequence              */
{
     CHAR out[512];
     USHORT len;
     UCHAR ch;

     len = 0;
     for ( ; n > 0 ; n--,buf++) {
          ch = (UCHAR)*buf;
          if (len > sizeof(out) - 8) {
               vt_show(out,len);
               len = 0;
          }
          if (ch == '\r' || ch == '\n' || ch == '\b' || ch == 7
            || (ansi && ch == 27)) {
               out[len++] = (CHAR)ch;
          }
          else {
               len = (USHORT)(len + utf8(ch,out + len));
          }
     }
     vt_show(out,len);
}

VOID
plat_lout(
const CHAR *buf,
USHORT n)
{
     USHORT i;

     if (!vt_screen || offrow) {
          return;
     }
     show(buf,n,FALSE);
     for (i = 0 ; i < n ; i++) {       /* follow the cursor                  */
          switch (buf[i]) {
          case '\r':
               lcol = 1;
               break;
          case '\n':
               lrow = (SHORT)(lrow < ROWS - 1 ? lrow + 1 : lrow);
               break;
          case '\b':
               lcol = (SHORT)(lcol > 1 ? lcol - 1 : 1);
               break;
          case 7:
               break;
          default:
               if (++lcol > COLS) {
                    lcol = 1;
                    if (lrow < ROWS - 1) {
                         lrow++;
                    }
               }
          }
     }
}

VOID
plat_lattr(
SHORT fg,
SHORT bg)
{
     static const CHAR map[8] = {0,4,2,6,1,5,3,7};
     CHAR work[40];

     if (vt_screen) {
          sprintf(work,"\033[0;%s%s%d;%dm",fg & 8 ? "1;" : "",
               fg & 16 ? "5;" : "",30 + map[fg & 7],40 + map[bg & 7]);
          vt_text(work);
     }
}

VOID
plat_lgoto(
SHORT row,
SHORT col)
{
     CHAR work[40];

     lrow = row;
     lcol = col;
     offrow = row >= ROWS && !status;
     if (vt_screen && !offrow) {
          if (status) {
               sprintf(work,"\033[%d;%dH",row,col);
          }
          else {
               sprintf(work,"\r\033[%dG",col);
          }
          vt_text(work);
     }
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
     if (vt_screen) {
          vt_text("\033[0m\033[2J\033[1;1H");
     }
     lrow = lcol = 1;
}

VOID
plat_ansi(
const CHAR *buf,
USHORT n)
{
     if (vt_screen) {
          show(buf,n,TRUE);
     }
}

VOID
plat_play(                             /* no music here                      */
const CHAR *tune)
{
     (VOID)tune;
}

VOID
plat_beep(VOID)
{
     if (vt_screen) {
          vt_text("\007");
     }
}

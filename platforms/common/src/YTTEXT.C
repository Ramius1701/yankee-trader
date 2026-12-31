/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTTEXT.C - Building text and putting it on the screen.                 *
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
#include <math.h>
#include <string.h>
#include "YTENG.H"
#include "YTDATA.H"
#include "YTGAME.H"
#include "YTPLAT.H"

/* ---- Text, clock and number helpers ------------------------------------- */

#define RINGLEN 32

static CHAR ring[RINGLEN][LINSIZ];     /* results without a destination      */
static CHAR joined[KBSIZ];             /* one long result of yt_join         */
static SHORT ringat;

static CHAR *
temp(VOID)                             /* next buffer of the ring            */
{
     ringat = (SHORT)((ringat + 1) % RINGLEN);
     return ring[ringat];
}

VOID
yt_vfmt(                               /* %s and %% only                     */
CHAR *dst,
USHORT size,
const CHAR *fmt,
va_list ap)
{
     USHORT n;
     const CHAR *a;

     n = 0;
     for ( ; *fmt != '\0' && n + 1 < size ; fmt++) {
          if (*fmt == '%' && fmt[1] == 's') {
               fmt++;
               for (a = va_arg(ap,const CHAR *) ; *a != '\0' && n + 1 < size ;
                 a++) {
                    dst[n++] = *a;
               }
          }
          else {
               if (*fmt == '%' && fmt[1] == '%') {
                    fmt++;
               }
               dst[n++] = *fmt;
          }
     }
     dst[n] = '\0';
}

#ifndef YT_BBS                         /* a BBS has its own message files     */
const CHAR *
yt_msg(                                /* message as it is                   */
YTSES *s,
SHORT id)
{
     (VOID)s;
     return yt_msgs[id];
}
#endif

CHAR *
yt_text(                               /* message with values                */
YTSES *s,
SHORT id,
...)
{
     va_list ap;
     CHAR *p;

     p = temp();
     va_start(ap,id);
     yt_vfmt(p,LINSIZ,yt_msg(s,id),ap);
     va_end(ap);
     return p;
}

CHAR *
yt_fmt(                                /* message with values into dst       */
YTSES *s,
CHAR *dst,
USHORT size,
SHORT id,
...)
{
     va_list ap;
     CHAR work[LINSIZ];

     va_start(ap,id);
     yt_vfmt(work,sizeof(work),yt_msg(s,id),ap);
     va_end(ap);
     return ytu_copy(dst,size,work);    /* dst may be one of the values       */
}

CHAR *
yt_join(                               /* the same with a format given here  */
const CHAR *fmt,
...)
{
     va_list ap;
     CHAR *p;

     va_start(ap,fmt);
     yt_vfmt(joined,sizeof(joined),fmt,ap);
     va_end(ap);
     if (strlen(joined) < LINSIZ) {
          p = temp();
          ytu_copy(p,LINSIZ,joined);
          return p;
     }
     return joined;
}

CHAR *
strs(                                  /* STR$ of a single                   */
FLOAT f)
{
     return ytu_strs(temp(),LINSIZ,f);
}

CHAR *
strd(                                  /* STR$ of a double                   */
DOUBLE d)
{
     return ytu_strd(temp(),LINSIZ,d);
}

CHAR *
lefts(                                 /* first n characters                 */
const CHAR *text,
SHORT n)
{
     return ytu_left(temp(),LINSIZ,text,n);
}

CHAR *
yt_rights(                             /* last n characters                  */
const CHAR *text,
SHORT n)
{
     return ytu_right(temp(),LINSIZ,text,n);
}

CHAR *
mids(                                  /* n characters from pos              */
const CHAR *text,
SHORT pos,
SHORT n)
{
     return ytu_mid(temp(),LINSIZ,text,pos,n);
}

CHAR *
spaces(                                /* n blanks                           */
SHORT n)
{
     CHAR *p;

     p = temp();
     if (n < 0) {
          ytu_error(YTE_ILLEGAL);
          n = 0;
     }
     if (n > LINSIZ - 1) {
          n = LINSIZ - 1;
     }
     memset(p,' ',n);
     p[n] = '\0';
     return p;
}

CHAR *
recname(                               /* name in the current record         */
YTSES *s)
{
     return lefts(s->rec.plr.name,scint(s->rec.plr.namlen));
}

FLOAT
yt_timer(                              /* seconds since midnight             */
YTSES *s)
{
     (VOID)s;
     return plat_timer();
}

CHAR *
yt_date(                               /* mm-dd-yyyy                         */
YTSES *s)
{
     CHAR *p;

     (VOID)s;
     p = temp();
     plat_date(p);
     return p;
}

CHAR *
yt_time(                               /* hh:mm:ss                           */
YTSES *s)
{
     CHAR *p;

     (VOID)s;
     p = temp();
     plat_time(p);
     return p;
}

FLOAT
rnd(                                   /* next random number                 */
YTSES *s)
{
     return ytu_rnd(&s->seed);
}

VOID
yt_randomize(                          /* new start from the clock           */
YTSES *s)
{
     ytu_randomize(&s->seed,-yt_timer(s));
}

SHORT
ytu_asc(                                /* code of the first character        */
const CHAR *text)
{
     if (*text == '\0') {
          ytu_error(YTE_ILLEGAL);
     }
     return (SHORT)(UCHAR)*text;
}

FLOAT
spow(                                  /* a to the power b, b whole          */
FLOAT a,
FLOAT b)
{
     return dtos(pow((DOUBLE)a,(DOUBLE)b));
}

FLOAT
sabs(                                  /* without sign                       */
FLOAT f)
{
     return f < 0.0f ? -f : f;
}

SHORT
ssgn(                                  /* -1, 0 or 1                         */
FLOAT f)
{
     return (SHORT)(f > 0.0f ? 1 : f < 0.0f ? -1 : 0);
}

DOUBLE
dintq(                                 /* INT(d * c), c the constant 1/n     */
DOUBLE d,
LONG n)
{
     YTDBL a,b,c,r;

     if (d == 0.0) {
          return 0.0;
     }
     qd_from(&a,1.0);
     qd_from(&b,(DOUBLE)n);
     qd_div(&c,&a,&b);
     qd_from(&a,d);
     qd_mul(&r,&a,&c);
     return floor(qd_to(&r));
}

FLOAT
dlow(                                  /* the low half of a stored double,   */
DOUBLE d)                              /*   read as if it were a single      */
{
     YTDBL q;
     UCHAR b[4];

     qd_from(&q,d);
     b[0] = (UCHAR)(q.m[0] >> 8);
     b[1] = (UCHAR)(q.m[1] & 0xFF);
     b[2] = (UCHAR)(q.m[1] >> 8);
     b[3] = (UCHAR)(q.m[2] & 0xFF);
     return mbf2s(b);
}

/* ---- Output routines ---------------------------------------------------- */

/* Each of these builds a text from the message table and hands it to the    */
/* routine of the same name with an s.                                       */

#define BUILD(text,id) { \
     va_list ap; \
     va_start(ap,id); \
     yt_vfmt(text,sizeof(text),yt_msg(s,id),ap); \
     va_end(ap); \
}

static VOID alerts(YTSES *s,const CHAR *text);

VOID
yt_line(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_lines(s,text);
}

VOID
yt_hline(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_hlines(s,text);
}

VOID
yt_put(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_puts(s,text);
}

VOID
yt_puth(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_puths(s,text);
}

VOID
yt_pad(
YTSES *s,
SHORT width,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_pads(s,width,text);
}

VOID
yt_centr(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_centrs(s,text);
}

VOID
yt_alert(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     alerts(s,text);
}

VOID
yt_say(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_says(s,text);
}

VOID
yt_para(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_paras(s,text);
}

VOID
yt_warn(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_warns(s,text);
}

VOID
yt_prompt(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_prompts(s,text);
}

VOID
yt_news(
YTSES *s,
SHORT id,
...)
{
     CHAR text[LINSIZ];

     BUILD(text,id);
     yt_newss(s,text);
}

VOID
yt_blank(                              /* empty line                         */
YTSES *s)
{
     yt_lines(s,"");
}

VOID
yt_lines(                              /* text and new line                  */
YTSES *s,
const CHAR *text)
{
     yt_puts(s,text);
     yt_emit(s,YQ_LINE,0,0.0f,"");
}

VOID
yt_hlines(                             /* the same, bright                   */
YTSES *s,
const CHAR *text)
{
     s->hi = 1;
     yt_lines(s,text);
}

VOID
yt_puts(                               /* text, no new line                  */
YTSES *s,
const CHAR *text)
{
     yt_setcl(s);
     yt_emit(s,YQ_TEXT,0,0.0f,text);
}

VOID
yt_puths(                              /* the same, bright                   */
YTSES *s,
const CHAR *text)
{
     if (s->ansi) {
          s->hi = 1;
     }
     yt_puts(s,text);
}

VOID
yt_pads(                               /* text in a field, left justified    */
YTSES *s,
SHORT width,
const CHAR *text)
{
     yt_puts(s,lefts(yt_join("%s%s",text,spaces(width)),width));
}

VOID
yt_rjust(                              /* text in a field, right justified   */
YTSES *s,
SHORT width,
const CHAR *text)
{
     SHORT n;

     n = ytu_len(text);
     if (n < width) {
          yt_puts(s,yt_join("%s%s",spaces((SHORT)(width - n)),text));
     }
     else {
          yt_puts(s,yt_rights(text,width));
     }
}

VOID
yt_centrs(                             /* text in the middle of the line     */
YTSES *s,
const CHAR *text)
{
     SHORT n;

     n = ytu_len(text);
     if (n == 0 || n > 78) {
          yt_lines(s,text);
          return;
     }
     yt_lines(s,yt_join("%s%s",spaces((SHORT)((79 - n) / 2)),text));
}

static VOID
alerts(                                /* yellow on red, blinking, siren     */
YTSES *s,
const CHAR *text)
{
     s->fg = 3;
     s->bg = 1;
     s->blink = 1;
     yt_puths(s,text);
     s->bg = 0;
     yt_blank(s);
     yt_sound(s,6);
}

VOID
yt_says(                               /* counted line                       */
YTSES *s,
const CHAR *text)
{
     s->noeol = FALSE;
     yt_emits(s,text);
}

VOID
yt_paras(                              /* counted line after an empty one    */
YTSES *s,
const CHAR *text)
{
     yt_blank(s);
     yt_says(s,text);
}

VOID
yt_warns(                              /* bright, blinking, drops typeahead  */
YTSES *s,
const CHAR *text)
{
     yt_blank(s);
     s->hi = 1;
     s->blink = 1;
     s->kbuff[0] = '\0';
     yt_says(s,text);
}

VOID
yt_prompts(                            /* prompt, no new line                */
YTSES *s,
const CHAR *text)
{
     DOUBLE left;

     left = ytu_val(s->tleft);
     if (s->warned != left) {          /* another minute gone                */
          s->warned = left;
          if (left < 6.0) {
               yt_blank(s);
               s->fg = 5;
               s->blink = 1;
               yt_bell(s);
               yt_hline(s,Y0012,s->tleft);
               yt_blank(s);
          }
     }
     s->noeol = TRUE;
     yt_emits(s,text);
}

VOID
yt_newss(                              /* line for the news file             */
YTSES *s,
const CHAR *text)
{
     news_add(s,text);
}

VOID
yt_setcl(                              /* set the colours for the next text  */
YTSES *s)
{
     static const CHAR map[8] = {0,4,2,6,1,5,3,7};
     CHAR seq[24];
     SHORT attr;

     if (!s->ansi) {
          return;
     }
     if (s->fg == s->bg) {
          s->fg = 3;
          s->bg = 0;
     }
     attr = (SHORT)((s->hi == 1 ? 8 : 0) + (s->blink == 1 ? 16 : 0));
     attr = (SHORT)(attr + map[IDX(s->fg & 7)] + map[IDX(s->bg & 7)] * 256);
     yt_emit(s,YQ_COLOR,attr,0.0f,"");
     ytu_copy(seq,sizeof(seq),"\033[0;30;40");
     seq[5] = (CHAR)('0' + (s->fg & 7));
     seq[8] = (CHAR)('0' + (s->bg & 7));
     if (s->blink == 1) {
          ytu_cat(seq,sizeof(seq),";5");
     }
     if (s->hi == 1) {
          ytu_cat(seq,sizeof(seq),";1");
     }
     ytu_cat(seq,sizeof(seq),"m");
     if (s->hi != 0 || s->blink != 0) {
          yt_emit(s,YQ_REMOTE,0,0.0f,seq);
          s->lastfg = 0;
          s->lastbg = 0;
     }
     else {
          if (s->lastfg != s->fg || s->lastbg != s->bg) {
               yt_emit(s,YQ_REMOTE,0,0.0f,seq);
          }
          s->lastbg = s->bg;
          s->lastfg = s->fg;
     }
     s->hi = 0;
     s->blink = 0;
}

VOID
yt_pause(                              /* wait, a key ends it                */
YTSES *s,
FLOAT secs)
{
     yt_emit(s,YQ_PAUSE,0,secs,"");
}

VOID
yt_sound(                              /* one of the game's nine tunes       */
YTSES *s,
SHORT n)
{
     static const CHAR *tune[9] = {
          "MBO4L32P32CP64CP64CP64L16EP64L32CP64L12E",
          "MBO1L64P32CEDFEGFAGBAO5BAGFEDC",
          "MBO2L2P32CL3CL8CP32L3CP6E-L8DL3DL8CL3CO1L8BO2L1C",
          "MBT128O5L48P64CP64C",
          "MBO1L64P8CdGCdGCdGCDGCGD",
          "MBO2T200L64FBEAP8FBEAP8FBEAP4FBEAP8FBEAP8FBEAP4T128",
          "MBO6L64T128GADO3BAGFEDCO2BAGFEDCO1BAGFEDCP16",
          "MBO4T128L64CGCGCGP16CGCGCGP16CGCGCGP16",
          "MBT64L64O3CEFADFGL16B"
     };

     if (n < 1 || n > 9) {
          return;
     }
     if (!s->ansi) {
          if (n == 2 || n == 4) {
               return;
          }
          if (s->sndrem) {
               yt_emit(s,YQ_REMOTE,0,0.0f,"\007");
          }
          if (s->ldisp && s->sndloc) {
               yt_emit(s,YQ_PLAY,0,0.0f,"T255L63o4be");
          }
          return;
     }
     if (s->sndrem) {
          yt_emit(s,YQ_REMOTE,0,0.0f,yt_join("\033[%s\016",tune[n - 1]));
     }
     if (s->ldisp && s->sndloc) {
          yt_emit(s,YQ_PLAY,0,0.0f,tune[n - 1]);
     }
}

VOID
yt_bell(                               /* bell at the caller, or here        */
YTSES *s)
{
     yt_emit(s,YQ_BELL,0,0.0f,"");
}

VOID
yt_back1(                              /* write over the last character      */
YTSES *s)
{
     yt_emit(s,YQ_REMOTE,0,0.0f,"\b");
     yt_emit(s,YQ_BACK,0,0.0f,"");
}

VOID
yt_flush(                              /* drop typed-ahead keys              */
YTSES *s)
{
     yt_emit(s,YQ_FLUSH,0,0.0f,"");
}

VOID
yt_anyky(                              /* pause with a prompt                */
YTSES *s)
{
     LONG fg;

     fg = s->fg;
     s->fg = 3;
     yt_puth(s,Y0013);
     yt_pause(s,33.0f);
     yt_emit(s,YQ_COLUMN,1,0.0f,"");
     yt_emit(s,YQ_REMOTE,0,0.0f,"\r");
     yt_puts(s,spaces(19));
     yt_emit(s,YQ_REMOTE,0,0.0f,"\r");
     yt_emit(s,YQ_COLUMN,1,0.0f,"");
     s->fg = fg;
}

VOID
yt_status(                             /* local status line                  */
YTSES *s)
{
     yt_emit(s,YQ_STATUS,0,0.0f,"");
}

VOID
yt_clock(                              /* bring the time left up to date     */
YTSES *s)
{
     FLOAT now,left;
     CHAR *sec;
     SHORT low;

     now = yt_timer(s);
     if (ssub(s->tmend,now) > 70000.0f) {
          s->tmend = ssub(s->tmend,86400.0f);
          s->clktim = sadd(now,1.0f);
     }
     if (now < s->clktim) {
          return;
     }
     s->clktim = sadd(now,1.0f);
     low = (SHORT)(ytu_val(s->tleft) < 5.0);
     left = ssub(sdiv(s->tmend,60.0f),sdiv(now,60.0f));
     sec = strs(sint(smul(ssub(left,sint(left)),60.0f))) + 1;
     ytu_copy(s->tleft,sizeof(s->tleft),yt_join("%s:%s%s  ",strs(sint(left)),
          strlen(sec) == 1 ? "0" : "",sec));
     yt_emit(s,YQ_CLOCK,low,0.0f,s->tleft);
}

VOID
yt_edback(                             /* message editor: rub out one        */
YTSES *s,
SHORT line)
{
     SHORT col;

     col = (SHORT)(ytu_len(strs((FLOAT)line)) + ytu_len(s->msgln[line]) + 2);
     yt_emit(s,YQ_REMOTE,0,0.0f,"\b \b");
     yt_emit(s,YQ_COLUMN,col,0.0f,"");
     yt_emit(s,YQ_LOCAL,0,0.0f," ");
     yt_emit(s,YQ_COLUMN,col,0.0f,"");
}

VOID
yt_edwrap(                             /* message editor: rub out a word     */
YTSES *s,
SHORT line,
SHORT col)
{
     SHORT i,n;

     n = (SHORT)(75 - col);
     yt_emit(s,YQ_COLUMN,(SHORT)(ytu_len(strs((FLOAT)line)) + col + 1),0.0f,"");
     yt_emit(s,YQ_LOCAL,0,0.0f,spaces(n));
     for (i = 0 ; i < n ; i++) {
          yt_emit(s,YQ_REMOTE,0,0.0f,"\b");
     }
     yt_emit(s,YQ_REMOTE,0,0.0f,yt_join("%s\r",spaces(n)));
}

SHORT
yt_col(                                /* local cursor column                */
YTSES *s)
{
     return s->col;
}

VOID
yt_title(                              /* title/credits screen               */
YTSES *s,
const CHAR *line)
{
     yt_blank(s);
     yt_blank(s);
     yt_blank(s);
     yt_centr(s,Y0014);
     yt_centr(s,Y0015);
     yt_centr(s,Y0016);
     yt_blank(s);
     yt_centrs(s,line);
     yt_blank(s);
     yt_pause(s,2.0f);
}

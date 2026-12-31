/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTDATA.C - Stored records, messages and text files.                    *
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

#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "YTDATA.H"
#include "YTENG.H"
#include "YTGAME.H"
#include "YTPLAT.H"

/* ---- Records of the game's data files, stored form to C ----------------- */

YT_ASSERT(cfg,sizeof(YTCFG) == sizeof(YTPLR));
YT_ASSERT(sec,sizeof(YTSEC) == sizeof(YTPLR));
YT_ASSERT(prt,sizeof(YTPRT) == sizeof(YTPLR));
YT_ASSERT(pln,sizeof(YTPLN) == sizeof(YTPLR));
YT_ASSERT(fields,sizeof(YTPLR) == offsetof(YTPLR,lastday)
     + YTFIELDS * sizeof(FLOAT));

FLOAT *
rec_field(                             /* the numbers of a record            */
YTREC *r)
{
     return &r->plr.lastday;
}

static VOID
loadtext(                              /* fixed text to a C string           */
CHAR *dst,
const UCHAR *src,
SHORT n)
{
     memcpy(dst,src,n);
     dst[n] = '\0';
}

static VOID
storetext(                             /* C string to blank-padded text      */
UCHAR *dst,
const CHAR *src,
SHORT n)
{
     SHORT i;
     CHAR old[YTMSGTXT + 1];

     loadtext(old,dst,n);
     if (strcmp(old,src) == 0) {
          return;
     }
     for (i = 0 ; i < n && src[i] != '\0' ; i++) {
          dst[i] = (UCHAR)src[i];
     }
     for ( ; i < n ; i++) {
          dst[i] = ' ';
     }
}

VOID
rec_load(                              /* stored form to fields              */
YTREC *r,
const UCHAR *held)
{
     SHORT i;
     FLOAT *f;

     loadtext(r->plr.name,held,YTNAMLEN);
     f = rec_field(r);
     for (i = 0 ; i < YTFIELDS ; i++) {
          f[i] = mbf2s(held + YTNAMLEN + i * 4);
     }
}

VOID
rec_store(                             /* fields to stored form              */
const YTREC *r,
UCHAR *held)
{
     SHORT i;
     const FLOAT *f;
     UCHAR *p;

     storetext(held,r->plr.name,YTNAMLEN);
     f = &r->plr.lastday;
     for (i = 0 ; i < YTFIELDS ; i++) {
          p = held + YTNAMLEN + i * 4;
          if (mbf2s(p) != f[i]) {
               s2mbf(p,f[i]);
          }
     }
}

VOID
msg_load(                              /* radio message from its record      */
YTMSG *m,
const UCHAR *raw)
{
     m->life = mbf2s(raw);
     m->to = mbf2s(raw + 4);
     m->from = mbf2s(raw + 8);
     loadtext(m->text,raw + 12,YTMSGTXT);
}

VOID
msg_store(                             /* radio message to its record        */
const YTMSG *m,
UCHAR *raw)
{
     s2mbf(raw,m->life);
     s2mbf(raw + 4,m->to);
     s2mbf(raw + 8,m->from);
     storetext(raw + 12,m->text,YTMSGTXT);
}

/* ---- Start of a session and everything that shows or writes ------------- */

static VOID
giveup(                                /* a needed file is missing           */
YTSES *s,
const CHAR *text)
{
     yt_emit(s,YQ_LOCAL,0,0.0f,text);
     yt_emit(s,YQ_LOCAL,0,0.0f,"\r\n");
     s->exiting = TRUE;
}

/*--- start of a session ----------------------------------------------------*/

VOID
yt_opndb(                              /* open the data, read the settings   */
YTSES *s)
{
     YTCFG *c;
     SHORT i;

     if (!db_open()) {
          giveup(s,"Error opening YTDATA.DAT");
          return;
     }
     c = &s->rec.cfg;
     get_config(s);
     ytu_left(s->scrfil,sizeof(s->scrfil),c->name,scint(c->scrlen));
     s->year = (LONG)c->year;
     s->turnday = (LONG)c->turnday;
     s->plrend = (LONG)c->plrend;
     s->secend = (LONG)c->secend;
     s->prtend = (LONG)c->prtend;
     s->plnend = (LONG)c->plnend;
     s->plays = (LONG)c->plays;
     s->genprt = (LONG)c->genprt;
     s->xansec = (LONG)c->xansec;
     s->maxhld = (LONG)c->maxhld;
     ytu_upper(s->scrfil);
     if (c->xansec == 0.0f) {
          c->xansec = 85.0f;
          put_config(s);
          s->xansec = 85;
     }
     if (s->plrend < 2 || s->plrend > YTMAXPLR || s->secend <= s->plrend
       || s->secend - s->plrend > YTMAXSEC || s->prtend < s->secend) {
          giveup(s,"YTDATA.DAT is not set up, run YT-INIT first.");
          return;
     }
     if (s->genprt < 20) {
          s->genprt = 200;
     }
     if (s->scrfil[0] == '\0') {
          ytu_copy(s->scrfil,sizeof(s->scrfil),"ytscore.asc");
     }
     s->ldisp = c->ldisp != 0.0f || s->local;
     if (s->plays < 0 || s->plays > 9) {
          s->plays = 3;
     }
     if (s->maxhld < 5 || s->maxhld > 1000) {
          s->maxhld = 1000;
     }
     if (s->turnday < 100 || s->turnday > 2500) {
          s->turnday = 500;
     }
     if (s->shpsec[1] == 0) {          /* where the ships are                */
          for (i = 2 ; i <= s->plrend ; i++) {
               get_player(s,i);
               s->shpsec[i] = (LONG)s->rec.plr.sector;
               s->shpclk[i] = s->rec.plr.cloak;
               if (s->shpclk[i] < 0.0f || s->shpclk[i] > 1.0f) {
                    s->shpclk[i] = 1.0f;
                    s->rec.plr.cloak = 1.0f;
                    put_player(s,i);
               }
          }
          s->shpsec[1] = 1;
     }
     i = (SHORT)(s->secend - s->plrend - 2);
     s->hole1 = (LONG)sint(smul(rnd(s),(FLOAT)i)) + 2;
     s->hole2 = (LONG)sint(smul(rnd(s),(FLOAT)i)) + 2;
}

VOID
yt_lckot(                              /* callers the sysop has locked out   */
YTSES *s)
{
     FILE *fp;
     CHAR name[LINSIZ];

     fp = plat_open("LOCKOUT.DAT",PLAT_RDWR);
     if (fp == NULL) {
          return;
     }
     fclose(fp);
     fp = plat_open("LOCKOUT.DAT",PLAT_READ);
     while (fp != NULL && txt_line(fp,name,sizeof(name))) {
          ytu_trims(name);
          if (strcmp(yt_join("%s %s",s->first,s->last),name) == 0) {
               yt_blank(s);
               yt_hline(s,Y0006);
               yt_hline(s,Y0007,s->sysfst,
                    s->syslst);
               yt_pause(s,10.0f);
               s->exiting = TRUE;
               break;
          }
     }
     if (fp != NULL) {
          fclose(fp);
     }
}

VOID
yt_ansopen(                            /* opening screen for ANSI callers    */
YTSES *s)
{
     YTFILE *fp;
     CHAR line[1024];

     fp = txt_open("YTOPEN.ANS");
     if (fp == NULL) {
          giveup(s,"Please Create YTOPEN.ANS for ANSI graphics users!");
          return;
     }
     while (txt_line(fp,line,sizeof(line))) {
          yt_emit(s,YQ_ANSI,0,0.0f,line);
     }
     yt_emit(s,YQ_ANSEND,0,3.0f,"");
     txt_close(fp);
}

VOID
yt_hqtext(                             /* text for beating the Xannor base   */
YTSES *s)
{
     YTFILE *fp;
     CHAR line[LINSIZ];

     fp = txt_open("XANNORHQ.TXT");
     if (fp == NULL) {
          yt_fatal(s,53);
          return;
     }
     while (txt_line(fp,line,sizeof(line))) {
          yt_lines(s,line);
     }
     txt_close(fp);
}

/*--- text file on the caller's screen --------------------------------------*/

VOID
fil_open(
YTSES *s,
const CHAR *name)
{
     s->showfp = txt_open(name);
     s->filok = s->showfp != NULL;
}

GBOOL
fil_eof(
YTSES *s)
{
     return txt_eof(s->showfp);
}

VOID
fil_line(
YTSES *s,
CHAR *dst)
{
     txt_line(s->showfp,dst,INBSIZ);
}

VOID
fil_close(
YTSES *s)
{
     txt_close(s->showfp);
     s->showfp = NULL;
}

/*--- score list ------------------------------------------------------------*/

VOID
sc_open(
YTSES *s,
const CHAR *name)
{
     s->scorfp = txt_create(name);
     if (s->scorfp == NULL) {
          giveup(s,"Error with Player Rankings filespec");
     }
}

VOID
sc_lines(
YTSES *s,
const CHAR *text)
{
     if (s->scorfp != NULL) {
          txt_write(s->scorfp,text);
     }
}

VOID
sc_line(
YTSES *s,
SHORT id,
...)
{
     va_list ap;
     CHAR text[LINSIZ];

     va_start(ap,id);
     yt_vfmt(text,sizeof(text),yt_msg(s,id),ap);
     va_end(ap);
     sc_lines(s,text);
}

VOID
sc_using(                              /* a line of columns                  */
YTSES *s,
const CHAR *fmt,
const CHAR *types,
...)
{
     va_list ap;
     CHAR text[LINSIZ];

     va_start(ap,types);
     ytu_vusing(text,sizeof(text),fmt,types,ap);
     va_end(ap);
     sc_lines(s,text);
}

VOID
sc_close(
YTSES *s)
{
     if (s->scorfp != NULL) {
          txt_finish(s->scorfp);
          s->scorfp = NULL;
     }
}

/* ---- Text files, news and error log ------------------------------------- */

#define ENDMARK 26                     /* last byte of a text file           */

/*--- text files ------------------------------------------------------------*/

GBOOL
txt_append(                            /* one line at the end of a file      */
const CHAR *name,
const CHAR *text)
{
     FILE *fp;
     long size;

     fp = plat_open(name,PLAT_RDWR);
     if (fp == NULL) {
          return FALSE;
     }
     fseek(fp,0L,SEEK_END);
     size = ftell(fp);
     if (size > 0) {                   /* write over the end mark            */
          fseek(fp,size - 1,SEEK_SET);
          if (fgetc(fp) == ENDMARK) {
               size--;
          }
     }
     fseek(fp,size,SEEK_SET);
     fprintf(fp,"%s\r\n%c",text,ENDMARK);
     fclose(fp);
     return TRUE;
}

YTFILE *
txt_open(                              /* open a text file for reading       */
const CHAR *name)
{
     return plat_open(name,PLAT_READ);
}

GBOOL
txt_eof(                               /* at the end, or the end mark        */
YTFILE *fp)
{
     INT c;

     c = fgetc((FILE *)fp);
     if (c == EOF || c == ENDMARK) {
          return TRUE;
     }
     ungetc(c,(FILE *)fp);
     return FALSE;
}

static VOID
eatlf(                                 /* LF after a CR belongs to it        */
FILE *fp)
{
     INT c;

     c = fgetc(fp);
     if (c != '\n' && c != EOF) {
          ungetc(c,fp);
     }
}

GBOOL
txt_line(                              /* next line, FALSE at the end        */
YTFILE *fp,
CHAR *dst,
USHORT size)
{
     INT c;
     USHORT n;

     dst[0] = '\0';
     if (txt_eof(fp)) {
          return FALSE;
     }
     n = 0;
     while ((c = fgetc((FILE *)fp)) != EOF && c != '\r' && c != '\n'
       && c != ENDMARK) {
          if (n + 1 < size) {
               dst[n++] = (CHAR)c;
          }
     }
     dst[n] = '\0';
     if (c == '\r') {
          eatlf((FILE *)fp);
     }
     return TRUE;
}

GBOOL
txt_field(                             /* next item between commas           */
YTFILE *fp,
CHAR *dst,
USHORT size)
{
     INT c;
     USHORT n;

     dst[0] = '\0';
     do {
          if (txt_eof(fp)) {
               return FALSE;
          }
          c = fgetc((FILE *)fp);
     } while (c == ' ');
     n = 0;
     while (c != EOF && c != ENDMARK && c != ',' && c != '\r' && c != '\n') {
          if (n + 1 < size) {
               dst[n++] = (CHAR)c;
          }
          c = fgetc((FILE *)fp);
     }
     dst[n] = '\0';
     if (c == '\r') {
          eatlf((FILE *)fp);
     }
     return TRUE;
}

YTFILE *
txt_create(                            /* new text file                      */
const CHAR *name)
{
     return plat_open(name,PLAT_WRITE);
}

VOID
txt_write(                             /* one line                           */
YTFILE *fp,
const CHAR *text)
{
     fprintf((FILE *)fp,"%s\r\n",text);
}

VOID
txt_close(
YTFILE *fp)
{
     fclose((FILE *)fp);
}

VOID
txt_finish(                            /* end mark, then close               */
YTFILE *fp)
{
     fputc(ENDMARK,(FILE *)fp);
     fclose((FILE *)fp);
}

/*--- news and errors -------------------------------------------------------*/

#ifndef YT_BBS                         /* a BBS module has its own           */
VOID
news_add(
YTSES *s,
const CHAR *text)
{
     if (!s->exiting) {
          txt_append("YTNEWS.DAT",text);
     }
}

VOID
log_error(
const CHAR *text)
{
     txt_append("ERRORS.DOR",text);
}
#endif

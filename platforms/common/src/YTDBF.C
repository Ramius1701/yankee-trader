/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTDBF.C - The game data in the original files.                         *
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
#include "YTENG.H"
#include "YTDATA.H"
#include "YTPLAT.H"

static FILE *dbfp;                     /* YTDATA.DAT                         */
static FILE *msgfp;                    /* YTRMSG.DAT                         */
static LONG msgnum;                    /* messages in it                     */
static UCHAR msgraw[YTMSGREC];         /* message record as stored           */

/*--- game records ----------------------------------------------------------*/

GBOOL
db_open(VOID)
{
     db_close();
     dbfp = plat_open("YTDATA.DAT",PLAT_RDWR);
     return dbfp != NULL;
}

GBOOL
db_create(VOID)                        /* new and empty                      */
{
     db_close();
     dbfp = plat_open("YTDATA.DAT",PLAT_WRITE);
     return dbfp != NULL;
}

VOID
db_close(VOID)
{
     if (dbfp != NULL) {
          fclose(dbfp);
          dbfp = NULL;
     }
}

LONG
db_count(VOID)
{
     if (dbfp == NULL) {
          return 0;
     }
     fseek(dbfp,0L,SEEK_END);
     return (LONG)(ftell(dbfp) / YTRECLEN);
}

VOID
get_record(                            /* fetch into the current record      */
YTSES *s,
LONG n)
{
     if (n < 1) {
          ytu_error(YTE_BADREC);
          return;
     }
     memset(s->held,0,YTRECLEN);
     if (fseek(dbfp,(n - 1) * (long)YTRECLEN,SEEK_SET) == 0
       && fread(s->held,1,YTRECLEN,dbfp) == 0) {
          memset(s->held,0,YTRECLEN);  /* past the end reads as zeros        */
     }
     rec_load(&s->rec,s->held);
}

VOID
put_record(                            /* write the current record           */
YTSES *s,
LONG n)
{
     if (n < 1) {
          ytu_error(YTE_BADREC);
          return;
     }
     if (s->exiting) {
          return;
     }
     rec_store(&s->rec,s->held);
     fseek(dbfp,(n - 1) * (long)YTRECLEN,SEEK_SET);
     fwrite(s->held,1,YTRECLEN,dbfp);
     fflush(dbfp);
}

VOID
rec_setname(                           /* name of the current record         */
YTSES *s,
const CHAR *name)
{
     USHORT n;

     n = (USHORT)strlen(name);
     if (n > YTNAMLEN) {
          n = YTNAMLEN;
     }
     memset(s->rec.plr.name,' ',YTNAMLEN);
     memcpy(s->rec.plr.name,name,n);
     s->rec.plr.name[YTNAMLEN] = '\0';
}

VOID
rec_noname(                            /* four zero bytes and blanks         */
YTSES *s)
{
     memset(s->held,' ',YTNAMLEN);
     memset(s->held,0,4);
     s->rec.plr.name[0] = '\0';
}

VOID
rec_setpass(                           /* team password in a sector record   */
YTSES *s,
const CHAR *word)
{
     UCHAR *p;
     SHORT i;

     p = s->held + YTNAMLEN + YTPASLOT * 4;
     for (i = 0 ; i < 4 ; i++) {
          p[i] = (UCHAR)(*word != '\0' ? *word++ : ' ');
     }
     rec_field(&s->rec)[YTPASLOT] = mbf2s(p);
}

CHAR *
rec_pass(                              /* the same, as text                  */
YTSES *s)
{
     CHAR word[5];

     memcpy(word,s->held + YTNAMLEN + YTPASLOT * 4,4);
     word[4] = '\0';
     return yt_join("%s",word);
}

/*--- radio messages --------------------------------------------------------*/

VOID
msg_open(
YTSES *s)
{
     msg_close(s);
     msgfp = plat_open("YTRMSG.DAT",PLAT_RDWR);
     msgnum = 0;
     if (msgfp != NULL) {
          fseek(msgfp,0L,SEEK_END);
          msgnum = (LONG)(ftell(msgfp) / YTMSGREC);
     }
}

VOID
msg_close(
YTSES *s)
{
     (VOID)s;
     if (msgfp != NULL) {
          fclose(msgfp);
          msgfp = NULL;
     }
}

LONG
msg_count(
YTSES *s)
{
     (VOID)s;
     return msgnum;
}

VOID
msg_get(                               /* fetch message n into s->msg        */
YTSES *s,
LONG n)
{
     memset(msgraw,0,sizeof(msgraw));
     if (msgfp != NULL) {
          fseek(msgfp,(n - 1) * (long)YTMSGREC,SEEK_SET);
          if (fread(msgraw,1,YTMSGREC,msgfp) == 0) {
               memset(msgraw,0,sizeof(msgraw));
          }
     }
     msg_load(&s->msg,msgraw);
}

VOID
msg_put(                               /* write s->msg as message n          */
YTSES *s,
LONG n)
{
     if (msgfp == NULL || s->exiting) {
          return;
     }
     msg_store(&s->msg,msgraw);
     fseek(msgfp,(n - 1) * (long)YTMSGREC,SEEK_SET);
     fwrite(msgraw,1,YTMSGREC,msgfp);
}

VOID
msg_add(                               /* new message                        */
YTSES *s,
LONG to,
LONG from,
const CHAR *text)
{
     if (s->exiting) {
          return;
     }
     msg_open(s);
     msg_get(s,msgnum + 1);
     s->msg.life = to == -2 ? 30.0f : 1.0f;
     s->msg.to = (FLOAT)to;
     s->msg.from = (FLOAT)from;
     ytu_copy(s->msg.text,sizeof(s->msg.text),text);
     msg_put(s,msgnum + 1);
     msg_close(s);
}

VOID
msg_kill(                              /* no messages                        */
YTSES *s)
{
     msg_close(s);
     plat_kill("YTRMSG.DAT");
}

static VOID
packmsg(                               /* utilities use only 72 characters   */
const YTMSG *m)
{
     msg_store(m,msgraw);
     memset(msgraw + YTMSGREC - 2,0,2);
}

VOID
msg_short(                             /* new message, from a utility        */
YTSES *s,
LONG life,
LONG to,
LONG from,
const CHAR *text)
{
     YTMSG m;

     m.life = (FLOAT)life;
     m.to = (FLOAT)to;
     m.from = (FLOAT)from;
     ytu_copy(m.text,sizeof(m.text),text);
     msg_open(s);
     if (msgfp != NULL) {
          memset(msgraw,0,sizeof(msgraw));
          packmsg(&m);
          fseek(msgfp,msgnum * (long)YTMSGREC,SEEK_SET);
          fwrite(msgraw,1,YTMSGREC,msgfp);
     }
     msg_close(s);
}

VOID
msg_pack(                              /* drop the messages that were read   */
YTSES *s)
{
     FILE *fp;
     LONG i;

     fp = plat_open("TEMP",PLAT_WRITE);
     if (fp == NULL) {
          return;
     }
     msg_open(s);
     for (i = 1 ; i <= msgnum ; i++) {
          msg_get(s,i);
          if (s->msg.life != 0.0f) {
               packmsg(&s->msg);
               fwrite(msgraw,1,YTMSGREC,fp);
          }
     }
     fclose(fp);
     msg_kill(s);
     plat_rename("TEMP","YTRMSG.DAT");
}

/*--- aliases ---------------------------------------------------------------*/

static SHORT
nextname(                              /* next line of the alias file        */
YTFILE *fp,
CHAR part[4][LINSIZ])
{
     SHORT i;

     if (txt_eof(fp)) {
          return FALSE;
     }
     for (i = 0 ; i < 4 ; i++) {
          txt_field(fp,part[i],LINSIZ);
     }
     return TRUE;
}

static YTFILE *
openname(                              /* open the alias file                */
YTSES *s)
{
     YTFILE *fp;

     fp = txt_open("YTNAME.DAT");
     if (fp == NULL) {
          yt_emit(s,YQ_LOCAL,0,0.0f,"Error with YTNAME.DAT file!\r\n");
          s->exiting = TRUE;
     }
     return fp;
}

VOID
name_find(                             /* real name to alias, 1 if known     */
YTSES *s,
CHAR *first,
CHAR *last,
LONG *found)
{
     YTFILE *fp;
     CHAR key[2 * LINSIZ];
     CHAR part[4][LINSIZ];

     *found = 0;
     ytu_copy(key,sizeof(key),yt_join("%s %s",first,last));
     fp = openname(s);
     if (fp == NULL) {
          return;
     }
     while (nextname(fp,part)) {
          if (strcmp(yt_join("%s %s",part[0],part[1]),key) == 0) {
               ytu_copy(first,NAMSIZ,part[2]);
               ytu_copy(last,NAMSIZ,part[3]);
               *found = 1;
          }
     }
     txt_close(fp);
}

VOID
name_used(                             /* 1 if the alias is taken            */
YTSES *s,
const CHAR *full,
LONG *used)
{
     YTFILE *fp;
     CHAR part[4][LINSIZ];

     *used = 0;
     fp = openname(s);
     if (fp == NULL) {
          return;
     }
     while (nextname(fp,part)) {
          if (strcmp(yt_join("%s %s",part[2],part[3]),full) == 0) {
               *used = 1;
          }
     }
     txt_close(fp);
}

VOID
name_add(
YTSES *s,
const CHAR *first,
const CHAR *last,
const CHAR *afirst,
const CHAR *alast)
{
     if (!s->exiting) {
          txt_append("YTNAME.DAT",
               yt_join("%s,%s,%s,%s",first,last,afirst,alast));
     }
}

VOID
name_drop(                             /* forget an alias                    */
YTSES *s,
const CHAR *full)
{
     YTFILE *in,*out;
     CHAR part[4][LINSIZ];

     (VOID)s;
     in = txt_open("YTNAME.DAT");
     if (in == NULL) {
          return;
     }
     out = txt_create("TEMPWORK");
     if (out == NULL) {
          txt_close(in);
          return;
     }
     while (nextname(in,part)) {
          if (strcmp(yt_join("%s %s",part[2],part[3]),full) != 0) {
               txt_write(out,yt_join("%s,%s,%s,%s",part[0],part[1],part[2],
                    part[3]));
          }
     }
     txt_close(in);
     txt_finish(out);
     plat_kill("YTNAME.DAT");
     plat_rename("TEMPWORK","YTNAME.DAT");
}

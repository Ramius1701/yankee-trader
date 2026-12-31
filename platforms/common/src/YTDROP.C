/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTDROP.C - Read DORINFO.DEF, DOOR.SYS and DOOR32.SYS.                  *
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
#include "YTUTIL.H"
#include "YTDROP.H"

static GBOOL
line(                                  /* next line without its end          */
FILE *fp,
CHAR *dst)
{
     INT ch;
     USHORT n;

     n = 0;
     while ((ch = getc(fp)) != EOF && ch != '\n' && ch != 26) {
          if (ch != '\r' && n < DROPLEN - 1) {
               dst[n++] = (CHAR)ch;
          }
     }
     dst[n] = '\0';
     return ch == '\n' || n > 0;
}

static GBOOL
skip(                                  /* lines that are not used            */
FILE *fp,
SHORT n)
{
     CHAR work[DROPLEN];

     while (n > 0 && line(fp,work)) {
          n--;
     }
     return n == 0;
}

static VOID
names(                                 /* "first last" to two names          */
CHAR *full,
CHAR *first,
CHAR *last)
{
     CHAR *p;

     ytu_trims(full);
     p = strchr(full,' ');
     if (p != NULL) {
          *p++ = '\0';
          ytu_copy(last,DROPLEN,p);
     }
     ytu_copy(first,DROPLEN,full);
}

static SHORT
portno(                                /* number at the end of COM1 or COM1: */
CHAR *text)
{
     USHORT n;

     ytu_trims(text);
     n = (USHORT)strlen(text);
     if (n > 0 && text[n - 1] == ':') {
          n--;
     }
     if (n == 0 || text[n - 1] < '0' || text[n - 1] > '9') {
          return 0;
     }
     return (SHORT)(text[n - 1] - '0');
}

static GBOOL
dorinfo(
FILE *fp,
YTDROP *d)
{
     CHAR work[DROPLEN];
     CHAR port[DROPLEN];
     const CHAR *p;

     if (!line(fp,d->bbs) || !line(fp,d->sysfst) || !line(fp,d->syslst)
       || !line(fp,port) || !line(fp,d->parity) || !skip(fp,1)
       || !line(fp,d->first) || !line(fp,d->last) || !skip(fp,1)
       || !line(fp,work) || !skip(fp,1) || !line(fp,d->tleft)) {
          return FALSE;
     }
     d->port = portno(port);
     d->ansi = (SHORT)(ytu_val(work) != 0.0);
     for (p = d->parity ; *p != '\0' && (*p < '0' || *p > '9') ; p++) {
     }
     d->baud = (LONG)atol(p);
     return TRUE;
}

static GBOOL
door32(
FILE *fp,
YTDROP *d)
{
     CHAR work[DROPLEN];
     SHORT type;

     if (!line(fp,work)) {
          return FALSE;
     }
     type = (SHORT)atoi(work);
     if (!line(fp,work)) {
          return FALSE;
     }
     d->handle = (LONG)atol(work);
     d->sock = type == 2;
     if (!line(fp,work)) {
          return FALSE;
     }
     d->baud = (LONG)atol(work);
     if (!skip(fp,2) || !line(fp,work)) {
          return FALSE;
     }
     names(work,d->first,d->last);
     if (!skip(fp,2) || !line(fp,d->tleft) || !line(fp,work)) {
          return FALSE;
     }
     d->ansi = (SHORT)(atoi(work) > 0);
     d->port = (SHORT)(type == 1 ? 1 : 0);
     return TRUE;
}

static GBOOL
doorsys(
FILE *fp,
YTDROP *d)
{
     CHAR work[DROPLEN];

     if (!line(fp,work)) {
          return FALSE;
     }
     d->port = portno(work);
     if (!line(fp,work)) {
          return FALSE;
     }
     d->baud = (LONG)atol(work);
     if (!skip(fp,7) || !line(fp,work)) {
          return FALSE;
     }
     names(work,d->first,d->last);
     if (!skip(fp,8) || !line(fp,d->tleft) || !line(fp,work)) {
          return FALSE;
     }
     d->ansi = (SHORT)(work[0] == 'G' || work[0] == 'g');
     if (skip(fp,14) && line(fp,work)) {
          names(work,d->sysfst,d->syslst);
     }
     return TRUE;
}

GBOOL
drop_read(                             /* read a drop file                   */
const CHAR *path,
YTDROP *d)
{
     FILE *fp;
     CHAR name[16];
     const CHAR *p,*q;
     GBOOL ok;

     memset(d,0,sizeof(*d));
     fp = fopen(path,"rb");
     if (fp == NULL) {
          return FALSE;
     }
     for (p = q = path ; *q != '\0' ; q++) {
          if (*q == '/' || *q == '\\' || *q == ':') {
               p = q + 1;
          }
     }
     ytu_copy(name,sizeof(name),p);
     ytu_upper(name);
     if (strcmp(name,"DOOR32.SYS") == 0) {
          ok = door32(fp,d);
     }
     else if (strcmp(name,"DOOR.SYS") == 0) {
          ok = doorsys(fp,d);
     }
     else {
          ok = dorinfo(fp,d);
     }
     fclose(fp);
     if (d->bbs[0] == '\0') {
          ytu_copy(d->bbs,sizeof(d->bbs),"the BBS");
     }
     if (d->sysfst[0] == '\0') {
          ytu_copy(d->sysfst,sizeof(d->sysfst),"Sysop");
     }
     return ok;
}

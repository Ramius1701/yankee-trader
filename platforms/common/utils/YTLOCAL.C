/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTLOCAL.C - LOCAL: play from this machine's keyboard.                  *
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
#include "YTCON.H"

#define NAMES    500                   /* names that can be listed           */
#define NAMLEN   82

static YTSES ses;
static CHAR *names[NAMES];             /* real names, 0 is a dummy           */
static SHORT nnames;

static VOID
getnames(VOID)
{
     YTFILE *fp;
     CHAR part[4][LINSIZ];
     SHORT i;

     fp = txt_open("YTNAME.DAT");
     if (fp == NULL) {
          return;
     }
     while (!txt_eof(fp) && nnames < NAMES) {
          for (i = 0 ; i < 4 ; i++) {
               txt_field(fp,part[i],LINSIZ);
          }
          names[nnames] = (CHAR *)malloc(NAMLEN);
          if (names[nnames] == NULL) {
               break;
          }
          ytu_copy(names[nnames++],NAMLEN,yt_join("%s %s",part[0],part[1]));
     }
     txt_close(fp);
}

static VOID
list(VOID)
{
     SHORT i;

     for (i = 1 ; i < nnames ; i++) {
          con_put(yt_join("%s]",strs((FLOAT)i)));
          con_col(15);
          con_line(names[i]);
          if (i % 15 == 0) {
               con_put("[Pause]");
               con_key();
               con_cls();
               con_line("");
          }
     }
     con_line("");
}

static VOID
askname(                               /* who is playing                     */
CHAR *arg,                             /* from the command line              */
CHAR *dst)
{
     CHAR ans[LINSIZ];
     FLOAT num;

     num = 0.0f;
     do {
          con_line("");
          if (arg[0] == '\0') {
               list();
               con_put("Enter ");
               if (nnames > 1) {
                    con_put("user number, LIST, or ");
               }
               con_text("Your REAL name. -=> ",ans,sizeof(ans));
               if (ans[0] == '\0') {
                    con_line("");
                    con_line("Aborted!");
                    con_stop(0);
               }
          }
          else {
               ytu_copy(ans,sizeof(ans),arg);
               arg[0] = '\0';
          }
          num = dtos(ytu_val(ans));
          if (num == 0.0f && strcmp(ans,"list") != 0
            && strcmp(ans,"LIST") != 0) {
               ytu_copy(dst,LINSIZ,ans);
          }
          else if (num > 0.0f && num < (FLOAT)nnames) {
               ytu_copy(dst,LINSIZ,names[sidx(num)]);
          }
     } while (dst[0] == '\0');
}

static VOID
dropfile(                              /* as a BBS would write it            */
const CHAR *name)
{
     static const CHAR * const head[] = {
          "Yankee Trader Local Logon Program","Alan","Davenport","COM0",
          "0 BAUD,N,8,1"," 0 "
     };
     YTFILE *fp;
     SHORT i,gap;

     fp = txt_create("DORINFO1.DEF");
     if (fp == NULL) {
          con_line("DORINFO1.DEF cannot be written!");
          con_stop(1);
     }
     for (i = 0 ; i < (SHORT)(sizeof(head) / sizeof(head[0])) ; i++) {
          txt_write(fp,head[i]);
     }
     gap = ytu_instr(1,name," ");
     txt_write(fp,gap == 0 ? name : lefts(name,(SHORT)(gap - 1)));
     txt_write(fp,gap == 0 ? "" : name + gap);
     txt_write(fp,"Anytown, USA");
     txt_write(fp," 1 ");
     txt_write(fp," 100 ");
     txt_write(fp," 180 ");
     txt_write(fp," 0 ");
     txt_finish(fp);
}

INT
main(
INT argc,
CHAR *argv[])
{
     CHAR arg[LINSIZ];
     CHAR name[LINSIZ];
     CHAR *p;
     INT i;

     con_start(&ses,14);
     con_cls();
     arg[0] = '\0';
     for (i = 1 ; i < argc ; i++) {
          ytu_cat(arg,sizeof(arg),i == 1 ? "" : " ");
          ytu_cat(arg,sizeof(arg),argv[i]);
     }
     con_line("");
     con_line("Yankee Trader Local Logon Program v2.1");
     con_line("Copyright (c) 1990,1991 by Alan Davenport");
     getnames();
     name[0] = '\0';
     askname(arg,name);
     while (name[0] == ' ') {
          memmove(name,name + 1,strlen(name));
     }
     while (name[0] != '\0' && name[strlen(name) - 1] == ' ') {
          name[strlen(name) - 1] = '\0';
     }
     while ((p = strstr(name,"  ")) != NULL) {
          memmove(p,p + 1,strlen(p));
     }
     ytu_upper(name);
     con_line("");
     con_line("Loading...");
     dropfile(name);
     plat_concol(-1);
     fflush(stdout);
     con_stop((SHORT)(plat_rundoor("DORINFO1.DEF") ? 0 : 1));
     return 0;
}

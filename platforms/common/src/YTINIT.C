/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTINIT.C - A new game: with YT-INIT, or when the prophesy is           *
 *               fulfilled.                                                  *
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
#include "YTENG.H"
#include "YTDATA.H"
#include "YTGAME.H"
#include "YTGAME.H"

#define PRTCNT  1000                   /* a new game's ports,                */
#define PLNCNT  100                    /*     planets                        */
#define PLRCNT  50                     /*     and players                    */
#define NEWREP  5                      /* times the news is repeated         */

typedef struct {                       /* the universe while it is made      */
     LONG nsec;                        /* sectors                            */
     LONG nprt;                        /* ports                              */
     SHORT (*warp)[6];                 /* where each sector leads            */
     SHORT *from;                      /* path search: reached from          */
     SHORT *todo;                      /* path search: sectors to look at    */
     CHAR *seen;                       /* some search has reached it         */
     LONG tail;
     SHORT wide;                       /* long warps on the current line     */
} UNIV;

/*--- report ----------------------------------------------------------------*/

VOID
yt_utput(
YTSES *s,
const CHAR *text)
{
     yt_emit(s,YQ_TEXT,0,0.0f,text);
     s->exiting = FALSE;               /* finish even if the caller left     */
}

VOID
yt_utline(
YTSES *s,
const CHAR *text)
{
     if (*text != '\0') {
          yt_utput(s,text);
     }
     yt_emit(s,YQ_EMIT,0,0.0f,"");
     s->exiting = FALSE;
}

VOID
yt_utseed(
YTSES *s)
{
     s->seed = YTRND_START;
     yt_randomize(s);
}

/*--- sectors ---------------------------------------------------------------*/

static LONG
pick(                                  /* 1 to n                             */
YTSES *s,
LONG n)
{
     return (LONG)sint(smul(rnd(s),(FLOAT)n)) + 1;
}

static GBOOL
getroom(                               /* tables for n sectors               */
UNIV *u,
LONG n)
{
     memset(u,0,sizeof(UNIV));
     u->nsec = n;
     u->warp = (SHORT (*)[6])yt_alloc(((size_t)n + 1)
          * sizeof(u->warp[0]));
     u->from = (SHORT *)yt_alloc(((size_t)n + 2) * sizeof(SHORT));
     u->todo = (SHORT *)yt_alloc(((size_t)n + 2) * sizeof(SHORT));
     u->seen = (CHAR *)yt_alloc((size_t)n + 2);
     return u->warp != NULL && u->from != NULL && u->todo != NULL
          && u->seen != NULL;
}

static VOID
freeroom(
UNIV *u)
{
     if (u->warp != NULL) {
          yt_free(u->warp);
     }
     if (u->from != NULL) {
          yt_free(u->from);
     }
     if (u->todo != NULL) {
          yt_free(u->todo);
     }
     if (u->seen != NULL) {
          yt_free(u->seen);
     }
}

static VOID
shortwarp(                             /* to a sector at most 10 away        */
YTSES *s,
UNIV *u,
LONG sec,
SHORT way)
{
     LONG d;
     SHORT i;

     d = pick(s,10);
     if (u->nsec - 10 < sec) {
          d = -d;
     }
     if (u->warp[IDX(sec + d)][IDX(way)] > 0 ||
          u->warp[IDX(sec)][IDX(way)] > 0) {
          return;
     }
     for (i = 0 ; i < 6 ; i++) {
          if (u->warp[IDX(sec + d)][i] == sec ||
               u->warp[IDX(sec)][i] == sec + d) {
               return;
          }
     }
     u->warp[IDX(sec + d)][IDX(way)] = (SHORT)sec;
     u->warp[IDX(sec)][IDX(way)] = (SHORT)(sec + d);
}

static VOID
longwarp(                              /* now and then, to anywhere          */
YTSES *s,
UNIV *u,
LONG sec)
{
     LONG to;

     do {
          if (rnd(s) < 0.985f) {
               return;
          }
          to = pick(s,u->nsec);
     } while (to == sec);
     if (u->warp[IDX(to)][5] > 0) {
          return;
     }
     yt_utput(s,lefts(yt_join("%s -%s              ",strs((FLOAT)sec),
          strs((FLOAT)to)),14));
     if (++u->wide == 5) {
          yt_utline(s,"");
          u->wide = 0;
     }
     u->warp[IDX(to)][5] = (SHORT)sec;
     u->warp[IDX(sec)][5] = (SHORT)to;
}

static VOID
makewarps(
YTSES *s,
UNIV *u,
SHORT first)                           /* sector 1 leads to this and up      */
{
     LONG sec;
     SHORT way;
     GBOOL any;

     for (way = 0 ; way < 6 ; way++) {
          u->warp[1][way] = (SHORT)(way + first);
          u->warp[way + first][way] = 1;
     }
     for (sec = 1 ; sec <= u->nsec ; sec++) {
          do {
               for (way = 0 ; way < 6 ; way++) {
                    if (rnd(s) <= 0.4f && way < 5) {
                         shortwarp(s,u,sec,way);
                    }
                    else if (way == 5 && u->warp[IDX(sec)][5] == 0) {
                         longwarp(s,u,sec);
                    }
               }
               any = FALSE;
               for (way = 0 ; way < 6 ; way++) {
                    any = any || u->warp[IDX(sec)][way] > 0;
               }
          } while (!any && sec > 1);
     }
}

static VOID
visit(                                 /* path search: sec can be reached    */
UNIV *u,
SHORT sec,
SHORT from)
{
     if (u->from[sec] == 0) {
          u->from[sec] = from;
          u->todo[IDX(++u->tail)] = sec;
          u->seen[sec] = TRUE;
     }
}

static VOID
joinsec(                               /* make sure sec can be reached       */
YTSES *s,
UNIV *u,
LONG sec)
{
     LONG head,to;
     SHORT way,here;

     memset(u->from,0,((size_t)u->nsec + 2) * sizeof(SHORT));
     u->from[1] = -1;
     u->todo[1] = 1;
     u->tail = 1;
     head = 1;
     do {
          here = u->todo[IDX(head)];
          for (way = 0 ; way < 6 ; way++) {
               visit(u,u->warp[here][way],here);
          }
          head++;
     } while (u->from[IDX(sec)] == 0 && head <= u->tail);
     if (head <= u->tail) {
          return;
     }
     yt_emit(s,YQ_LOCAL,0,0.0f,"\r");
     yt_utline(s,yt_join("*** Error - No Path to sector%s!!",
          strs((FLOAT)sec)));
     do {
          to = pick(s,sec - 1);
     } while (u->warp[IDX(to)][5] != 0);
     u->warp[IDX(to)][5] = (SHORT)sec;
     u->warp[IDX(sec)][5] = (SHORT)to;
     yt_utline(s,yt_join("Sector%s has been linked to sector%s",
          strs((FLOAT)sec),strs((FLOAT)to)));
}

static VOID
checkwarps(
YTSES *s,
UNIV *u,
GBOOL show)                            /* count along on the screen          */
{
     LONG sec;

     for (sec = 2 ; sec <= u->nsec ; sec++) {
          if (show) {
               yt_emit(s,YQ_LOCAL,0,0.0f,yt_join(
                    "\rVerifying warp to sector%s ",strs((FLOAT)sec)));
          }
          if (!u->seen[IDX(sec)]) {
               joinsec(s,u,sec);
          }
     }
}

static VOID
shortcuts(                             /* some sectors lead back to 1        */
YTSES *s,
UNIV *u)
{
     FLOAT sec;

     sec = sadd(smul(rnd(s),400.0f),8.0f);
     while (sec < (FLOAT)u->nsec) {
          if (u->warp[sidx(sec)][5] == 0) {
               u->warp[sidx(sec)][5] = 1;
          }
          sec = sadd(smul(rnd(s),400.0f),sec);
     }
}

static VOID
clearrec(                              /* empty name and numbers             */
YTSES *s)
{
     FLOAT *f;
     SHORT i;

     rec_setname(s,"");
     f = rec_field(&s->rec);
     for (i = 0 ; i < YTFIELDS ; i++) {
          f[i] = 0.0f;
     }
}

static VOID
putsectors(
YTSES *s,
UNIV *u,
GBOOL dots)
{
     LONG sec;
     SHORT way;

     for (sec = 1 ; sec <= u->nsec ; sec++) {
          get_sector(s,sec);
          if (dots && sec % 50 == 0) {
               yt_utput(s,".");
          }
          clearrec(s);
          for (way = 0 ; way < 6 ; way++) {
               s->rec.sec.warp[way] = (FLOAT)u->warp[IDX(sec)][way];
          }
          put_sector(s,sec);
     }
}

static VOID
putplayers(
YTSES *s)
{
     LONG i;

     for (i = 2 ; i <= s->plrend ; i++) {
          clearrec(s);
          put_player(s,i);
     }
}

/*--- ports, planets, Xannor ------------------------------------------------*/

static VOID
placeports(                            /* a sector for each port             */
YTSES *s,
UNIV *u)
{
     LONG i,sec;

     memset(u->seen,0,(size_t)u->nsec + 2);
     for (i = 1 ; i <= 4 ; i++) {
          u->todo[IDX(i)] = (SHORT)(i * 2 - 1);
          u->seen[IDX(i)] = TRUE;        /* not its sector: as it always was   */
     }
     for ( ; i <= u->nprt ; i++) {
          do {
               sec = pick(s,u->nsec - 1) + 1;
          } while (u->seen[IDX(sec)]);
          u->todo[IDX(i)] = (SHORT)sec;
          u->seen[IDX(sec)] = TRUE;
     }
}

static VOID
putports(
YTSES *s,
UNIV *u,
LONG today,
GBOOL list)                            /* a line for each, or dots           */
{
     YTPRT *p;
     CHAR name[LINSIZ];
     CHAR line[LINSIZ];
     LONG i,cls;
     LONG amt[3];
     LONG elas[3];
     SHORT j;

     p = &s->rec.prt;
     for (i = 1 ; i <= u->nprt ; i++) {
          line[0] = '\0';
          for (j = 0 ; j < 3 ; j++) {
               amt[j] = (LONG)sint(smul(rnd(s),31767.0f)) + 1000;
               ytu_cat(line,sizeof(line),lefts(yt_join("%s              ",
                    strs((FLOAT)amt[j])),14));
          }
          for (j = 0 ; j < 3 ; j++) {
               elas[j] = -pick(s,100);
          }
          if (i == 1) {
               ytu_copy(name,sizeof(name),"Earth");
          }
          else {
               yt_portname(s,name,sizeof(name));
          }
          cls = pick(s,3);
          elas[IDX(3 - cls)] = -elas[IDX(3 - cls)];
          if (list) {
               yt_utput(s,yt_join("%s%s",lefts(yt_join("%s              ",
                    strs((FLOAT)i)),14),line));
               yt_utline(s,name);
          }
          rec_setname(s,name);
          p->cls = (FLOAT)cls;
          p->day = (FLOAT)(today - 10);
          for (j = 0 ; j < 3 ; j++) {
               p->stock[j] = 0.0f;
               p->prod[j] = (FLOAT)amt[j];
               p->elas[j] = (FLOAT)elas[j];
          }
          p->namlen = (FLOAT)ytu_len(name);
          p->treas = 0.0f;
          p->sector = (FLOAT)u->todo[IDX(i)];
          p->owner = 0.0f;
          p->time = 0.0f;
          p->x17 = 0.0f;
          p->x18 = 0.0f;
          p->x23 = 0.0f;
          put_port(s,i);
          get_sector(s,u->todo[IDX(i)]);
          s->rec.sec.port = (FLOAT)i;
          put_sector(s,u->todo[IDX(i)]);
          if (!list && i % 15 == 0) {
               yt_utput(s,".");
          }
     }
}

static VOID
putplanets(                            /* none yet                           */
YTSES *s,
LONG count)
{
     LONG i;

     get_config(s);
     s->rec.cfg.plnend = (FLOAT)s->plnend;
     put_config(s);
     for (i = 1 ; i <= count ; i++) {
          s->rec.pln.namlen = 0.0f;
          put_planet(s,i);
     }
}

static VOID
putxannor(                             /* their first base                   */
YTSES *s)
{
     get_sector(s,s->xansec);
     s->rec.sec.figs = 10000.0f;
     s->rec.sec.figown = -1.0f;
     put_sector(s,s->xansec);
     get_sector(s,1);
     s->rec.sec.xanwin = (FLOAT)s->xansec;
     put_sector(s,1);
}

/*--- files -----------------------------------------------------------------*/

static VOID
newnews(                               /* today's news                       */
YTSES *s,
const CHAR *first)                     /* line to start with, or NULL        */
{
     static const SHORT box[] = {
          Y0786,Y0786,Y0787,Y0788,Y0787,Y0786,Y0786
     };
     YTFILE *fp;
     SHORT i;

     fp = txt_create("YTNEWS.DAT");
     if (fp == NULL) {
          return;
     }
     for (i = 0 ; first != NULL && i < 3 ; i++) {
          txt_write(fp,first);
     }
     for (i = 0 ; i < (SHORT)(sizeof(box) / sizeof(box[0])) ; i++) {
          txt_write(fp,yt_join("%s %s %s",yt_time(s),yt_date(s),
               yt_msg(s,box[i])));
     }
     txt_finish(fp);
}

static VOID
newnames(VOID)                         /* the alias file                     */
{
     YTFILE *fp;

     fp = txt_create("YTNAME.DAT");
     if (fp != NULL) {
          txt_write(fp,"Dummy,Dummy,Dummy,Dummy");
          txt_finish(fp);
     }
}

static GBOOL
begin(                                 /* empty data file, room to work in   */
YTSES *s,
UNIV *u,
LONG nsec)
{
     if (!getroom(u,nsec) || !db_create()) {
          freeroom(u);
          yt_utline(s,"Not enough memory or disk space!");
          return FALSE;
     }
     get_config(s);
     return TRUE;
}

/*--- YT-INIT ---------------------------------------------------------------*/

VOID
ytinit_new(
YTSES *s,
VOID (*askname)(CHAR *dst,USHORT size))
{
     UNIV u;
     YTCFG *c;
     FLOAT today;
     CHAR name[LINSIZ];

     yt_utseed(s);
     yt_utline(s,"");
     yt_utline(s,"Creating main data file: YTDATA.DAT");
     if (!begin(s,&u,YTMAXSEC)) {
          return;
     }
     u.nprt = PRTCNT;
     c = &s->rec.cfg;
     c->x22 = 6324.0f;
     s->year = (LONG)ytu_val(mids(yt_date(s),9,2));
     c->year = (FLOAT)s->year;
     yt_utline(s,"");
     yt_utline(s,yt_join("Starting year:%s",strs((FLOAT)s->year)));
     yt_utline(s,"Starting player info:");
     c->figs = 25.0f;
     yt_utline(s,"  # of fighters at start: 25");
     c->credits = 1005.0f;
     yt_utline(s,"  # of credits at start: 1005");
     c->holds = 10.0f;
     yt_utline(s,"  # of cargo holds at start: 10");
     c->deldays = 14.0f;
     yt_utline(s,"  # of days inactivity until an dead player is deleted: "
          "14");
     yt_daynm(s,&today,s->year);
     c->x11 = ssub(today,1.0f);
     yt_utline(s,"  Last day maintenance run: Yesterday");
     c->turnday = 500.0f;
     yt_utline(s,"  # of turns per day: 500");
     c->plays = 5.0f;
     yt_utline(s,"  # of times per day a user may play the lottery: 5");
     s->xansec = pick(s,u.nsec - 7);
     c->xansec = (FLOAT)s->xansec;
     yt_utline(s,yt_join("  Xannor Headquarters placed in sector:%s",
          strs((FLOAT)s->xansec)));
     c->genprt = 300.0f;
     yt_utline(s,"  Ports needed to initiate Genesis: 450");
     c->maxhld = 1000.0f;
     yt_utline(s,"  Maximum Cargo holds set to: 1000");
     yt_utline(s,"  Local screen on with remote callers: On");
     yt_utline(s,"");
     c->ldisp = -1.0f;
#ifndef YT_BBS                         /* the BBS module has its own menu */
     yt_utline(s,"If at any time you wish to change these settings, run "
          "YTCONFIG.");
     yt_utline(s,"");
#endif
     askname(name,sizeof(name));
     if (name[0] == '\0') {
          ytu_copy(name,sizeof(name),"YTSCORE.ASC");
     }
     rec_setname(s,name);
     c->scrlen = (FLOAT)ytu_len(name);
     yt_utline(s,"");
     s->plrend = PLRCNT + 1;
     s->secend = s->plrend + u.nsec;
     s->prtend = s->secend + u.nprt;
     s->plnend = s->prtend + PLNCNT;
     c->plrend = (FLOAT)s->plrend;
     put_config(s);
     yt_utline(s,"");
     yt_utline(s,"Generating Player Records for 50 Players.");
     putplayers(s);
     yt_utline(s,"");
     yt_utline(s,"Initializing sectors...");
     get_config(s);
     c->secend = (FLOAT)s->secend;
     put_config(s);
     yt_utline(s,"");
     yt_utline(s,"Generating Randomized Universe... Please be patient...");
     yt_utline(s,"");
     yt_utline(s,"Wormholes (Long Warps)..");
     yt_utline(s,"");
     makewarps(s,&u,1);
     yt_utline(s,"");
     yt_utline(s,"");
     yt_utline(s,"Verifying warps.. linking isolated sectors.");
     yt_utline(s,"");
     checkwarps(s,&u,TRUE);
     yt_utline(s,"");
     yt_utline(s,"");
     yt_utline(s," ** Warp verification complete!! **");
     yt_utline(s,"");
     yt_utline(s," ** Building shortcuts back to sector 1");
     shortcuts(s,&u);
     yt_utline(s,"");
     yt_utline(s,"Random sector data generated and verified. Writing...");
     putsectors(s,&u,FALSE);
     yt_utline(s,"");
     yt_utline(s,"Initializing ports...");
     placeports(s,&u);
     yt_utline(s,"");
     yt_utline(s,"   They started producing 10 days ago...");
     yt_utline(s,"");
     get_config(s);
     c->prtend = (FLOAT)s->prtend;
     put_config(s);
     yt_emit(s,YQ_STATUS,0,0.0f,"Port #        Prod Ore      Prod Org      "
          "Prod Equ      Port Name");
     putports(s,&u,(LONG)today,TRUE);
     yt_emit(s,YQ_STATUS,0,0.0f,"");
     freeroom(&u);
     yt_utline(s,"");
     yt_utline(s,"Initializing planets...");
     yt_utline(s,"   Maximum number of planets: 100");
     putplanets(s,PLNCNT);
     yt_utline(s,"");
     yt_utline(s,"Initializing the Xannor...");
     putxannor(s);
     yt_utline(s,"");
     yt_utline(s,"Setting up newspaper file.");
     newnews(s,NULL);
     yt_utline(s,"");
     yt_utline(s,"Initializing the alias file (Matches real name to alias.)");
     newnames();
     yt_utline(s,"");
     yt_utline(s,"Clearing YTRMSG.DAT  (Radio message file)");
     msg_kill(s);
     yt_utline(s,"");
     yt_utline(s,"Initialization completed sucessfully!");
     yt_utline(s,"");
     yt_utline(s,"<YT-INIT Normal Termination>");
     yt_utline(s,"");
#ifndef YT_BBS
     yt_utline(s,"Be SURE to run YTMAINT.EXE at LEAST ONCE per day EVERY "
          "DAY!");
     yt_utline(s,"");
     yt_utline(s,"Run YTCONFIG and change the default OPTIONS if you wish!");
     yt_utline(s,"");
#endif
     yt_utline(s,"Running initial maintenance...");
}

/*--- RMT-INIT and the prophesy ---------------------------------------------*/

VOID
ytinit_regen(                          /* new game with the old settings     */
YTSES *s,
const CHAR *who,                       /* player who did it                  */
GBOOL alone)                           /* nobody to send back to the BBS     */
{
     UNIV u;
     YTCFG *c;
     YTCFG old;
     YTFILE *fp;
     LONG nprt,npln;
     FLOAT today;
     CHAR name[LINSIZ];
     CHAR line[LINSIZ];
     SHORT i;

     yt_utseed(s);
     c = &s->rec.cfg;
     get_config(s);
     old = *c;
     ytu_left(name,sizeof(name),old.name,scint(old.scrlen));
     if (name[0] == '\0') {
          ytu_copy(name,sizeof(name),"NUL");
     }
     if (old.genprt < 20.0f || old.genprt > 300.0f) {
          old.genprt = 200.0f;
     }
     if (old.ldisp < -1.0f || old.ldisp > 0.0f || alone) {
          old.ldisp = -1.0f;
     }
     if (old.plays < 1.0f) {
          old.plays = 1.0f;
     }
     if (old.maxhld < 5.0f || old.maxhld > 1000.0f) {
          old.maxhld = 50.0f;
     }
     s->plrend = (LONG)old.plrend;
     s->secend = (LONG)old.secend;
     s->prtend = (LONG)old.prtend;
     s->plnend = (LONG)old.plnend;
     nprt = s->prtend - s->secend;
     npln = s->plnend - s->prtend;
     yt_utline(s,"");
     yt_utline(s,"          Yankee Trader Remote Initialization Program "
          "v2.2");
     yt_utline(s,"                         By Alan Davenport");
     yt_utline(s,"");
     yt_utline(s,"");
     yt_utline(s,"Re-creating main data file: YTDATA.DAT");
     if (!begin(s,&u,s->secend - s->plrend)) {
          return;
     }
     u.nprt = nprt;
     c->x22 = 6324.0f;
     s->year = (LONG)ytu_val(mids(yt_date(s),9,2));
     c->year = (FLOAT)s->year;
     yt_utline(s,"");
     yt_utline(s,"Starting player info:");
     yt_utline(s,yt_join("  # of fighters at start:%s",strs(old.figs)));
     c->figs = old.figs;
     yt_utline(s,yt_join("  # of credits at start:%s",strs(old.credits)));
     c->credits = old.credits;
     yt_utline(s,yt_join("  # of cargo holds at start:%s",strs(old.holds)));
     c->holds = old.holds;
     yt_utline(s,yt_join("  # of days inactivity until an dead player is "
          "deleted:%s",strs(old.deldays)));
     c->deldays = old.deldays;
     yt_daynm(s,&today,s->year);
     yt_utline(s,"  Last day maintenance run: Yesterday");
     c->x11 = ssub(today,1.0f);
     yt_utline(s,yt_join("  # of turns per day:%s",strs(old.turnday)));
     c->turnday = old.turnday;
     yt_utline(s,yt_join("  # of times per day a user may play the lottery:"
          "%s",strs(old.plays)));
     c->plays = old.plays;
     s->xansec = pick(s,u.nsec - 7);
     yt_utline(s,yt_join("  Xannor Headquarters placed in sector:%s",
          strs((FLOAT)s->xansec)));
     c->xansec = (FLOAT)s->xansec;
     yt_utline(s,yt_join("  Ports needed to initiate Genesis:%s",
          strs(old.genprt)));
     c->genprt = old.genprt;
     yt_utline(s,yt_join("  Maximum Cargo holds set to:%s",
          strs(old.maxhld)));
     c->maxhld = old.maxhld;
     c->ldisp = old.ldisp;
     yt_utline(s,yt_join("  Scoreboard bulletin name and path is: %s",name));
     rec_setname(s,name);
     c->scrlen = (FLOAT)ytu_len(name);
     yt_utline(s,"");
     c->plrend = old.plrend;
     put_config(s);
     yt_utline(s,"");
     yt_utline(s,yt_join("Generating Player Records for%s Players.",
          strs((FLOAT)(s->plrend - 1))));
     putplayers(s);
     yt_utline(s,"");
     yt_utline(s,"Initializing sectors...");
     get_config(s);
     c->secend = old.secend;
     put_config(s);
     yt_utline(s,"");
     yt_utline(s,"Generating Randomized Universe... Please be patient...");
     yt_utline(s,"");
     yt_utline(s,"Wormholes (Long Warps)..");
     yt_utline(s,"");
     makewarps(s,&u,2);
     yt_utline(s,"");
     yt_utline(s,"");
     yt_utline(s,"Verifying warps.. linking isolated sectors.");
     yt_utline(s,"");
     checkwarps(s,&u,FALSE);
     yt_utline(s,"");
     yt_utline(s," ** Warp verification complete!! **");
     yt_utline(s,"");
     yt_utline(s," ** Building shortcuts back to sector 1");
     shortcuts(s,&u);
     yt_utline(s,"");
     yt_utput(s,"Random sector data generated and verified. Writing...");
     putsectors(s,&u,TRUE);
     yt_utline(s,"");
     yt_utline(s,"");
     yt_utline(s,"Initializing ports... (Be patient)");
     placeports(s,&u);
     yt_utline(s,"");
     yt_utput(s,"   They started producing 10 days ago...");
     get_config(s);
     c->prtend = old.prtend;
     put_config(s);
     putports(s,&u,(LONG)today,FALSE);
     freeroom(&u);
     yt_utline(s,"");
     yt_utline(s,"");
     yt_utline(s,"Initializing planets...");
     yt_utline(s,yt_join("   Maximum number of planets:%s",
          strs((FLOAT)npln)));
     putplanets(s,npln);
     yt_utline(s,"");
     yt_utline(s,"Initializing the Xannor...");
     putxannor(s);
     yt_utline(s,"");
     yt_utline(s,"Setting up newspaper file.");
     ytu_copy(line,sizeof(line),yt_text(s,Y0784,who));
     newnews(s,line);
     yt_utline(s,"");
     yt_utline(s,"Setting up yesterday's newspaper file.");
     fp = txt_create("YTYNEWS.DAT");
     if (fp != NULL) {
          for (i = 0 ; i < NEWREP ; i++) {
               txt_write(fp,yt_msg(s,Y0785));
          }
          txt_finish(fp);
     }
     yt_utline(s,"");
     yt_utline(s,"Initializing the alias file (Matches real name to alias.)");
     newnames();
     yt_utline(s,"");
     yt_utline(s,"Clearing YTRMSG.DAT  (Radio message file)");
     msg_kill(s);
     for (i = 0 ; i < NEWREP ; i++) {
          msg_short(s,50,-2,-2,line);
     }
     yt_utline(s,"");
     yt_utline(s,"\007Initialization completed sucessfully!\007");
     if (strcmp(who,"The Sysop") != 0) {
          yt_utline(s,"");
          for (i = 0 ; i < 3 ; i++) {
               yt_utline(s,yt_join("Congratulations %s! You have fulfilled "
                    "the prophesy!!",who));
          }
     }
     if (!alone) {
          yt_utline(s,"");
          yt_utline(s,"Returning you to the BBS...");
     }
}

VOID
yt_genesis(                            /* the caller has fulfilled it        */
YTSES *s)
{
#ifdef YT_BBS                          /* there is no alias file             */
     CHAR who[LINSIZ];

     ytu_copy(who,sizeof(who),s->alias);
#else
     YTFILE *fp;
     CHAR part[4][LINSIZ];
     CHAR who[2 * LINSIZ];
     SHORT i;

     who[0] = '\0';
     fp = txt_open("YTNAME.DAT");
     if (fp != NULL) {
          while (!txt_eof(fp)) {
               for (i = 0 ; i < 4 ; i++) {
                    txt_field(fp,part[i],LINSIZ);
               }
               if (strcmp(yt_join("%s %s",part[0],part[1]),s->realnm) == 0) {
                    ytu_copy(who,sizeof(who),
                         yt_join("%s %s",part[2],part[3]));
               }
          }
          txt_close(fp);
     }
#endif
     ytinit_regen(s,who,s->local);
}

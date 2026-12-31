/* t_core.c - checks of single game steps, linked with a build's ytcore.lib. */
/* usage: t_core CHECK, in a folder with a disposable game.  0 = passed.     */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "YTENG.H"
#include "YTDATA.H"
#include "YTGAME.H"
#include "YTPLAT.H"

static YTSES ses;
static YTSES *s = &ses;
static int bad;

static VOID
show(YTSES *x,SHORT what,SHORT num,FLOAT secs,const CHAR *t)
{
     (VOID)x; (VOID)what; (VOID)num; (VOID)secs; (VOID)t;
}

static void
check(int ok,const char *what)
{
     printf("  %s: %s\n",ok ? "ok  " : "FAIL",what);
     if (!ok) {
          bad = 1;
     }
}

static void
type(const char *t)
{
     ytu_copy(s->io,sizeof(s->io),t);
     yterr = 0;
}

static void
plr(LONG n,const char *name,FLOAT sec,FLOAT figs,FLOAT cr,FLOAT team)
{
     get_player(s,n);
     rec_setname(s,name);
     s->rec.plr.namlen = (FLOAT)strlen(name);
     s->rec.plr.sector = sec;
     s->rec.plr.figs = figs;
     s->rec.plr.credits = cr;
     s->rec.plr.team = team;
     s->rec.plr.killer = 0;
     s->rec.plr.shields = 100;
     s->rec.plr.holds = 20;
     s->rec.plr.turns = 500;
     s->rec.plr.ports = 1;
     s->rec.plr.cloak = 0;
     s->rec.plr.ore = s->rec.plr.org = s->rec.plr.equ = 0;
     put_player(s,n);
     s->shpsec[n] = (LONG)sec;
     s->shpclk[n] = 0;
}

static int
warped(LONG a,LONG b)
{
     int i;

     get_sector(s,a);
     for (i = 0 ; i < 6 ; i++) {
          if ((LONG)s->rec.sec.warp[i] == b) {
               return 1;
          }
     }
     return 0;
}

static LONG
emptysec(LONG from)
{
     for ( ; ; from++) {
          get_sector(s,from);
          if (s->rec.sec.planet == 0 && s->rec.sec.figs == 0
            && s->rec.sec.mines == 0 && from != s->xansec) {
               return from;
          }
     }
}

int
main(int c,char **v)
{
     static const char *in[] = { "12","1234","69L","34",NULL };
     const char *t = c > 1 ? v[1] : "";
     LONG i,a,b,f,n,k,av;
     ULONG sd,q;
     FLOAT cr;

     yt_start(s);
     s->perform = show;
     s->nstop = 1;
     s->tmend = 86399.0f;
     if (!db_open()) {
          return 2;
     }
     yt_opndb(s);
     if (s->exiting) {
          printf("no game\n");
          return 2;
     }
     s->me = 2;
     strcpy(s->alias,"Alpha Tester");
     strcpy(s->first,"Alpha");
     s->hole1 = s->hole2 = 0;
     plr(2,"Alpha Tester",500,1000,5000000.0f,0);
     plr(3,"Beta Tester",600,1000,1000.0f,0);
     yt_getme(s);
     printf("%s\n",t);
     f = 0;
     if (!strcmp(t,"planet-prompt")) {
          for (i = 0 ; in[i] ; i++) {
               type(in[i]);
               s->plnrec = s->prtend + 3;
               st_pln_cmd(s);
               st_tak_ask(s);
               check(s->itcost >= 1 && s->itcost <= 9,in[i]);
          }
     }
     else if (!strcmp(t,"spy-sector")) {
          type("-5"); st_spy_sect(s); check(s->tempc == 0,"-5 is asked for again");
          type("0.5"); st_spy_sect(s); check(s->tempc == 0,"0.5 is asked for again");
          type("9999"); st_spy_sect(s); check(s->tempc == 0,"9999 is asked for again");
          type("77"); st_spy_sect(s); check(s->tempc == 77,"77 is taken");
     }
     else if (!strcmp(t,"port-sale")) {
          for (a = 10 ; ; a++) {
               get_sector(s,a);
               if (s->rec.sec.port > 1) {
                    break;
               }
          }
          b = (LONG)s->rec.sec.port;
          get_port(s,b);
          s->rec.prt.owner = 3;
          s->rec.prt.treas = 250;
          put_port(s,b);
          plr(2,"Alpha Tester",(FLOAT)a,1000,5000000.0f,0);
          yt_getme(s);
          msg_open(s);
          n = msg_count(s);
          st_buy_ask(s);
          type("Y");
          st_buy_yn(s);
          get_player(s,3);
          check(s->rec.plr.credits == 1000 && s->rec.plr.ports == 1,"seller unpaid while the name is asked for");
          msg_open(s);
          check(msg_count(s) == n,"no message to the seller yet");
          cr = (FLOAT)s->prtcst;
          st_buy_done(s);
          get_player(s,3);
          check(s->rec.plr.credits == 1250 + cr && s->rec.plr.ports == 0,"seller paid once, with the treasury");
          get_player(s,2);
          check(s->rec.plr.credits == 5000000.0f - cr,"buyer has paid");
          get_port(s,b);
          check(s->rec.prt.owner == 2 && s->rec.prt.treas == 0,"port has changed hands");
          msg_open(s);
          check(msg_count(s) == n + 1,"one message to the seller");
     }
     else if (!strcmp(t,"planet-move")) {
          a = emptysec(1000);
          b = emptysec(a + 1);
          for (sd = 1 ; ; sd++) {
               q = sd;
               if (ytu_rnd(&q) > 0.996f) {
                    break;
               }
          }
          get_sector(s,a);
          s->rec.sec.planet = 5;
          put_sector(s,a);
          get_planet(s,5);
          rec_setname(s,"Testworld");
          s->rec.pln.namlen = 9;
          s->rec.pln.owner = 2;
          put_planet(s,5);
          plr(2,"Alpha Tester",(FLOAT)a,0,1000,0);
          s->mvpln_rr = 700;           /* left by an earlier trip            */
          s->seed = sd;                /* the planet will be lost            */
          yt_mvpln(s,b,a,&f,0);
          get_player(s,2);
          printf("       fighters %g\n",s->rec.plr.figs);
          check(s->rec.plr.figs == 0,"no fighters, none lost");
          check(f != 0,"the trip ends when the planet is gone");
     }
     else if (!strcmp(t,"fighters-lost-message")) {
          plr(2,"Alpha Tester",500,100000.0f,1000,0);
          plr(3,"Beta Tester",500,1000,1000,0);
          yt_getme(s);
          s->target = 3;
          type("90000");
          msg_open(s);
          n = msg_count(s);
          st_shp_figs(s);
          msg_open(s);
          for (i = n + 1 ; i <= msg_count(s) ; i++) {
               msg_get(s,i);
               printf("       %s\n",s->msg.text);
               if (strstr(s->msg.text,"destroyed 1000 of") != NULL) {
                    f = 1;
               }
          }
          check(f,"message tells 1000 fighters");
     }
     else if (!strcmp(t,"path-sector-zero")) {
          n = s->secend - s->plrend;
          plr(s->plrend,"Last Slot",2500,2900,2700,0);
          get_player(s,s->plrend);
          s->rec.plr.lastday = 2000;
          put_player(s,s->plrend);
          srand(1);
          for (i = 0 ; i < 60 ; i++) {
               a = rand() % n + 1;
               b = rand() % n + 1;
               if (a == b) {
                    continue;
               }
               av = 0;
               yt_pathf(s,a,b,&av);
               while (av == 0 && a != b) {
                    k = s->path[a][1];
                    if (k == 0 || !warped(a,k)) {
                         f++;
                         break;
                    }
                    a = k;
               }
          }
          printf("       %d of 60 courses use a warp that is not there\n",(int)f);
          check(f == 0,"courses follow the warps");
          s->num = 1;
          type("5.4");
          st_avo_sect(s);
          check(s->avoid[1] == 5,"sector to avoid is a whole number");
     }
     else if (!strcmp(t,"loop-course")) {
          av = 1;
          s->avoid[1] = 1999.6f;
          yt_pathf(s,1,2000,&av);
          check(av == 1,"course finder gives up");
     }
     else if (!strcmp(t,"loop-spy")) {
          a = emptysec(1500);
          get_sector(s,a);
          for (i = 0 ; i < 6 ; i++) {
               s->rec.sec.warp[i] = 0;
          }
          s->rec.sec.port = 0;
          put_sector(s,a);
          s->spy[1][0] = (SHORT)a;
          s->spy[1][1] = 0;
          yt_spies(s,1);
          check(s->spy[1][0] == a,"spy without a way out stays");
     }
     else if (!strcmp(t,"sector-warning")) {
          a = emptysec(1000);
          get_sector(s,a);
          s->rec.sec.figs = 5000;
          s->rec.sec.figown = 3;
          put_sector(s,a);
          s->tmate = TRUE;             /* from the player's own fighters     */
          yt_scwrn(s,(FLOAT)a,&f);
          check(f != 0,"warned about an enemy without a team");
          plr(2,"Alpha Tester",500,1000,1000,7);
          plr(3,"Beta Tester",600,1000,1000,7);
          s->tmate = FALSE;
          yt_scwrn(s,(FLOAT)a,&f);
          check(f == 0,"no warning about a team mate");
     }
     else if (!strcmp(t,"xannor-base-sector")) {
          a = s->xansec;
          get_sector(s,a);
          s->rec.sec.figs = 50000.0f;
          s->rec.sec.figown = -1;
          put_sector(s,a);
          get_sector(s,a);
          for (i = 0 ; i < 6 ; i++) {
               if (s->rec.sec.warp[i] > 0) {
                    if (s->hole1 == 0) {
                         s->hole1 = (LONG)s->rec.sec.warp[i];
                    }
                    else if (s->hole2 == 0) {
                         s->hole2 = (LONG)s->rec.sec.warp[i];
                    }
               }
          }
          for (i = 0 ; i < 8 ; i++) {
               s->worth = 30000000.0f;
               s->xantgt = 0;
               yt_xanat(s);
               if (s->xansec != a) {
                    f++;
               }
               s->xansec = a;
          }
          printf("       base sector lost %d of 8 times\n",(int)f);
          check(f == 0,"game still knows where the base is");
     }
     else {
          return 2;
     }
     return bad;
}

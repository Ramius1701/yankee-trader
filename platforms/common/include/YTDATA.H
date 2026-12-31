/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTDATA.H - The game's records, the caller's session and the files.     *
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

#ifndef YTDATA_H
#define YTDATA_H

#include "YTUTIL.H"

/* ---- Records of the game's data files ----------------------------------- */

/* YTDATA.DAT has records of 137 bytes: a name of 41 characters and 23       */
/* singles.  The same places mean different things for players, sectors,      */
/* ports and planets.  The game reads fields long after the record was       */
/* fetched, sometimes through another layout, so the five layouts share      */
/* one buffer, as in the original.                                           */

#define YTRECLEN 137
#define YTNAMLEN 41
#define YTFIELDS 23
#define YTPASLOT 18                    /* team password sits in this field   */

/* record 1: settings of the game                                            */
typedef struct {
     CHAR name[YTNAMLEN + 1];
     FLOAT scrlen;                     /* length of the score file name      */
     FLOAT year;                       /* base year of the day numbers       */
     FLOAT turnday;                    /* turns per day                      */
     FLOAT plrend;                     /* last player record                 */
     FLOAT secend;                     /* last sector record                 */
     FLOAT prtend;                     /* last port record                   */
     FLOAT figs;                       /* fighters of a new player           */
     FLOAT credits;                    /* credits of a new player            */
     FLOAT holds;                      /* cargo holds of a new player        */
     FLOAT deldays;                    /* days until an idle player goes     */
     FLOAT x11;
     FLOAT ldisp;                      /* local display on (-1) or off       */
     FLOAT x13;
     FLOAT plnend;                     /* last planet record                 */
     FLOAT x15;
     FLOAT plays;                      /* lottery plays per day              */
     FLOAT genprt;                     /* number of generated ports          */
     FLOAT x18;
     FLOAT x19;
     FLOAT xansec;                     /* sector of the Xannor base          */
     FLOAT maxhld;                     /* most cargo holds a ship has        */
     FLOAT x22;
     FLOAT cfgx1;                      /* set to 100 when empty              */
} YTCFG;

/* records 2 to plrend: players                                              */
typedef struct {
     CHAR name[YTNAMLEN + 1];
     FLOAT lastday;                    /* day of the last visit              */
     FLOAT killer;                     /* who destroyed the ship, 0 none     */
     FLOAT turns;                      /* turns left                         */
     FLOAT shields;                    /* shield points                      */
     FLOAT sector;                     /* where the ship is                  */
     FLOAT figs;                       /* fighters on board                  */
     FLOAT holds;                      /* cargo holds                        */
     FLOAT ore;
     FLOAT org;                        /* organics                           */
     FLOAT equ;                        /* equipment                          */
     FLOAT credits;
     FLOAT namlen;                     /* length of the name, 0 = free       */
     FLOAT team;                       /* team number                        */
     FLOAT scanner;                    /* has a scanner                      */
     FLOAT missiles;
     FLOAT x16;
     FLOAT plays;                      /* lottery plays today                */
     FLOAT worth;                      /* net worth, set by the score list   */
     FLOAT bolts;                      /* plasma bolts                       */
     FLOAT ports;                      /* ports owned                        */
     FLOAT forces;                     /* ground forces                      */
     FLOAT cloak;                      /* cloak strength, 0 to 1             */
     FLOAT mines;
} YTPLR;

/* plrend + sector number: sectors and teams                                 */
typedef struct {
     CHAR name[YTNAMLEN + 1];
     FLOAT warp[6];                    /* sectors next to this one           */
     FLOAT port;                       /* port number, 0 none                */
     FLOAT x8;
     FLOAT tmnlen;                     /* team: length of its name           */
     FLOAT tmcapt;                     /* team: captain                      */
     FLOAT figs;                       /* fighters left here                 */
     FLOAT figown;                     /* their owner, -1 Xannor, -2 rogue   */
     FLOAT x13;
     FLOAT planet;                     /* planet number, 0 none              */
     FLOAT x15;
     FLOAT x16;
     FLOAT xanwin;                     /* record S0+21: who beat the base    */
     FLOAT mem1;                       /* team: members                      */
     FLOAT x19;                        /* team: password, as 4 characters    */
     FLOAT mem2;
     FLOAT mem3;
     FLOAT mem4;
     FLOAT mines;
} YTSEC;

/* secend + port number: ports                                               */
typedef struct {
     CHAR name[YTNAMLEN + 1];
     FLOAT cls;                        /* what it sells: 1 equ, 2 org, 3 ore */
     FLOAT day;                        /* day of the last update             */
     FLOAT stock[3];                   /* goods in stock                     */
     FLOAT prod[3];                    /* production per day                 */
     FLOAT elas[3];                    /* how the price moves                */
     FLOAT namlen;
     FLOAT treas;                      /* takings not collected yet          */
     FLOAT sector;
     FLOAT owner;
     FLOAT time;                       /* minute of the last update          */
     FLOAT x17;
     FLOAT x18;
     FLOAT x19;
     FLOAT x20;
     FLOAT x21;
     FLOAT x22;
     FLOAT x23;
} YTPRT;

/* prtend + planet number: planets                                           */
typedef struct {
     CHAR name[YTNAMLEN + 1];
     FLOAT day;                        /* day of the last update             */
     FLOAT prod[3];                    /* production per day                 */
     FLOAT stock[3];                   /* goods in stock                     */
     FLOAT missiles;
     FLOAT owner;
     FLOAT forces;                     /* ground forces                      */
     FLOAT x11;
     FLOAT namlen;                     /* length of the name, 0 = no planet  */
     FLOAT time;                       /* minute of the last update          */
     FLOAT x14;
     FLOAT x15;
     FLOAT x16;
     FLOAT x17;
     FLOAT x18;
     FLOAT bolts;
     FLOAT bank;                       /* credits in the bank                */
     FLOAT x21;
     FLOAT mines;
     FLOAT figs;
} YTPLN;

typedef union {
     YTCFG cfg;
     YTPLR plr;
     YTSEC sec;
     YTPRT prt;
     YTPLN pln;
} YTREC;

/* Sub-space radio message, YTRMSG.DAT                                       */

#define YTMSGREC 86
#define YTMSGTXT 74

typedef struct {
     FLOAT life;                       /* 0 read, 1 new, more: days left     */
     FLOAT to;                         /* player, -2 everybody               */
     FLOAT from;                       /* player, -1 Xannor, -2 game         */
     CHAR text[YTMSGTXT + 1];
} YTMSG;

/* held is the stored form of the record in r.  Fields that are not changed  */
/* keep their stored bytes when the record is written back.                  */

FLOAT *rec_field(YTREC *r);            /* the 23 numbers as an array         */
VOID rec_load(YTREC *r,const UCHAR *held);
VOID rec_store(const YTREC *r,UCHAR *held);
VOID msg_load(YTMSG *m,const UCHAR *raw);
VOID msg_store(const YTMSG *m,UCHAR *raw);

/* ---- A caller's session ------------------------------------------------- */

#define LINSIZ   256                   /* a text                             */
#define NAMSIZ   64                    /* a first or last name               */
#define INBSIZ   1024                  /* a typed line                       */
#define KBSIZ    4096                  /* commands typed ahead               */
#ifndef YTMAXPLR
#define YTMAXPLR 51                    /* last player record there can be    */
#endif
#define YTMAXSEC 3000                  /* sectors there can be               */

#ifdef YT_BBS
#define YT_NOLOCAL                     /* no local screen, nothing queued for */
#endif                                 /*     it                             */

#ifndef QUESIZ
#ifdef YT_DOOR16
#define QUESIZ   512                   /* output queue; the DOS door does    */
#else                                  /*     not use it                     */
#define QUESIZ   32768U
#endif
#endif

typedef struct {                       /* one item of output                 */
     SHORT what;                       /* YQ_ code                           */
     SHORT num;
     FLOAT secs;
     const CHAR *text;
} YTITEM;

typedef struct {                       /* the same, in the queue             */
     UCHAR what;
     UCHAR more;                       /* a YTQNUM follows                   */
     USHORT len;                       /* then text, with its end, or 0      */
} YTQHDR;

typedef struct {
     FLOAT secs;
     SHORT num;
} YTQNUM;

/* Everything about one caller's session.  Names in capitals are the         */
/* variables of the original.                                                */

typedef struct ytses YTSES;

#define YT_BUSY_PORT   1               /* kinds of place for s->busy         */
#define YT_BUSY_PLANET 2

struct ytses {

     /* the engine                                                           */

     SHORT st;                         /* state to run next                  */
     SHORT kind;                       /* input wanted, K_ code              */
     GBOOL waiting;                    /* for that input                     */
     GBOOL exiting;                    /* session is over                    */
     VOID (*perform)(YTSES *s,SHORT what,SHORT num,FLOAT secs,
          const CHAR *text);           /* host shows output at once, or NULL */
     GBOOL (*busy)(YTSES *s,SHORT kind,LONG num);     /* a host with several */
                                       /*     callers: is somebody else      */
                                       /*     there?  NULL: never            */
     GBOOL (*grow)(YTSES *s);          /* a host that can add player records */
                                       /*     when none is free.  It leaves  */
                                       /*     rec and held alone             */
     USHORT qhead;                     /* output queue                       */
     USHORT qtail;
     USHORT qlast;                     /* where the last item is, if text can*/
                                       /*     be added to it, plus 1         */
     USHORT qlost;                     /* items that did not fit             */
     SHORT gates;                      /* page prompts not answered yet      */
     SHORT col;                        /* column of the local cursor         */
     LONG lastfg;                      /* colours the caller has now         */
     LONG lastbg;
     GBOOL noeol;                      /* next counted text has no new line  */
     DOUBLE warned;                    /* minutes left at the last warning   */
     FLOAT clktim;                     /* when the clock is due              */
     FLOAT tmend;                      /* when the time is up                */
     ULONG seed;                       /* random numbers                     */
     VOID *showfp;                     /* text file on the screen            */
     VOID *scorfp;                     /* score list being written           */
     UCHAR held[YTRECLEN];             /* current record as stored           */
     YTREC rec;                        /* the same, its fields               */
     YTMSG msg;                        /* current radio message              */
#ifdef YT_BBS
     LONG *shpsec;                     /* the same two, YTMAXPLR + 2 of each, */
     FLOAT *shpclk;                    /*     from the host                  */
#else
     LONG shpsec[YTMAXPLR + 2];        /* sector of every ship               */
     FLOAT shpclk[YTMAXPLR + 2];       /* cloak of every ship                */
#endif
     CHAR inbuf[INBSIZ];               /* line being typed                   */
     CHAR savcmd[INBSIZ];              /* line kept for Ctrl-R               */
     CHAR work[INBSIZ];
     CHAR pend[LINSIZ];                /* counted text put out last          */
     CHAR realnm[LINSIZ];              /* caller's real name                 */

     /* where to go on after a shared piece of the game                      */

     SHORT ret_alias;
     SHORT ret_find;
     SHORT ret_instr;
     SHORT ret_mines;
     SHORT ret_open;
     SHORT ret_plname;
     SHORT ret_prtnam;
     SHORT ret_quit;
     SHORT ret_radio;
     SHORT ret_showf;
     SHORT ret_stmap;
     SHORT ret_tmname;
     SHORT ret_tmpass;
     SHORT ret_trade;
     SHORT ret_trdsc;
     SHORT ret_usetn;

     /* the game                                                             */

     LONG year;                        /* game base year                     */
     GBOOL nocloak;                    /* anti-cloak bought: own cloak fails */
     CHAR bbsnam[LINSIZ];              /* BBS name from DORINFO              */
     FLOAT baspri[5];                  /* base commodity prices              */
     LONG bg;                          /* background colour                  */
     LONG hole1;                       /* space-time disruption sector 1     */
     LONG hole2;                       /* space-time disruption sector 2     */
     LONG blink;                       /* blink attribute flag               */
     FLOAT day;                        /* day number / days elapsed (also    */
                                       /*     temp)                          */
     CHAR buysel[LINSIZ];              /* "buy"/"sell" verb                  */
     GBOOL noteam;                     /* no-team flag                       */
     LONG warp[7];                     /* current sector warps               */
     GBOOL killed;                     /* player ship destroyed flag         */
     FLOAT avoid[31];                  /* autopilot sectors to avoid         */
     LONG fg;                          /* foreground colour                  */
     CHAR scrfil[LINSIZ];              /* scoreboard file name               */
     CHAR first[NAMSIZ];               /* user first name                    */
     FLOAT mnfigs;                     /* fighters absorbing mine hits       */
     GBOOL ansi;                       /* ANSI graphics enabled              */
     LONG hi;                          /* bright/bold attribute flag         */
     LONG plnrec;                      /* current planet record number       */
     GBOOL local;                      /* local mode (no modem)              */
     CHAR last[NAMSIZ];                /* user last name                     */
     LONG plnend;                      /* last planet record                 */
     LONG plrend;                      /* sector record base (last player    */
                                       /*     rec)                           */
     LONG secend;                      /* port record base (last sector rec) */
     LONG prtend;                      /* planet record base (last port rec) */
     LONG maxhld;                      /* maximum holds                      */
     DOUBLE amt[10];                   /* stock amounts                      */
     LONG target;                      /* target/other record number         */
     FLOAT prod[11];                   /* port/planet production rates       */
     LONG retal;                       /* missile victim who shoots back     */
     FLOAT pinc[10];                   /* planet production increments       */
     LONG me;                          /* player record number               */
     CHAR alias[LINSIZ];               /* player alias                       */
     LONG cursec;                      /* current sector                     */
     LONG genprt;                      /* ports needed for Genesis           */
     SHORT path[YTMAXSEC + 1][2];      /* finder table                       */
     LONG secrec;                      /* current sector record number       */
     FLOAT salhld;                     /* holds sale discount                */
     FLOAT salfig;                     /* fighters sale discount             */
     FLOAT salgrf;                     /* ground forces sale discount        */
     FLOAT salshd;                     /* shields sale discount              */
     DOUBLE worth;                     /* player net worth                   */
     GBOOL ldisp;                      /* local display on                   */
     GBOOL sndloc;                     /* local sound on                     */
     SHORT spy[4][2];                  /* hunt sectors                       */
     CHAR sysfst[NAMSIZ];              /* sysop first name                   */
     CHAR syslst[NAMSIZ];              /* sysop last name                    */
     FLOAT workn;                      /* work value (team no./turns)        */
     LONG member[5];                   /* team member records                */
     FLOAT turns;                      /* turns left                         */
     GBOOL iscapt;                     /* player is team captain             */
     LONG capt;                        /* team captain record                */
     LONG plays;                       /* plays allowed per day              */
     CHAR tleft[16];                   /* time left display string           */
     GBOOL tmate;                      /* other player is teammate           */
     CHAR tmname[LINSIZ];              /* team name                          */
     CHAR tmpass[LINSIZ];              /* team password                      */
     LONG turnday;                     /* turns per day                      */
     GBOOL sndrem;                     /* remote sound on                    */
     LONG xansec;                      /* Xannor HQ sector                   */
     LONG xantgt;                      /* player who provoked the Xannor     */
     CHAR kbuff[KBSIZ];                /* type-ahead command buffer          */
     FLOAT aclcst;                     /* anti-cloak price                   */
     CHAR afirst[LINSIZ];              /* alias first name                   */
     CHAR alast[LINSIZ];               /* alias last name                    */
     CHAR apcmd[KBSIZ];                /* autopilot keystroke string         */
     FLOAT atkfig;                     /* fighters to attack with            */
     DOUBLE bankb;                     /* planet bank balance                */
     FLOAT bolts;                      /* ship plasma bolts                  */
     FLOAT chunk;                      /* fighters per battle round          */
     LONG clkcst;                      /* cloak energy price                 */
     FLOAT cloak;                      /* cloak energy level                 */
     DOUBLE credits;                   /* ship credits                       */
     DOUBLE dfigs;                     /* defending/enemy fighters           */
     LONG dfown;                       /* sector fighter owner id            */
     FLOAT dsccst;                     /* danger scanner price               */
     LONG emenu;                       /* Earth menu shown flag              */
     FLOAT empty;                      /* empty cargo holds                  */
     DOUBLE figs;
     GBOOL filok;
     LONG flag;                        /* general flag                       */
     FLOAT forces;                     /* ship ground forces                 */
     CHAR fownam[LINSIZ];
     CHAR fs[LINSIZ];                  /* search text for edit               */
     FLOAT gfcst;                      /* ground force price                 */
     DOUBLE hold[8];                   /* ship holds/cargo/inventory array   */
     GBOOL hostil;                     /* mercenaries hostile flag           */
     LONG i;                           /* general loop index                 */
     CHAR io[INBSIZ];                  /* line to print / input just read    */
     FLOAT itcost;                     /* item number / cost                 */
     CHAR itname[10][LINSIZ];          /* item name labels (Ore, Organics...)*/
     LONG j;                           /* general FOR loop counter           */
     CHAR key[LINSIZ];                 /* keystroke read                     */
     DOUBLE kills;                     /* enemy fighters destroyed           */
     LONG lncnt;                       /* lines printed (paging)             */
     DOUBLE lost;                      /* own fighters lost / deposit amt    */
     LONG mindrp;                      /* mines dropped this sector flag     */
     FLOAT mines;                      /* ship mines                         */
     FLOAT missiles;                   /* ship missiles                      */
     LONG mlno;                        /* current radio message line number  */
     FLOAT movto;                      /* sector to move to                  */
     CHAR msgln[22][LINSIZ];           /* message display line               */
     LONG mvlast;                      /* planet move reached destination    */
                                       /*     flag                           */
     CHAR newtm[LINSIZ];
     CHAR npname[LINSIZ];              /* planet name                        */
     LONG nrcpt;                       /* number of recipients               */
     LONG nstop;                       /* non-stop output (no paging)        */
     FLOAT num;                        /* general number input               */
     CHAR oname[LINSIZ];               /* other player/port name             */
     LONG pathl;                       /* path length in turns               */
     LONG pathsc;                      /* path step sector / trade direction */
                                       /*     sign                           */
     CHAR phrase[LINSIZ];              /* temp phrase string                 */
     LONG planet;                      /* planet number in sector            */
     CHAR plnam[LINSIZ];               /* new planet name                    */
     LONG plncst;                      /* cost of a new planet               */
     LONG plr;                         /* player record loop (attack target  */
                                       /*     scan)                          */
     LONG ports;                       /* ports owned                        */
     FLOAT price[5];                   /* port price per cargo item          */
     DOUBLE prtcst;                    /* port sale price                    */
     LONG prtown;                      /* port owner player                  */
     LONG prtrec;                      /* port record number                 */
     FLOAT pstat[5];                   /* port buy/sell status per item      */
     LONG savclr;                      /* saved text color                   */
     FLOAT scanner;                    /* danger scanner installed           */
     FLOAT shcst;                      /* shield power price                 */
     CHAR shfile[LINSIZ];              /* DORINFO file path                  */
     FLOAT shields;                    /* ship shields                       */
     FLOAT shots;                      /* missiles/bolts to send             */
     LONG spies;                       /* number of active spies             */
     FLOAT spycst;                     /* spy price                          */
     GBOOL stopq;                      /* stop/quit output flag              */
     LONG team;                        /* player's team number               */
     FLOAT tempa;                      /* general work number                */
     FLOAT tempb;                      /* work value (remaining/target/flag) */
     FLOAT tempc;                      /* work value (credit delta etc)      */
     FLOAT there;                      /* amount already present             */
     FLOAT tmqty;                      /* time minutes / max trade qty       */
     LONG today;                       /* today's day number                 */
     DOUBLE traded;                    /* any trade offered flag             */
     FLOAT trcred;                     /* credits for this trade             */
     DOUBLE treas;                     /* port treasury credits              */
     FLOAT trqty;                      /* trade quantity                     */
     CHAR versn[LINSIZ];               /* version string                     */
     LONG weapon;                      /* weapon type (0 missile, 2 bolt)    */
     LONG wrapp;                       /* word-wrap position                 */
     CHAR ws[LINSIZ];                  /* work string (names, edit line)     */
     CHAR ynprm[LINSIZ];               /* yes/no prompt text                 */
     LONG clrsl_annc;                  /* sale announced flag                */
     FLOAT clrsl_disc;                 /* sale discount fraction             */
     CHAR clrsl_item[LINSIZ];          /* sale item name                     */
     LONG missl_dm;                    /* saved color / ship mines           */
     FLOAT mvpln_rr;                   /* MVPLN RR                           */
     LONG prfit_nr;                    /* routes found count                 */
     LONG radio_fd;
     LONG radio_lnc;
     LONG radio_log;
     LONG radio_lr;
     LONG radio_ls;
     LONG radio_msgrc;
     LONG radio_player;
     CHAR scwrn_fmsg[LINSIZ];          /* fighters warning text              */
     FLOAT shtbk_shots;                /* missiles fired back                */
     LONG spies_fown;                  /* fighter owner                      */
     LONG spies_fs;                    /* first other-ship flag              */
     LONG spies_i;                     /* spy loop index                     */
     LONG spies_nshp;                  /* ships seen count                   */
     LONG spies_rpted;                 /* spy has reported flag              */
     LONG spies_si;                    /* ship/player loop index             */
     LONG spies_spys;                  /* spy current sector                 */
     LONG stmap_conts;                 /* continuous (no pause) flag         */
     LONG stmap_dist;                  /* jump distance from start           */
     GBOOL stmap_dshwn;                /* distance header shown flag         */
     CHAR stmap_key[LINSIZ];           /* more-prompt keypress               */
     LONG stmap_lines;                 /* lines printed since pause          */
     LONG stmap_nbsec;                 /* neighbor sector to queue           */
     LONG stmap_nextq;                 /* next-distance queue head           */
     LONG stmap_sect;                  /* current sector being scanned       */
     CHAR stmap_sells[LINSIZ];         /* buy/sell selector                  */
     LONG stmap_tm;                    /* player team number                 */
     LONG stmap_what;                  /* starmap search mode                */
     CHAR tminf_cn[LINSIZ];            /* captain name                       */
     CHAR tmnot_text[LINSIZ];          /* team notice message                */
     SHORT trdsc_ad[6];                /* adjacent sector list               */
     CHAR trdsc_fl[LINSIZ];            /* from-commodity label               */
     LONG trdsc_hp;                    /* home port type                     */
     CHAR trdsc_key[LINSIZ];           /* More? answer                       */
     FLOAT trdsc_pp[4];                /* home port prices                   */
     LONG trdsc_rc;                    /* routes listed count                */
     LONG trdsc_sc;                    /* sector loop                        */
     LONG trdsc_wi;                    /* warp index 0-5                     */

     CHAR que[QUESIZ];
};

/* ---- Access to the game data -------------------------------------------- */

/* The game's data.  YTDBF.C keeps it in the original files.  Record         */
/* numbers are those of the original: one file, players first, then          */
/* sectors, ports and planets.                                               */

/* Fetch into, or write from, the current record s->rec                      */
VOID get_record(YTSES *s,LONG n);
VOID put_record(YTSES *s,LONG n);

#define get_config(s)   get_record(s,1L)
#define put_config(s)   put_record(s,1L)
#define get_player(s,n) get_record(s,(LONG)(n))
#define put_player(s,n) put_record(s,(LONG)(n))
#define get_sector(s,n) get_record(s,(s)->plrend + (LONG)(n))
#define put_sector(s,n) put_record(s,(s)->plrend + (LONG)(n))
#define get_port(s,n)   get_record(s,(s)->secend + (LONG)(n))
#define put_port(s,n)   put_record(s,(s)->secend + (LONG)(n))
#define get_planet(s,n) get_record(s,(s)->prtend + (LONG)(n))
#define put_planet(s,n) put_record(s,(s)->prtend + (LONG)(n))

VOID rec_setname(YTSES *s,const CHAR *name);
VOID rec_noname(YTSES *s);
VOID rec_setpass(YTSES *s,const CHAR *word);
CHAR *rec_pass(YTSES *s);

GBOOL db_create(VOID);                 /* the same, new and empty            */
GBOOL db_open(VOID);                   /* YTDATA.DAT                         */
VOID db_close(VOID);
LONG db_count(VOID);                   /* records in it                      */

/* Radio messages                                                            */
VOID msg_open(YTSES *s);
VOID msg_close(YTSES *s);
LONG msg_count(YTSES *s);
VOID msg_get(YTSES *s,LONG n);         /* into s->msg                        */
VOID msg_put(YTSES *s,LONG n);
VOID msg_add(YTSES *s,LONG to,LONG from,const CHAR *text);
VOID msg_kill(YTSES *s);               /* delete all                         */
VOID msg_pack(YTSES *s);               /* delete those with life 0           */
VOID msg_short(YTSES *s,LONG life,LONG to,LONG from,const CHAR *text);

/* News, error log, aliases                                                  */
VOID news_add(YTSES *s,const CHAR *text);
VOID log_error(const CHAR *text);
VOID name_find(YTSES *s,CHAR *first,CHAR *last,LONG *found);
VOID name_used(YTSES *s,const CHAR *full,LONG *used);
VOID name_add(YTSES *s,const CHAR *first,const CHAR *last,
     const CHAR *afirst,const CHAR *alast);
VOID name_drop(YTSES *s,const CHAR *full);

/* Text files, with the line ends and end mark of the original               */
#define YTFILE VOID
GBOOL txt_append(const CHAR *name,const CHAR *text);
YTFILE *txt_open(const CHAR *name);
GBOOL txt_eof(YTFILE *fp);
GBOOL txt_line(YTFILE *fp,CHAR *dst,USHORT size);
GBOOL txt_field(YTFILE *fp,CHAR *dst,USHORT size);
YTFILE *txt_create(const CHAR *name);
VOID txt_write(YTFILE *fp,const CHAR *text);
VOID txt_close(YTFILE *fp);            /* after txt_open                     */
VOID txt_finish(YTFILE *fp);           /* after txt_create                   */

#endif                                 /* YTDATA_H                           */

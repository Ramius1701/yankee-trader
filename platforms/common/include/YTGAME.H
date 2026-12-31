/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTGAME.H - Routines of the game that never wait.                       *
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

#ifndef YTGAME_H
#define YTGAME_H

#include <stdarg.h>
#include "YTDATA.H"
#include "YTMSG.H"
#include "YTSTATE.H"

/* ---- Routines of the game ----------------------------------------------- */

/* Routines of the game that never wait, by file                             */

/* YTENG.C, YTTEXT.C                                                         */
VOID yt_vfmt(CHAR *dst,USHORT size,const CHAR *fmt,va_list ap);
VOID yt_emits(YTSES *s,const CHAR *text);
VOID yt_setcl(YTSES *s);

/* YTDATA.C                                                                  */
VOID yt_opndb(YTSES *s);
VOID yt_lckot(YTSES *s);
VOID yt_ansopen(YTSES *s);
VOID yt_hqtext(YTSES *s);
VOID yt_genesis(YTSES *s);
VOID fil_open(YTSES *s,const CHAR *name);
GBOOL fil_eof(YTSES *s);
VOID fil_line(YTSES *s,CHAR *dst);
VOID fil_close(YTSES *s);
VOID sc_open(YTSES *s,const CHAR *name);
VOID sc_line(YTSES *s,SHORT id,...);
VOID sc_lines(YTSES *s,const CHAR *text);
VOID sc_using(YTSES *s,const CHAR *fmt,const CHAR *types,...);
VOID sc_close(YTSES *s);

/* YTTEXT.C                                                                  */
VOID yt_title(YTSES *s,const CHAR *line);

/* YTCMD.C                                                                   */
VOID yt_daily(YTSES *s,LONG today);
VOID yt_daynm(YTSES *s,FLOAT *result,LONG base);
VOID yt_newsh(YTSES *s,LONG today,LONG player);
VOID yt_clrsl(YTSES *s,LONG nosale);
VOID yt_chkturn(YTSES *s);
VOID yt_getme(YTSES *s);
VOID yt_shospy(YTSES *s);

/* YTMAP.C                                                                   */
VOID yt_pathf(YTSES *s,LONG from,LONG to,LONG *useavd);
VOID yt_sensr(YTSES *s,const LONG *secs,LONG *scan,CHAR *ownnam);
VOID yt_scwrn(YTSES *s,FLOAT sector,LONG *hazard);

/* YTWAR.C                                                                   */
VOID yt_shpdn(YTSES *s,LONG victim,LONG killer);
VOID yt_salvg(YTSES *s,LONG victim,LONG winner);
VOID yt_mines(YTSES *s);
VOID yt_missl(YTSES *s,LONG *from,FLOAT *to,FLOAT *count);
VOID yt_unclk(YTSES *s,FLOAT cost);
VOID yt_xanat(YTSES *s);
VOID yt_figvs(YTSES *s,DOUBLE *figs,FLOAT *shields);
VOID yt_shtbk(YTSES *s);
VOID yt_ewarp(YTSES *s);
VOID yt_xanhq(YTSES *s);
VOID yt_plasm(YTSES *s,LONG *from,FLOAT *to,FLOAT bolts,LONG merc);

/* YTPLN.C                                                                   */
VOID yt_mvpln(YTSES *s,LONG dest,LONG from,LONG *failed,LONG show);
VOID yt_landp(YTSES *s,LONG *denied);
VOID yt_invad(YTSES *s,LONG *failed,FLOAT *troops);
VOID yt_mypln(YTSES *s);
VOID yt_prfit(YTSES *s);
VOID yt_ldpln(YTSES *s,LONG planet);
VOID yt_shoplanet(YTSES *s);

/* YTTEAM.C                                                                  */
VOID yt_tminf(YTSES *s);
LONG yt_teams(YTSES *s);
VOID yt_ldtem(YTSES *s,FLOAT team);
VOID yt_mates(YTSES *s,FLOAT other);
VOID yt_tmnot(YTSES *s,const CHAR *passwd,LONG event,FLOAT team);

/* YTMISC.C                                                                  */
VOID yt_randn(YTSES *s,FLOAT *result,FLOAT maxval);
VOID yt_figms(YTSES *s,FLOAT count,LONG target);
VOID yt_score(YTSES *s,const CHAR *file);
VOID yt_rndrp(YTSES *s,FLOAT *result,FLOAT *maxval,LONG rolls);
VOID yt_addcr(YTSES *s,FLOAT amount);
VOID yt_gambl(YTSES *s,LONG *denied);
VOID yt_lotto(YTSES *s,CHAR *answer,LONG player,LONG *badin);
VOID yt_prtcr(YTSES *s,LONG collect);
VOID yt_sndtg(YTSES *s);
VOID yt_infos(YTSES *s);
VOID yt_spies(YTSES *s,LONG nspies);

/* YTSECT.C                                                                  */
VOID yt_scan(YTSES *s);

/* YTPORT.C                                                                  */
VOID yt_earthrep(YTSES *s);
VOID yt_owner(YTSES *s);
VOID yt_restock(YTSES *s);
VOID yt_portrep(YTSES *s);

/* ---- The utilities: new game, daily maintenance, port names ------------- */

/* These work on the current directory's data and report through             */
/* s->perform.  They never wait.                                             */

VOID ytinit_new(YTSES *s,VOID (*askname)(CHAR *dst,USHORT size));
VOID ytinit_regen(YTSES *s,const CHAR *who,GBOOL alone);
VOID ytmaint_run(YTSES *s);
VOID ytmaint_delplr(YTSES *s,LONG plr);
VOID ytpname_run(YTSES *s);

VOID yt_portname(YTSES *s,CHAR *dst,USHORT size);
VOID yt_utline(YTSES *s,const CHAR *text);   /* a line of the report         */
VOID yt_utput(YTSES *s,const CHAR *text);    /* the same without line end    */
VOID yt_utseed(YTSES *s);              /* random numbers as at program start */

#endif                                 /* YTGAME_H                           */

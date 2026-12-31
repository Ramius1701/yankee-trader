/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTTEAM.C - Teams.                                                      *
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

/* ---- Team records ------------------------------------------------------- */

VOID
yt_tminf(                              /* show team info                     */
YTSES *s)
{
     LONG teamn;

     get_player(s,s->me);
     s->iscapt = FALSE;
     teamn = (LONG)s->rec.plr.team;
     if (teamn == 0) {
          yt_line(s,Y0205);
          yt_blank(s);
          return;
     }
     yt_ldtem(s,(FLOAT)teamn);
     yt_line(s,Y0206,strs((FLOAT)teamn),s->tmname);
     yt_blank(s);
     if (s->iscapt) {
          yt_line(s,Y0207,strs((FLOAT)teamn));
          yt_blank(s);
          return;
     }
     s->target = s->capt;
     if (s->target > 1 && s->target <= s->plrend) {
          get_player(s,s->target);
          if (s->rec.plr.namlen > 0.0f) {
               ytu_copy(s->tminf_cn,sizeof(s->tminf_cn),recname(s));
          }
          else {
               s->target = 0;
          }
          if (s->rec.plr.team != teamn) {
               s->target = 0;
          }
     }
     if (s->target < 2 || s->target > s->plrend) {
          s->capt = s->me;
          s->iscapt = TRUE;
          get_sector(s,teamn);
          s->rec.sec.tmcapt = (FLOAT)s->me;
          put_sector(s,teamn);
          yt_line(s,Y0208);
          yt_line(s,Y0209);
          yt_blank(s);
          return;
     }
     get_player(s,s->target);
     yt_line(s,Y0210,s->tminf_cn);
     yt_blank(s);
}

LONG
yt_teams(                              /* highest team number: one for each  */
YTSES *s)                              /*     player, 50 at least            */
{
     LONG n;

     n = s->plrend - 1;
     if (n > s->secend - s->plrend) {  /* team n is kept in sector n         */
          n = s->secend - s->plrend;
     }
     if (n < 50) {
          n = 50;
     }
     return n;
}

VOID
yt_ldtem(                              /* load team record                   */
YTSES *s,
FLOAT team)
{
     LONG tsidx;

     s->noteam = TRUE;
     for (tsidx = 1 ; tsidx <= 4 ; tsidx++) {
          s->member[IDX(tsidx)] = 0;
     }
     if (team < 1.0f || team > (FLOAT)yt_teams(s)) {
          return;
     }
     get_sector(s,team);
     if (s->rec.sec.mem1 == 0.0f && s->rec.sec.mem2 == 0.0f
       && s->rec.sec.mem3 == 0.0f && s->rec.sec.mem4 == 0.0f) {
          return;
     }
     s->noteam = FALSE;
     ytu_copy(s->tmname,sizeof(s->tmname),
          lefts(s->rec.sec.name,scint(s->rec.sec.tmnlen)));
     ytu_copy(s->tmpass,sizeof(s->tmpass),rec_pass(s));
     s->capt = (LONG)s->rec.sec.tmcapt;
     if (s->capt == s->me) {
          s->iscapt = TRUE;
     }
     s->member[1] = (LONG)s->rec.sec.mem1;
     s->member[2] = (LONG)s->rec.sec.mem2;
     s->member[3] = (LONG)s->rec.sec.mem3;
     s->member[4] = (LONG)s->rec.sec.mem4;
}

VOID
yt_mates(                              /* check if player is teammate        */
YTSES *s,
FLOAT other)
{
     LONG mytem;

     s->tmate = FALSE;
     if (other < 2.0f || other > s->plrend || s->me < 2
       || s->me > s->plrend) {
          return;
     }
     if (other == s->me) {
          s->tmate = TRUE;
          return;
     }
     get_player(s,s->me);
     mytem = (LONG)s->rec.plr.team;
     if (mytem == 0) {
          return;
     }
     get_player(s,other);
     if (s->rec.plr.team == mytem) {
          s->tmate = TRUE;
     }
}

VOID
yt_tmnot(                              /* notify team of join/quit/bad       */
                                       /*     password                       */
YTSES *s,
const CHAR *passwd,
LONG event,
FLOAT team)
{
     LONG i;

     if (event == 2) {
          yt_fmt(s,s->tmnot_text,sizeof(s->tmnot_text),Y0211,s->alias,
               yt_date(s),yt_time(s));
     }
     if (event == 1) {
          yt_fmt(s,s->tmnot_text,sizeof(s->tmnot_text),Y0212,s->alias,
               yt_date(s),yt_time(s));
     }
     if (event == 0) {
          yt_fmt(s,s->tmnot_text,sizeof(s->tmnot_text),Y0213,s->alias,passwd);
     }
     yt_ldtem(s,team);
     for (i = 1 ; i <= 4 ; i++) {
          if (s->member[IDX(i)] != 0 && s->member[IDX(i)] != s->me) {
               msg_add(s,s->member[IDX(i)],-2,s->tmnot_text);
          }
     }
}

/* ---- Teams -------------------------------------------------------------- */

SHORT
st_tea_ask(                            /* YT.BAS 1618                        */
YTSES *s)
{
     s->fg = 6;
     yt_blank(s);
     yt_tminf(s);
     s->lncnt = 0;
     yt_getme(s);
     yt_para(s,Y0603);
     get_player(s,s->me);
     if (s->team == 0) {
          yt_say(s,Y0604);
          yt_say(s,Y0605);
     }
     if (s->team != 0) {
          yt_say(s,Y0606);
          yt_say(s,Y0607);
          yt_say(s,Y0608);
          if (s->iscapt) {
               yt_say(s,Y0609);
               yt_say(s,Y0610);
               yt_say(s,Y0611);
          }
     }
     s->flag = 0;
     s->fg = 6;
     yt_blank(s);
     yt_prompt(s,Y0612,s->tleft);
     return yt_ask(s,S_TEA_CMD);
}

SHORT
st_tea_cmd(                            /* line typed: YT.BAS 1654            */
YTSES *s)
{
     LONG got;
     LONG mate;

     s->num = dtos(ytu_val(s->io));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if ((s->num > 3.0f && s->team == 0) || (s->num > 6.0f && !s->iscapt)
       || (s->num > 1.0f && s->num < 4.0f && s->team != 0) || s->num < 1.0f
       || s->num > 10.0f) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0613));
          yt_warns(s,s->io);
          return go(s,S_TEA_ASK);
     }
     if (strcmp(s->io,"1") == 0) {
          return go(s,S_SEC_ENTER);
     }
     if (strcmp(s->io,"2") == 0) {
          yt_warn(s,Y0614);
          for (s->j = 1 ; s->j <= yt_teams(s) ; s->j++) {
               yt_ldtem(s,(FLOAT)s->j);
               if (s->noteam) {
                    s->team = s->j;
                    break;
               }
          }
          if (s->team == 0) {
               yt_warn(s,Y0744);
               return go(s,S_TEA_ASK);
          }
          s->ret_tmname = S_TEA_NAMED;
          return go(s,S_TNM_ASK);
     }
     if (strcmp(s->io,"3") == 0) {
          yt_blank(s);
          for (s->j = 1 ; s->j <= yt_teams(s) ; s->j++) {
               yt_ldtem(s,(FLOAT)s->j);
               if (!s->noteam) {
                    yt_say(s,Y0615,strs((FLOAT)s->j),s->tmname);
               }
          }
          yt_blank(s);
          yt_prompt(s,Y0616);
          return yt_ask(s,S_TEA_JOIN);
     }
     if (strcmp(s->io,"4") == 0) {
          return yt_askyn(s,S_TEA_QUIT,Y0617);
     }
     if (strcmp(s->io,"5") == 0) {
          ytu_copy(s->io,sizeof(s->io),
               yt_msg(s,Y0782));
          yt_paras(s,s->io);
          got = 0;
          for (mate = 2 ; mate <= s->plrend ; mate++) {
               get_player(s,mate);
               if (s->rec.plr.team == s->team && mate != s->me) {
                    yt_para(s,Y0618);
                    yt_say(s,Y0619);
                    ytu_copy(s->io,sizeof(s->io),
                         yt_join("%s%s",s->rec.plr.name,
                         strs(s->rec.plr.sector)));
                    yt_says(s,s->io);
                    got = 1;
                    s->flag = 1;
                    for (s->j = 1 ; s->j <= s->secend - s->plrend ; s->j++) {
                         get_sector(s,s->j);
                         if (s->rec.sec.figs > 0.0f
                           && s->rec.sec.figown == mate) {
                              if (s->flag != 0) {
                                   yt_put(s,Y0620);
                              }
                              s->flag = 0;
                              yt_puts(s,strs((FLOAT)s->j));
                         }
                    }
                    if (s->flag == 0) {
                         yt_blank(s);
                    }
                    s->flag = 1;
                    for (s->j = 1 ; s->j <= s->secend - s->plrend ; s->j++) {
                         get_sector(s,s->j);
                         if (s->rec.sec.planet > 0.0f) {
                              get_planet(s,s->rec.sec.planet);
                              if (s->rec.pln.owner == mate) {
                                   if (s->flag != 0) {
                                        yt_put(s,Y0621);
                                   }
                                   s->flag = 0;
                                   yt_puts(s,strs((FLOAT)s->j));
                              }
                         }
                    }
                    if (s->flag == 0) {
                         yt_blank(s);
                    }
               }
          }
          if (got == 0) {
               ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0622));
               yt_says(s,s->io);
          }
          return go(s,S_TEA_ASK);
     }
     if (strcmp(s->io,"6") == 0) {
          yt_getme(s);
          get_record(s,s->secrec);
          s->dfigs = s->rec.sec.figs;
          if (s->dfigs == 0.0) {
               ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0623));
               yt_warns(s,s->io);
               return go(s,S_TEA_ASK);
          }
          return go(s,S_TFR_ASK);
     }
     if (strcmp(s->io,"7") == 0) {
          yt_getme(s);
          yt_ldtem(s,(FLOAT)s->team);
          s->j = 1;
          return go(s,S_BAN_LOOP);
     }
     return go(s,S_BAN_OUT);
}

SHORT
st_tea_named(                          /* YT.BAS 1672                        */
YTSES *s)
{
     get_player(s,s->me);
     s->rec.plr.team = (FLOAT)s->team;
     put_player(s,s->me);
     get_sector(s,s->team);
     s->rec.sec.tmcapt = (FLOAT)s->me;
     s->rec.sec.mem1 = (FLOAT)s->me;
     s->rec.sec.mem2 = 0.0f;
     s->rec.sec.mem3 = 0.0f;
     s->rec.sec.mem4 = 0.0f;
     put_sector(s,s->team);
     s->ret_tmpass = S_TEA_MADE;
     return go(s,S_TPW_ASK);
}

SHORT
st_tea_join(                           /* number typed: YT.BAS 1702          */
YTSES *s)
{
     s->tempc = dtos(dint(ytu_val(s->io)));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (s->tempc < 1.0f) {
          return go(s,S_TEA_ASK);
     }
     yt_ldtem(s,s->tempc);
     if (s->noteam) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0624));
          yt_warns(s,s->io);
          return go(s,S_TEA_ASK);
     }
     if (s->member[1] > 0 && s->member[2] > 0 && s->member[3] > 0
       && s->member[4] > 0) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0625));
          yt_warns(s,s->io);
          return go(s,S_TEA_ASK);
     }
     get_sector(s,s->tempc);
     yt_say(s,Y0626,strs(s->tempc),s->tmname);
     yt_prompt(s,Y0627);
     return yt_ask(s,S_TEA_PASS);
}

SHORT
st_tea_quit(                           /* answer: YT.BAS 1752                */
YTSES *s)
{
     LONG qteam;

     if (strcmp(s->io,"Y") == 0) {
          get_player(s,s->me);
          qteam = (LONG)s->rec.plr.team;
          s->rec.plr.team = 0.0f;
          put_player(s,s->me);
          get_sector(s,qteam);
          yt_ldtem(s,(FLOAT)qteam);
          if (s->me == s->member[1]) {
               s->rec.sec.mem1 = 0.0f;
          }
          if (s->me == s->member[2]) {
               s->rec.sec.mem2 = 0.0f;
          }
          if (s->me == s->member[3]) {
               s->rec.sec.mem3 = 0.0f;
          }
          if (s->me == s->member[4]) {
               s->rec.sec.mem4 = 0.0f;
          }
          put_sector(s,qteam);
          yt_ldtem(s,(FLOAT)qteam);
          if (s->noteam) {
               get_sector(s,qteam);
               s->rec.sec.tmcapt = 0.0f;
               rec_setpass(s,"");
               s->rec.sec.mem1 = 0.0f;
               s->rec.sec.mem2 = 0.0f;
               s->rec.sec.mem3 = 0.0f;
               s->rec.sec.mem4 = 0.0f;
               put_sector(s,qteam);
          }
          s->fg = 6;
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0628));
          yt_paras(s,s->io);
          yt_tmnot(s,s->io,2,(FLOAT)qteam);
          s->team = 0;
     }
     return go(s,S_TEA_ASK);
}

SHORT
st_tfr_ask(                            /* YT.BAS 1838                        */
YTSES *s)
{
     yt_para(s,Y0629,strd(s->figs));
     yt_para(s,Y0630,strd(s->dfigs));
     yt_prompt(s,Y0631);
     return yt_ask(s,S_TFR_FIGS);
}

SHORT
st_ban_loop(                           /* YT.BAS 1866                        */
YTSES *s)
{
     if (s->j > 4) {
          return go(s,S_BAN_NONE);
     }
     if (s->member[IDX(s->j)] > 0 && s->member[IDX(s->j)] != s->me) {
          get_player(s,s->member[IDX(s->j)]);
          return yt_askyn(s,S_BAN_YN,Y0632,recname(s));
     }
     return go(s,S_BAN_NEXT);
}

SHORT
st_ban_none(                           /* YT.BAS 1866                        */
YTSES *s)
{
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0633));
     yt_says(s,s->io);
     return go(s,S_TEA_ASK);
}

SHORT
st_ban_yn(                             /* answer: YT.BAS 1870                */
YTSES *s)
{
     if (strcmp(s->io,"Y") == 0) {
          return go(s,S_BAN_DO);
     }
     return go(s,S_BAN_NEXT);
}

SHORT
st_ban_next(                           /* YT.BAS 1866                        */
YTSES *s)
{
     s->j++;
     return go(s,S_BAN_LOOP);
}

SHORT
st_ban_out(                            /* YT.BAS 1863                        */
YTSES *s)
{
     if (strcmp(s->io,"8") == 0) {
          s->ret_tmpass = S_BAN_SAVE;
          return go(s,S_TPW_ASK);
     }
     return go(s,S_BAN_SAVE);
}

SHORT
st_tea_made(                           /* YT.BAS 1683                        */
YTSES *s)
{
     s->fg = 3;
     yt_news(s,Y0634,s->alias,strs((FLOAT)s->team),s->newtm);
     yt_fmt(s,s->io,sizeof(s->io),Y0635,strs((FLOAT)s->team),s->newtm);
     yt_warns(s,s->io);
     return go(s,S_TEA_ASK);
}

SHORT
st_tea_pass(                           /* line typed: YT.BAS 1721            */
YTSES *s)
{
     if (strcmp(s->io,s->tmpass) != 0) {
          yt_tmnot(s,s->io,0,s->tempc);
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0636));
          yt_warns(s,s->io);
          return go(s,S_TEA_ASK);
     }
     get_player(s,s->me);
     s->rec.plr.team = s->tempc;
     put_player(s,s->me);
     for (s->j = 1 ; s->j <= 4 ; s->j++) {
          if (s->member[IDX(s->j)] == 0) {
               s->member[IDX(s->j)] = s->me;
               break;
          }
     }
     get_sector(s,s->tempc);
     s->rec.sec.mem1 = (FLOAT)s->member[1];
     s->rec.sec.mem2 = (FLOAT)s->member[2];
     s->rec.sec.mem3 = (FLOAT)s->member[3];
     s->rec.sec.mem4 = (FLOAT)s->member[4];
     put_sector(s,s->tempc);
     s->team = (LONG)s->tempc;
     yt_news(s,Y0637,s->alias,strs(s->tempc));
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0638));
     yt_warns(s,s->io);
     yt_tmnot(s,s->io,1,s->tempc);
     return go(s,S_TEA_ASK);
}

SHORT
st_tfr_figs(                           /* number typed: YT.BAS 1845          */
YTSES *s)
{
     FLOAT xfr;

     xfr = dtos(ytu_val(s->io));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (xfr < 1.0f) {
          return go(s,S_TEA_ASK);
     }
     if (xfr > s->figs) {
          yt_warn(s,Y0364,strd(s->figs));
          return go(s,S_TFR_ASK);
     }
     get_record(s,s->secrec);
     s->rec.sec.figs = dtos(xfr + s->dfigs);
     put_record(s,s->secrec);
     yt_getme(s);
     s->rec.plr.figs = dtos(s->figs - xfr);
     put_player(s,s->me);
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0639));
     yt_warns(s,s->io);
     return go(s,S_TEA_ASK);
}

SHORT
st_ban_do(                             /* YT.BAS 1877                        */
YTSES *s)
{
     get_player(s,s->member[IDX(s->j)]);
     s->rec.plr.team = 0.0f;
     put_player(s,s->member[IDX(s->j)]);
     s->member[IDX(s->j)] = 0;
     get_sector(s,s->team);
     s->rec.sec.mem1 = (FLOAT)s->member[1];
     s->rec.sec.mem2 = (FLOAT)s->member[2];
     s->rec.sec.mem3 = (FLOAT)s->member[3];
     s->rec.sec.mem4 = (FLOAT)s->member[4];
     put_sector(s,s->team);
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0783));
     yt_warns(s,s->io);
     return go(s,S_BAN_OUT);
}

SHORT
st_ban_save(                           /* YT.BAS 1891                        */
YTSES *s)
{
     if (strcmp(s->io,"9") == 0) {
          s->ret_tmname = S_TEA_ASK;
          return go(s,S_TNM_ASK);
     }
     return go(s,S_TEA_ASK);
}

SHORT
st_tnm_ask(                            /* YT.BAS 1911                        */
YTSES *s)
{
     yt_blank(s);
     yt_prompt(s,Y0640);
     return yt_ask(s,S_TNM_NAME);
}

SHORT
st_tnm_name(                           /* line typed: YT.BAS 1915            */
YTSES *s)
{
     if (ytu_len(s->io) < 3) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0641));
          yt_warns(s,s->io);
          return go(s,S_TEA_ASK);
     }
     ytu_trims(s->io);
     ytu_copy(s->io,sizeof(s->io),lefts(s->io,41));
     ytu_copy(s->newtm,sizeof(s->newtm),s->io);
     get_sector(s,s->team);
     rec_setname(s,s->io);
     s->rec.sec.tmnlen = (FLOAT)ytu_len(s->io);
     put_sector(s,s->team);
     return go(s,s->ret_tmname);
}

SHORT
st_tpw_ask(                            /* YT.BAS 1929                        */
YTSES *s)
{
     yt_blank(s);
     yt_prompt(s,Y0642);
     return yt_ask(s,S_TPW_WORD);
}

SHORT
st_tpw_word(                           /* line typed: YT.BAS 1933            */
YTSES *s)
{
     if (ytu_len(s->io) != 4) {
          yt_warn(s,Y0643);
          return go(s,S_TPW_ASK);
     }
     ytu_copy(s->tmpass,sizeof(s->tmpass),s->io);
     yt_fmt(s,s->io,sizeof(s->io),Y0644,s->tmpass);
     yt_warns(s,s->io);
     get_sector(s,s->team);
     rec_setpass(s,s->tmpass);
     put_sector(s,s->team);
     return go(s,s->ret_tmpass);
}

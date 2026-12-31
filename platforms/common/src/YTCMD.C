/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTCMD.C - Logon, main commands, radio messages, daily news.            *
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

/* ---- Log on, main command prompt, moving, leaving ----------------------- */

VOID
yt_chkturn(                            /* any turns left?                    */
YTSES *s)
{
     yt_getme(s);
     s->flag = 0;
     if (s->turns > 0.0f) {
          return;
     }
     s->flag = 1;
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0760));
     yt_warns(s,s->io);
}

VOID
yt_getme(                              /* player record to the session       */
YTSES *s)
{
     get_player(s,s->me);
     s->cursec = (LONG)s->rec.plr.sector;
     s->figs = s->rec.plr.figs;
     s->secrec = s->cursec + s->plrend;
     s->turns = s->rec.plr.turns;
     s->credits = s->rec.plr.credits;
     s->scanner = s->rec.plr.scanner;
     s->missiles = s->rec.plr.missiles;
     s->mines = s->rec.plr.mines;
     s->team = (LONG)s->rec.plr.team;
     s->hold[0] = s->rec.plr.holds;
     s->hold[1] = s->rec.plr.ore;
     s->hold[2] = s->rec.plr.org;
     s->hold[3] = s->rec.plr.equ;
     s->hold[4] = s->figs;
     s->hold[5] = s->missiles;
     s->hold[6] = s->mines;
     s->hold[7] = s->credits;
     s->bolts = s->rec.plr.bolts;
     s->worth = s->rec.plr.worth;
     s->ports = (LONG)s->rec.plr.ports;
     s->forces = s->rec.plr.forces;
     s->cloak = s->rec.plr.cloak;
     if (!s->nocloak) {
          s->shpclk[IDX(s->me)] = s->cloak;
     }
     s->shields = s->rec.plr.shields;
}

SHORT
st_bye_score(                          /* YT.BAS 58                          */
YTSES *s)
{
     s->fg = 1;
     yt_infos(s);
     yt_blank(s);
     yt_prompt(s,Y0288);
     yt_score(s,s->scrfil);
     yt_blank(s);
     s->nstop = 1;
     ytu_copy(s->shfile,sizeof(s->shfile),s->scrfil);
     s->ret_showf = S_BYE_END;
     return go(s,S_FIL_START);
}

SHORT
st_bye_end(                            /* YT.BAS 68                          */
YTSES *s)
{
     yt_say(s,Y0290,s->bbsnam);
     return yt_exit(s);
}

SHORT
st_log_open(                           /* YT.BAS 111                         */
YTSES *s)
{
     LONG argi2;

     argi2 = 0;
     yt_pathf(s,1,2,&argi2);
     if (s->ansi) {
          yt_ansopen(s);
     }
     yt_status(s);
     ytu_copy(s->shfile,sizeof(s->shfile),"YTOPEN.Asc");
     s->ret_showf = S_LOG_OPEND;
     return go(s,S_FIL_START);
}

SHORT
st_log_opend(                          /* YT.BAS 116                         */
YTSES *s)
{
     return go(s,s->ret_open);
}

SHORT
st_start(                              /* YT.BAS 118                         */
YTSES *s)
{
     s->nstop = 1;
     yt_opndb(s);
     s->fg = 6;
     yt_blank(s);
     yt_title(s,s->versn);
     s->ret_open = S_LOG_INIT;
     return go(s,S_LOG_OPEN);
}

SHORT
st_log_init(                           /* YT.BAS 124                         */
YTSES *s)
{
     s->fg = 5;
     yt_para(s,Y0291);
     yt_daynm(s,&s->day,s->year);
     s->today = (LONG)s->day;
     yt_lckot(s);
     if (s->exiting) {
          return yt_exit(s);
     }
     yt_para(s,Y0292,s->first);
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0761));
     yt_says(s,s->io);
     s->ret_alias = S_LOG_FIND;
     return go(s,S_ALI_START);
}

SHORT
st_log_find(                           /* YT.BAS 135                         */
YTSES *s)
{
     ytu_copy(s->alias,sizeof(s->alias),yt_join("%s %s",s->first,s->last));
     for (s->i = 2 ; s->i <= s->plrend ; s->i++) {
          get_player(s,s->i);
          if (strcmp(recname(s),s->alias) == 0) {
               s->me = s->i;
               s->fg = 2;
               yt_blank(s);
               yt_daily(s,s->today);
               if (s->exiting) {
                    return yt_exit(s);
               }
               return go(s,S_LOG_READY);
          }
     }
     s->fg = 5;
     yt_para(s,Y0293);
     for (s->me = 2 ; s->me <= s->plrend ; s->me++) {
          get_player(s,s->me);
          if (s->rec.plr.namlen < 1.0f) {
               return go(s,S_LOG_NEW);
          }
     }
     if (s->grow != NULL && s->grow(s)) {
          return go(s,S_LOG_NEW);      /* me is the first of the new ones    */
     }
     yt_warn(s,Y0294);
     yt_news(s,Y0295,yt_date(s),s->alias);
     return yt_exit(s);
}

SHORT
st_log_new(                            /* YT.BAS 159                         */
YTSES *s)
{
     get_config(s);
     yt_para(s,Y0296,strs(s->rec.cfg.deldays));
     yt_say(s,Y0297);
     yt_blank(s);
     yt_newsh(s,s->today,s->me);
     get_player(s,s->me);
     rec_setname(s,s->alias);
     s->rec.plr.namlen = (FLOAT)ytu_len(s->alias);
     s->rec.plr.team = 0.0f;
     put_player(s,s->me);
     yt_news(s,Y0298,yt_date(s),s->alias);
     s->ret_instr = S_LOG_READY;
     return go(s,S_INS_ASK);
}

SHORT
st_log_dead(                           /* YT.BAS 174                         */
YTSES *s)
{
     s->fg = 3;
     yt_warn(s,Y0299);
     get_player(s,s->me);
     s->target = s->me;
     yt_sound(s,3);
     yt_shpdn(s,s->target,s->me);
     yt_pause(s,5.0f);
     return go(s,S_BYE_SCORE);
}

SHORT
st_log_ready(                          /* YT.BAS 183                         */
YTSES *s)
{
     yt_getme(s);
     if (s->cursec < 1) {
          s->rec.plr.sector = 1.0f;
          put_player(s,s->me);
     }
     yt_getme(s);
     if (s->hold[0] > s->maxhld) {
          s->rec.plr.ore = 0.0f;
          s->rec.plr.org = 0.0f;
          s->rec.plr.equ = (FLOAT)s->maxhld;
          s->rec.plr.holds = (FLOAT)s->maxhld;
          put_player(s,s->me);
     }
     yt_status(s);
     yt_infos(s);
     yt_blank(s);
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0300));
     yt_prompts(s,s->io);
     return yt_ask(s,S_LOG_KEY);
}

SHORT
st_log_key(                            /* pause over: YT.BAS 202             */
YTSES *s)
{
     yt_blank(s);
     s->radio_player = s->me;
     s->radio_log = 0;
     s->ret_radio = S_LOG_MSGS;
     return go(s,S_RAD_READ);
}

SHORT
st_log_msgs(                           /* YT.BAS 204                         */
YTSES *s)
{
     return go(s,S_SEC_ENTER);
}

SHORT
st_qui_ask(                            /* YT.BAS 396                         */
YTSES *s)
{
     s->fg = 7;
     yt_say(s,Y0301);
     return yt_askyn(s,S_QUI_YN,Y0302);
}

SHORT
st_qui_yn(                             /* answer: YT.BAS 401                 */
YTSES *s)
{
     if (strcmp(s->io,"Y") == 0) {
          return go(s,S_BYE_SCORE);
     }
     return go(s,s->ret_quit);
}

SHORT
st_cmd_ask(                            /* YT.BAS 479                         */
YTSES *s)
{
     s->lncnt = 0;
     yt_getme(s);
     s->fg = 2;
     yt_blank(s);
     s->flag = 0;
     yt_prompt(s,Y0303,s->tleft);
     return yt_ask(s,S_CMD_CMD);
}

SHORT
st_cmd_cmd(                            /* line typed: YT.BAS 486             */
YTSES *s)
{
     if (strcmp(s->io,"X") == 0) {
          yt_sndtg(s);
          return go(s,S_SEC_SHOW);
     }
     if (strcmp(s->io,"S") == 0) {
          s->flag = 1;
          yt_scan(s);
          return go(s,S_SEC_SHOW);
     }
     if (s->io[0] == '\0') {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0304));
          yt_paras(s,s->io);
          return go(s,S_SEC_SHOW);
     }
     ytu_copy(s->io,sizeof(s->io),lefts(s->io,1));
     switch ((SHORT)ytu_instr(1,"W!+ABCFLMPQTD$GN",s->io)) {
     case 1:
          return go(s,S_WRP_ASK);
     case 2:
          return go(s,S_WPN_MISSL);
     case 3:
          return go(s,S_WPN_PLASM);
     case 4:
          return go(s,S_SHP_START);
     case 5:
          return go(s,S_BUY_ASK);
     case 6:
          return go(s,S_COM_START);
     case 7:
          return go(s,S_DEF_ASK);
     case 8:
          return go(s,S_LND_START);
     case 9:
          return go(s,S_MOV_SHOW);
     case 10:
          return go(s,S_DOC_START);
     case 11:
          return go(s,S_CMD_QUIT);
     case 12:
          return go(s,S_TEA_ASK);
     case 13:
          return go(s,S_MIN_CMD);
     case 14:
          return go(s,S_PRT_COLL);
     case 15:
          return go(s,S_GEN_ASK);
     case 16:
          return go(s,S_PRT_NAME);
     }
     if (strcmp(s->io,"V") == 0) {
          yt_title(s,s->versn);
          return go(s,S_CMD_ASK);
     }
     if (strcmp(s->io,"I") == 0) {
          yt_infos(s);
          return go(s,S_CMD_ASK);
     }
     if (strcmp(s->io,"Z") == 0) {
          yt_say(s,Y0305);
          s->ret_instr = S_CMD_ASK;
          return go(s,S_INS_ASK);
     }
     if (strcmp(s->io,"?") != 0) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0762));
          yt_warns(s,s->io);
          return go(s,S_CMD_ASK);
     }
     s->fg = 6;
     yt_para(s,Y0306);
     yt_blank(s);
     yt_pad(s,40,Y0307);
     yt_line(s,Y0308);
     yt_pad(s,40,Y0309);
     yt_line(s,Y0310);
     yt_pad(s,40,Y0311);
     yt_line(s,Y0312);
     yt_pad(s,40,Y0313);
     yt_line(s,Y0314);
     yt_pad(s,40,Y0315);
     yt_line(s,Y0316);
     yt_pad(s,40,Y0317);
     yt_line(s,Y0318);
     yt_pad(s,40,Y0319);
     yt_line(s,Y0320);
     yt_pad(s,40,Y0321);
     yt_line(s,Y0322);
     yt_pad(s,40,Y0323);
     yt_line(s,Y0324);
     yt_pad(s,40,Y0325);
     yt_line(s,Y0326);
     yt_pad(s,40,Y0327);
     yt_line(s,Y0328);
     yt_para(s,Y0329);
     yt_say(s,Y0330);
     yt_say(s,Y0331);
     yt_say(s,Y0332);
     yt_say(s,Y0333);
     yt_say(s,Y0334);
     ytu_copy(s->io,sizeof(s->io),
          yt_msg(s,Y0763));
     yt_says(s,s->io);
     return go(s,S_CMD_ASK);
}

SHORT
st_cmd_quit(                           /* YT.BAS 563                         */
YTSES *s)
{
     s->ret_quit = S_CMD_ASK;
     return go(s,S_QUI_ASK);
}

SHORT
st_mov_show(                           /* YT.BAS 565                         */
YTSES *s)
{
     yt_chkturn(s);
     if (s->flag != 0) {
          return go(s,S_CMD_ASK);
     }
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0335));
     for (s->i = 1 ; s->i <= 6 ; s->i++) {
          if (s->warp[IDX(s->i)] != 0) {
               ytu_cat(s->io,sizeof(s->io),
                    yt_join(",%s",strs((FLOAT)s->warp[IDX(s->i)])));
          }
     }
     yt_paras(s,s->io);
     yt_blank(s);
     return go(s,S_MOV_ASK);
}

SHORT
st_mov_ask(                            /* YT.BAS 573                         */
YTSES *s)
{
     yt_prompt(s,Y0336);
     return yt_ask(s,S_MOV_SECT);
}

SHORT
st_mov_sect(                           /* number typed: YT.BAS 575           */
YTSES *s)
{
     if (strcmp(s->io,"M") == 0) {
          return go(s,S_MOV_ASK);
     }
     s->movto = dtos(ytu_val(s->io));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (s->movto < 1.0f || s->movto > s->secend - s->plrend) {
          return go(s,S_CMD_ASK);
     }
     if (s->movto == s->cursec) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0337));
          yt_warns(s,s->io);
          return go(s,S_CMD_ASK);
     }
     for (s->i = 1 ; s->i <= 6 ; s->i++) {
          if (s->warp[IDX(s->i)] == s->movto) {
               return go(s,S_MOV_WARN);
          }
     }
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0764));
     yt_warns(s,s->io);
     return go(s,S_CMD_ASK);
}

SHORT
st_mov_warn(                           /* YT.BAS 590                         */
YTSES *s)
{
     yt_blank(s);
     if (s->scanner != 0.0f) {
          yt_scwrn(s,s->movto,&s->flag);
     }
     if (s->flag != 0) {
          yt_blank(s);
          s->kbuff[0] = '\0';
          return yt_askyn(s,S_MOV_YN,Y0338,strs(s->movto));
     }
     return go(s,S_MOV_CHECK);
}

SHORT
st_mov_yn(                             /* answer: YT.BAS 596                 */
YTSES *s)
{
     if (strcmp(s->io,"Y") != 0) {
          return go(s,S_CMD_ASK);
     }
     return go(s,S_MOV_CHECK);
}

SHORT
st_mov_check(                          /* YT.BAS 592                         */
YTSES *s)
{
     s->ret_usetn = S_MOV_GO;
     return go(s,S_USE_TURN);
}

SHORT
st_mov_go(                             /* YT.BAS 599                         */
YTSES *s)
{
     s->mindrp = 0;
     get_player(s,s->me);
     s->rec.plr.sector = s->movto;
     put_player(s,s->me);
     s->shpsec[IDX(s->me)] = (LONG)s->movto;
     return go(s,S_SEC_ENTER);
}

SHORT
st_use_turn(                           /* YT.BAS 3125                        */
YTSES *s)
{
     yt_spies(s,s->spies);
     yt_getme(s);
     s->turns = ssub(s->turns,1.0f);
     s->rec.plr.turns = s->turns;
     if (sdiv(s->turns,25.0f) == sint(sdiv(s->turns,25.0f)) && !s->nocloak) {
          s->cloak = ssub(s->cloak,0.01f);
          if (s->cloak < 0.0f) {
               s->cloak = 0.0f;
          }
          s->rec.plr.cloak = s->cloak;
          s->shpclk[IDX(s->me)] = s->cloak;
          s->savclr = s->fg;
          s->fg = 7;
          s->hi = 1;
          yt_prompt(s,Y0339,strs(sint(smul(s->cloak,100.0f))));
          s->fg = s->savclr;
          if (s->cloak == 0.0f) {
               yt_alert(s,Y0340);
          }
          else {
               yt_blank(s);
          }
          yt_blank(s);
     }
     put_player(s,s->me);
     if (s->turns < 51.0f) {
          s->fg = 3;
          s->hi = 1;
          s->blink = 1;
     }
     yt_fmt(s,s->io,sizeof(s->io),Y0341,strs(s->turns));
     yt_says(s,s->io);
     if (rnd(s) > 0.99f) {
          yt_xanat(s);
          if (s->killed) {
               return go(s,S_LOG_DEAD);
          }
          get_player(s,s->me);
     }
     return go(s,s->ret_usetn);
}

SHORT
st_ali_start(                          /* YT.BAS 3454                        */
YTSES *s)
{
     LONG akafnd;

     name_find(s,s->first,s->last,&akafnd);
     if (akafnd != 0) {
          return go(s,s->ret_alias);
     }
     return go(s,S_ALI_ASK);
}

SHORT
st_ali_ask(                            /* YT.BAS 3457                        */
YTSES *s)
{
     s->fg = 2;
     yt_para(s,Y0342);
     yt_para(s,Y0343);
     yt_para(s,Y0344);
     yt_prompt(s,Y0345);
     return yt_ask(s,S_ALI_NAME);
}

SHORT
st_ali_name(                           /* line typed: YT.BAS 3467            */
YTSES *s)
{
     LONG akafnd;
     LONG lastn;
     CHAR afull[LINSIZ];
     CHAR inbuf[LINSIZ];

     ytu_copy(inbuf,sizeof(inbuf),s->io);
     if (inbuf[0] == '\0') {
          ytu_copy(inbuf,sizeof(inbuf),yt_join("%s %s",s->first,s->last));
     }
     lastn = ytu_len(inbuf);
     for (s->j = 1 ; s->j <= lastn ; s->j++) {
          if (strcmp(mids(inbuf,(SHORT)s->j,1),",") == 0) {
               inbuf[IDX(s->j - 1)] = ' ';
          }
          if (strcmp(mids(inbuf,(SHORT)s->j,1),"\"") == 0) {
               inbuf[IDX(s->j - 1)] = ' ';
          }
     }
     ytu_trims(inbuf);
     if (inbuf[0] == '\0') {
          return go(s,S_ALI_ASK);
     }
     if (ytu_instr(1,inbuf,"Sysop") != 0 || ytu_instr(1,inbuf,"Xannor") != 0
       || ytu_instr(1,inbuf,"Mercenaries") != 0) {
          yt_say(s,Y0346);
          return go(s,S_ALI_ASK);
     }
     ytu_copy(inbuf,sizeof(inbuf),lefts(inbuf,40));
     ytu_cat(inbuf,sizeof(inbuf)," ");
     ytu_copy(s->afirst,sizeof(s->afirst),
          lefts(inbuf,(ytu_instr(1,inbuf," ") - 1)));
     ytu_copy(s->alast,sizeof(s->alast),
          yt_rights(inbuf,(ytu_len(inbuf) - ytu_len(s->afirst) - 1)));
     ytu_trims(s->alast);
     ytu_copy(afull,sizeof(afull),yt_join("%s %s",s->afirst,s->alast));
     ytu_copy(afull,sizeof(afull),lefts(afull,40));
     name_used(s,afull,&akafnd);
     if (akafnd == 1) {
          yt_say(s,Y0347,s->first);
          return go(s,S_ALI_ASK);
     }
     s->fg = 3;
     yt_blank(s);
     s->hi = 1;
     yt_say(s,Y0348,s->first,s->last,afull);
     yt_blank(s);
     s->fg = 6;
     yt_prompt(s,Y0349);
     return yt_ask(s,S_ALI_YN);
}

SHORT
st_ali_yn(                             /* line typed: YT.BAS 3503            */
YTSES *s)
{
     if (strcmp(s->io,"Y") != 0) {
          return go(s,S_ALI_ASK);
     }
     name_add(s,s->first,s->last,s->afirst,s->alast);
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0765));
     yt_warns(s,s->io);
     yt_blank(s);
     ytu_copy(s->first,sizeof(s->first),s->afirst);
     ytu_copy(s->last,sizeof(s->last),s->alast);
     return go(s,s->ret_alias);
}

/* ---- Radio, instructions, text files, Genesis --------------------------- */

VOID
yt_shospy(                             /* spies at work                      */
YTSES *s)
{
     if (s->spies == 0) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0702));
          yt_warns(s,s->io);
          return;
     }
     yt_blank(s);
     for (s->j = 1 ; s->j <= s->spies ; s->j++) {
          s->hi = 1;
          yt_fmt(s,s->io,sizeof(s->io),Y0703,strs((FLOAT)s->j),
               strs(s->spy[IDX(s->j)][0]));
          yt_says(s,s->io);
     }
}

SHORT
st_gen_ask(                            /* YT.BAS 815                         */
YTSES *s)
{
     yt_getme(s);
     yt_para(s,Y0704);
     yt_say(s,Y0705);
     yt_blank(s);
     return yt_askyn(s,S_GEN_YN,Y0706,s->alias);
}

SHORT
st_gen_yn(                             /* answer: YT.BAS 823                 */
YTSES *s)
{
     if (s->genprt > 300) {
          yt_warn(s,Y0707);
          ytu_copy(s->io,sizeof(s->io),"N");
     }
     if (strcmp(s->io,"Y") == 0) {
          if (s->ports < s->genprt) {
               yt_para(s,Y0708,strs((FLOAT)s->genprt));
               yt_fmt(s,s->io,sizeof(s->io),Y0709,
                    strs((FLOAT)(s->genprt - s->ports)));
               yt_says(s,s->io);
               return go(s,S_CMD_ASK);
          }
          else {
               yt_blank(s);
               s->hi = 1;
               yt_say(s,Y0710);
               s->hi = 1;
               yt_say(s,Y0711);
               yt_genesis(s);
               return yt_exit(s);
          }
     }
     else {
          ytu_copy(s->io,sizeof(s->io),
               yt_msg(s,Y0766));
          yt_paras(s,s->io);
          return go(s,S_CMD_ASK);
     }
}

SHORT
st_ins_ask(                            /* YT.BAS 978                         */
YTSES *s)
{
     return yt_askyn(s,S_INS_YN,Y0712);
}

SHORT
st_ins_yn(                             /* answer: YT.BAS 980                 */
YTSES *s)
{
     if (strcmp(s->io,"Y") != 0) {
          return go(s,s->ret_instr);
     }
     ytu_copy(s->shfile,sizeof(s->shfile),"ytinstr.doc");
     s->ret_showf = S_INS_END;
     return go(s,S_FIL_START);
}

SHORT
st_ins_end(                            /* YT.BAS 983                         */
YTSES *s)
{
     return go(s,s->ret_instr);
}

SHORT
st_msg_ask(                            /* YT.BAS 2765                        */
YTSES *s)
{
     yt_para(s,Y0713);
     yt_blank(s);
     yt_prompt(s,Y0714);
     return yt_ask(s,S_MSG_WHO);
}

SHORT
st_msg_who(                            /* line typed: YT.BAS 2772            */
YTSES *s)
{
     if (s->io[0] == '\0') {
          return go(s,S_COM_ASK);
     }
     ytu_trims(s->io);
     s->nrcpt = 1;
     if (strcmp(s->io,"Team") == 0) {
          yt_getme(s);
          if (s->team == 0) {
               ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0715));
               yt_warns(s,s->io);
               return go(s,S_COM_ASK);
          }
          yt_ldtem(s,(FLOAT)s->team);
          s->nrcpt = 4;
          return go(s,S_MSG_TUNE);
     }
     if (strcmp(s->io,"All") == 0) {
          yt_para(s,Y0716);
          s->member[1] = -2;
          return go(s,S_MSG_NEW);
     }
     s->ret_find = S_MSG_FOUND;
     return go(s,S_FND_START);
}

SHORT
st_msg_found(                          /* YT.BAS 2793                        */
YTSES *s)
{
     if (s->target == 0) {
          return go(s,S_COM_ASK);
     }
     s->member[1] = s->target;
     return go(s,S_MSG_TUNE);
}

SHORT
st_msg_tune(                           /* YT.BAS 2796                        */
YTSES *s)
{
     yt_blank(s);
     for (s->i = 1 ; s->i <= s->nrcpt ; s->i++) {
          if (s->member[IDX(s->i)] != 0) {
               get_player(s,s->member[IDX(s->i)]);
               yt_say(s,Y0717,recname(s));
          }
     }
     return go(s,S_MSG_NEW);
}

SHORT
st_msg_new(                            /* YT.BAS 2804                        */
YTSES *s)
{
     yt_para(s,Y0718);
     s->mlno = 0;
     s->wrapp = 0;
     memset(s->msgln,0,sizeof(s->msgln));
     yt_blank(s);
     return go(s,S_MSG_LINE);
}

SHORT
st_msg_line(                           /* YT.BAS 2810                        */
YTSES *s)
{
     s->mlno++;
     s->lncnt = 0;
     if (s->mlno > 20) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0719));
          yt_warns(s,s->io);
          return go(s,S_MSG_MENU);
     }
     ytu_copy(s->io,sizeof(s->io),yt_join("%s:%s",strs((FLOAT)s->mlno),
          s->msgln[IDX(s->mlno)]));
     yt_prompts(s,s->io);
     return go(s,S_MSG_WAIT);
}

SHORT
st_msg_wait(                           /* YT.BAS 2820                        */
YTSES *s)
{
     return yt_ask(s,S_MSG_KEY);
}

SHORT
st_msg_key(                            /* key pressed: YT.BAS 2822           */
YTSES *s)
{
     if (strcmp("\015",s->key) == 0 && ytu_len(s->msgln[IDX(s->mlno)]) == 0) {
          yt_blank(s);
          return go(s,S_MSG_MENU);
     }
     if (strcmp("\015",s->key) == 0) {
          yt_blank(s);
          s->wrapp = 0;
          return go(s,S_MSG_LINE);
     }
     if (strcmp("\010",s->key) == 0 || strcmp("\177",s->key) == 0) {
          if (ytu_len(s->msgln[IDX(s->mlno)]) > 0) {
               ytu_copy(s->msgln[IDX(s->mlno)],sizeof(s->msgln[IDX(s->mlno)]),
                    lefts(s->msgln[IDX(s->mlno)],
                         (ytu_len(s->msgln[IDX(s->mlno)]) - 1)));
               yt_edback(s,(SHORT)s->mlno);
          }
          return go(s,S_MSG_WAIT);
     }
     if (s->key[0] == '\0' || strcmp("\177",s->key) < 0
       || strcmp(" ",s->key) > 0) {
          return go(s,S_MSG_WAIT);
     }
     if (strcmp(s->key," ") == 0) {
          s->wrapp = ytu_len(s->msgln[IDX(s->mlno)]) + 1;
     }
     ytu_cat(s->msgln[IDX(s->mlno)],sizeof(s->msgln[IDX(s->mlno)]),s->key);
     if (ytu_len(s->msgln[IDX(s->mlno)]) > 74) {
          ytu_copy(s->ws,sizeof(s->ws),s->msgln[IDX(s->mlno)]);
          if (s->wrapp == 0) {
               s->wrapp = 74;
          }
          yt_edwrap(s,(SHORT)s->mlno,(SHORT)s->wrapp);
          ytu_copy(s->msgln[IDX(s->mlno)],sizeof(s->msgln[IDX(s->mlno)]),
               lefts(s->ws,(SHORT)s->wrapp));
          ytu_copy(s->msgln[IDX(s->mlno + 1)],
               sizeof(s->msgln[IDX(s->mlno + 1)]),
               yt_rights(s->ws,
                    (ytu_len(s->ws) - ytu_len(s->msgln[IDX(s->mlno)]))));
          yt_blank(s);
          s->wrapp = 0;
          return go(s,S_MSG_LINE);
     }
     yt_puts(s,s->key);
     return go(s,S_MSG_WAIT);
}

SHORT
st_msg_menu(                           /* YT.BAS 2860                        */
YTSES *s)
{
     yt_blank(s);
     if (s->mlno == 1) {
          return go(s,S_MSG_END);
     }
     yt_prompt(s,Y0720);
     return yt_ask(s,S_MSG_CMD);
}

SHORT
st_msg_cmd(                            /* line typed: YT.BAS 2865            */
YTSES *s)
{
     if (s->io[0] == '\0') {
          return go(s,S_MSG_MENU);
     }
     yt_blank(s);
     if (strcmp(s->io,"C") == 0) {
          s->mlno--;
          if (s->mlno > 0 && s->msgln[IDX(s->mlno)][0] != '\0') {
               s->mlno--;
               s->wrapp = ytu_len(s->msgln[IDX(s->mlno)]);
          }
          return go(s,S_MSG_LINE);
     }
     if (strcmp(s->io,"L") == 0) {
          s->lncnt = 0;
          for (s->j = 1 ; s->j <= s->mlno - 1 ; s->j++) {
               ytu_copy(s->io,sizeof(s->io),yt_join("%s:%s",strs((FLOAT)s->j),
                    s->msgln[IDX(s->j)]));
               yt_says(s,s->io);
          }
          return go(s,S_MSG_MENU);
     }
     if (strcmp(s->io,"A") == 0) {
          return yt_askyn(s,S_MSG_ABORT,Y0721);
     }
     if (strcmp(s->io,"S") == 0) {
          if (s->member[1] == -2) {
               yt_news(s,Y0722,s->alias);
          }
          for (s->i = 1 ; s->i <= s->nrcpt ; s->i++) {
               if (s->member[IDX(s->i)] != 0) {
                    for (s->j = 1 ; s->j <= s->mlno - 1 ; s->j++) {
                         if (s->member[IDX(s->i)] == -2) {
                              yt_news(s,Y0723,s->msgln[IDX(s->j)]);
                         }
                         msg_add(s,s->member[IDX(s->i)],s->me,
                              s->msgln[IDX(s->j)]);
                    }
               }
          }
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0724));
          s->hi = 1;
          s->blink = 1;
          yt_says(s,s->io);
          return go(s,S_MSG_END);
     }
     if (strcmp(s->io,"E") == 0) {
          yt_prompt(s,Y0725,strs((FLOAT)(s->mlno - 1)));
          return yt_ask(s,S_MSG_EDIT);
     }
     return go(s,S_MSG_MENU);
}

SHORT
st_msg_abort(                          /* answer: YT.BAS 2886                */
YTSES *s)
{
     if (strcmp(s->io,"Y") != 0) {
          return go(s,S_MSG_MENU);
     }
     else {
          return go(s,S_MSG_END);
     }
}

SHORT
st_msg_edit(                           /* number typed: YT.BAS 2908          */
YTSES *s)
{
     if (s->io[0] == '\0') {
          return go(s,S_MSG_MENU);
     }
     s->num = dtos(dint(ytu_val(s->io)));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (s->num < 1.0f || s->num > s->mlno - 1) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0726));
          yt_warns(s,s->io);
          return go(s,S_MSG_MENU);
     }
     return go(s,S_MSG_OLD);
}

SHORT
st_msg_end(                            /* YT.BAS 2964                        */
YTSES *s)
{
     return go(s,S_COM_ASK);
}

SHORT
st_msg_old(                            /* YT.BAS 2916                        */
YTSES *s)
{
     CHAR ol[LINSIZ];

     ytu_copy(s->ws,sizeof(s->ws),s->msgln[sidx(s->num)]);
     ytu_copy(ol,sizeof(ol),s->ws);
     yt_para(s,Y0727,strs(s->num));
     yt_para(s,Y0728,s->msgln[sidx(s->num)]);
     yt_blank(s);
     yt_prompt(s,Y0729);
     return yt_ask(s,S_MSG_FIND);
}

SHORT
st_msg_find(                           /* line typed: YT.BAS 2926            */
YTSES *s)
{
     if (s->io[0] == '\0') {
          return go(s,S_MSG_MENU);
     }
     ytu_copy(s->fs,sizeof(s->fs),s->io);
     if (ytu_instr(1,s->ws,s->io) == 0) {
          yt_warn(s,Y0730,s->fs,strs(s->num));
          return go(s,S_MSG_OLD);
     }
     yt_blank(s);
     yt_prompt(s,Y0731);
     return yt_ask(s,S_MSG_REPL);
}

SHORT
st_msg_repl(                           /* line typed: YT.BAS 2937            */
YTSES *s)
{
     CHAR ls[LINSIZ];
     CHAR rs[LINSIZ];
     CHAR rw[LINSIZ];

     ytu_copy(rw,sizeof(rw),s->io);
     ytu_copy(ls,sizeof(ls),lefts(s->ws,(ytu_instr(1,s->ws,s->fs) - 1)));
     ytu_copy(rs,sizeof(rs),yt_rights(s->ws,
          (ytu_len(s->ws) - ytu_instr(1,s->ws,s->fs) - ytu_len(s->fs) + 1)));
     ytu_copy(s->ws,sizeof(s->ws),lefts(yt_join("%s%s%s",ls,rw,rs),74));
     return go(s,S_MSG_CHECK);
}

SHORT
st_msg_check(                          /* YT.BAS 2942                        */
YTSES *s)
{
     yt_para(s,Y0732,strs(s->num));
     yt_para(s,Y0728,s->ws);
     yt_blank(s);
     return yt_askyn(s,S_MSG_SAVE,Y0733);
}

SHORT
st_msg_save(                           /* answer: YT.BAS 2949                */
YTSES *s)
{
     if (strcmp(s->io,"Y") == 0) {
          ytu_copy(s->msgln[sidx(s->num)],sizeof(s->msgln[sidx(s->num)]),
               s->ws);
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0734));
          yt_paras(s,s->io);
          return go(s,S_MSG_MENU);
     }
     if (strcmp(s->io,"N") == 0) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0735));
          yt_warns(s,s->io);
          return go(s,S_MSG_MENU);
     }
     return go(s,S_MSG_CHECK);
}

SHORT
st_fil_start(                          /* YT.BAS 3096                        */
YTSES *s)
{
     s->savclr = s->fg;
     s->stopq = FALSE;
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0736));
     yt_paras(s,s->io);
     yt_blank(s);
     s->lncnt = 0;
     fil_open(s,s->shfile);
     if (!s->filok) {
          return go(s,S_FIL_NONE);
     }
     return go(s,S_FIL_LOOP);
}

SHORT
st_fil_loop(                           /* YT.BAS 3106                        */
YTSES *s)
{
     if (!(!fil_eof(s) && !s->stopq)) {
          return go(s,S_FIL_END);
     }
     s->fg = 2;
     fil_line(s,s->io);
     if (strcmp(lefts(s->io,4),"  - ") == 0) {
          s->fg = 3;
     }
     if (strcmp(lefts(s->io,4)," ***") == 0) {
          s->fg = 4;
     }
     if (strcmp(lefts(s->io,4)," +++") == 0) {
          s->fg = 1;
     }
     if (strcmp(lefts(s->io,3),"-=*") == 0) {
          s->fg = 7;
     }
     if (s->fg != 2) {
          s->hi = 1;
     }
     yt_says(s,s->io);
     if (yt_more(s)) {
          return yt_yield(s,S_FIL_NEXT);
     }
     return go(s,S_FIL_NEXT);
}

SHORT
st_fil_end(                            /* YT.BAS 3106                        */
YTSES *s)
{
     fil_close(s);
     s->lncnt = 0;
     s->fg = s->savclr;
     yt_blank(s);
     return go(s,s->ret_showf);
}

SHORT
st_fil_next(                           /* YT.BAS 3114                        */
YTSES *s)
{
     return go(s,S_FIL_LOOP);
}

SHORT
st_fil_none(                           /* YT.BAS 3121                        */
YTSES *s)
{
     yt_fmt(s,s->io,sizeof(s->io),Y0737,s->shfile);
     yt_paras(s,s->io);
     yt_newss(s,s->io);
     return go(s,s->ret_showf);
}

/* ---- Day numbers, first visit of the day, new ships, sales -------------- */

VOID
yt_daily(                              /* daily login check and turn reset   */
YTSES *s,
LONG today)
{
     LONG kb;
     LONG ld;
     FLOAT ta;
     CHAR km[LINSIZ];

     get_player(s,s->me);
     ld = (LONG)s->rec.plr.lastday;
     ytu_copy(s->alias,sizeof(s->alias),recname(s));
     if (ld == today) {
          yt_line(s,Y0018);
     }
     kb = (LONG)s->rec.plr.killer;
     ta = s->rec.plr.turns;
     s->rec.plr.lastday = (FLOAT)today;
     if (ld != today) {
          if (ta < s->turnday) {
               ta = (FLOAT)s->turnday;
               s->rec.plr.turns = ta;
          }
          s->rec.plr.plays = 0.0f;
     }
     put_player(s,s->me);
     yt_news(s,Y0019,yt_time(s),s->alias);
     if (kb == 0) {
          return;
     }
     yt_blank(s);
     ytu_copy(km,sizeof(km),yt_msg(s,Y0020));
     s->blink = 1;
     if (kb == -1) {
          yt_hline(s,Y0021,km);
     }
     if (kb == -2) {
          yt_hline(s,Y0022,km);
     }
     if (kb == -98) {
          yt_hline(s,Y0023,km);
     }
     if (kb == s->me) {
          yt_line(s,Y0024);
          if (ld == today) {
               yt_blank(s);
               s->blink = 1;
               s->fg = 7;
               yt_hline(s,Y0025);
               s->exiting = TRUE;
               return;
          }
     }
     if (kb > 1 && kb <= s->plrend && kb != s->me) {
          get_player(s,kb);
          s->blink = 1;
          if (s->rec.plr.namlen != 0.0f) {
               yt_hline(s,Y0026,recname(s));
          }
     }
     yt_newsh(s,today,s->me);
     yt_pause(s,5.0f);
}

VOID
yt_daynm(                              /* compute day number from date       */
YTSES *s,
FLOAT *result,
LONG base)
{
     LONG cy;
     LONG mo;
     LONG yl;
     CHAR dt[LINSIZ];

     ytu_copy(dt,sizeof(dt),yt_date(s));
     cy = (LONG)ytu_val(yt_rights(dt,2));
     mo = (LONG)ytu_val(lefts(dt,2));
     *result = dtos(ytu_val(mids(dt,4,2)));
     if (smul((FLOAT)cy,0.25f) == sint(smul((FLOAT)cy,0.25f)) && mo > 2) {
          *result = sadd(*result,1.0f);
     }
     if (mo == 2) {
          *result = sadd(*result,31.0f);
     }
     else if (mo == 3) {
          *result = sadd(*result,59.0f);
     }
     else if (mo == 4) {
          *result = sadd(*result,90.0f);
     }
     else if (mo == 5) {
          *result = sadd(*result,120.0f);
     }
     else if (mo == 6) {
          *result = sadd(*result,151.0f);
     }
     else if (mo == 7) {
          *result = sadd(*result,181.0f);
     }
     else if (mo == 8) {
          *result = sadd(*result,212.0f);
     }
     else if (mo == 9) {
          *result = sadd(*result,243.0f);
     }
     else if (mo == 10) {
          *result = sadd(*result,273.0f);
     }
     else if (mo == 11) {
          *result = sadd(*result,304.0f);
     }
     else if (mo == 12) {
          *result = sadd(*result,334.0f);
     }
     if (base > cy) {
          cy += 100;
     }
     if (base != cy) {
          for (yl = base ; yl <= cy - 1 ; yl++) {
               *result = sadd(*result,365.0f);
               if (smul((FLOAT)yl,0.25f) == sint(smul((FLOAT)yl,0.25f))) {
                    *result = sadd(*result,1.0f);
               }
               if (base != cy) {
                    return;
               }
          }
     }
}

VOID
yt_newsh(                              /* build new ship for player          */
YTSES *s,
LONG today,
LONG player)
{
     LONG hs;
     LONG ic;
     LONG sg;

     yt_blank(s);
     yt_line(s,Y0027);
     get_config(s);
     sg = (LONG)s->rec.cfg.figs;
     ic = (LONG)s->rec.cfg.credits;
     hs = (LONG)s->rec.cfg.holds;
     get_player(s,player);
     s->rec.plr.lastday = (FLOAT)today;
     s->rec.plr.killer = 0.0f;
     s->rec.plr.turns = (FLOAT)s->turnday;
     s->rec.plr.shields = 100.0f;
     s->rec.plr.sector = 1.0f;
     s->rec.plr.figs = (FLOAT)sg;
     s->rec.plr.holds = (FLOAT)hs;
     s->rec.plr.ore = 0.0f;
     s->rec.plr.org = 0.0f;
     s->rec.plr.equ = 0.0f;
     s->rec.plr.credits = (FLOAT)ic;
     s->rec.plr.scanner = 0.0f;
     s->rec.plr.missiles = 1.0f;
     s->rec.plr.x16 = 0.0f;
     s->rec.plr.team = 0.0f;
     s->rec.plr.plays = 0.0f;
     s->rec.plr.bolts = 0.0f;
     s->rec.plr.cloak = 1.0f;
     s->rec.plr.ports = 0.0f;
     s->rec.plr.forces = 0.0f;
     s->rec.plr.mines = 0.0f;
     put_player(s,player);
}

static VOID
clrsl_sale(                            /* announce one sale                  */
YTSES *s)
{
     yt_line(s,Y0028,s->clrsl_item,strs(sint(smul(s->clrsl_disc,100.0f))));
     s->clrsl_annc = 1;
}

VOID
yt_clrsl(                              /* special clearance sale             */
YTSES *s,
LONG nosale)
{
     FLOAT r1;

     yt_randomize(s);
     s->clrsl_annc = 0;
     yt_blank(s);
     r1 = rnd(s);
     if (r1 > 0.79f && s->salhld == 0.0f && nosale == 0) {
          s->salhld = rnd(s);
     }
     if (s->salhld < 0.1f || s->salhld > 0.951f) {
          s->salhld = 0.0f;
          goto nohold;
     }
     s->clrsl_disc = s->salhld;
     ytu_copy(s->clrsl_item,sizeof(s->clrsl_item),yt_msg(s,Y0029));
     clrsl_sale(s);
nohold:
     r1 = rnd(s);
     if (r1 > 0.79f && s->salfig == 0.0f && nosale == 0) {
          s->salfig = rnd(s);
     }
     if (s->salfig < 0.1f || s->salfig > 0.98f) {
          s->salfig = 0.0f;
          goto nofight;
     }
     s->clrsl_disc = s->salfig;
     ytu_copy(s->clrsl_item,sizeof(s->clrsl_item),yt_msg(s,Y0030));
     clrsl_sale(s);
nofight:
     r1 = rnd(s);
     if (r1 > 0.84f && s->salshd == 0.0f && nosale == 0) {
          s->salshd = rnd(s);
     }
     if (s->salshd < 0.1f || s->salshd > 0.8f) {
          s->salshd = 0.0f;
          goto noshld;
     }
     s->clrsl_disc = s->salshd;
     ytu_copy(s->clrsl_item,sizeof(s->clrsl_item),yt_msg(s,Y0031));
     clrsl_sale(s);
noshld:
     r1 = rnd(s);
     if (r1 > 0.89f && s->salgrf == 0.0f && nosale == 0) {
          s->salgrf = rnd(s);
     }
     if (s->salgrf < 0.1f || s->salgrf > 0.9f) {
          s->salgrf = 0.0f;
          goto nogrnd;
     }
     s->clrsl_disc = s->salgrf;
     ytu_copy(s->clrsl_item,sizeof(s->clrsl_item),yt_msg(s,Y0032));
     clrsl_sale(s);
nogrnd:
     if (s->clrsl_annc != 0) {
          yt_sound(s,1);
          yt_blank(s);
     }
}

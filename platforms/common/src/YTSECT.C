/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTSECT.C - In a sector: fighting, mines, weapons, ships.               *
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

VOID
yt_scan(                               /* describe the sector                */
YTSES *s)
{
     yt_sensr(s,s->warp,&s->flag,s->fownam);
}

SHORT
st_sec_enter(                          /* YT.BAS 205                         */
YTSES *s)
{
     s->flag = 0;
     yt_scan(s);
     yt_getme(s);
     if (s->cursec == s->hole1 || s->cursec == s->hole2) {
          yt_blank(s);
          yt_alert(s,Y0350);
          s->kbuff[0] = '\0';
          yt_ewarp(s);
          return go(s,S_SEC_ENTER);
     }
     s->fg = 3;
     get_record(s,s->secrec);
     s->planet = (LONG)s->rec.sec.planet;
     s->dfigs = s->rec.sec.figs;
     s->dfown = (LONG)s->rec.sec.figown;
     s->warp[1] = (LONG)s->rec.sec.warp[0];
     s->warp[2] = (LONG)s->rec.sec.warp[1];
     s->warp[3] = (LONG)s->rec.sec.warp[2];
     s->warp[4] = (LONG)s->rec.sec.warp[3];
     s->warp[5] = (LONG)s->rec.sec.warp[4];
     s->warp[6] = (LONG)s->rec.sec.warp[5];
     if (s->rec.sec.mines > 0.0f && s->mindrp == 0) {
          yt_mines(s);
          if (s->killed) {
               return go(s,S_LOG_DEAD);
          }
          return go(s,S_SEC_ENTER);
     }
     if (s->dfown == s->me || s->dfigs == 0.0) {
          return go(s,S_CMD_ASK);
     }
     if (s->dfown > 0) {
          get_player(s,s->dfown);
          if (s->rec.plr.team == s->team && s->team != 0) {
               return go(s,S_CMD_ASK);
          }
     }
     ytu_copy(s->io,sizeof(s->io),
          yt_msg(s,Y0779));
     yt_warns(s,s->io);
     return go(s,S_SEC_FIGHT);
}

SHORT
st_sec_fight(                          /* YT.BAS 239                         */
YTSES *s)
{
     yt_getme(s);
     s->fg = 3;
     yt_para(s,Y0351,strd(s->figs),strd(s->dfigs));
     return go(s,S_SEC_ASK);
}

SHORT
st_sec_ask(                            /* YT.BAS 243                         */
YTSES *s)
{
     yt_prompt(s,Y0352);
     return yt_ask(s,S_SEC_CMD);
}

SHORT
st_sec_cmd(                            /* line typed: YT.BAS 245             */
YTSES *s)
{
     if (s->io[0] == '\0') {
          ytu_copy(s->io,sizeof(s->io),"?");
     }
     if (strcmp(s->io,"S") == 0) {
          return go(s,S_SEC_ENTER);
     }
     if (strcmp(s->io,"I") == 0) {
          yt_infos(s);
          return go(s,S_SEC_FIGHT);
     }
     switch ((SHORT)ytu_instr(1,"AQBDWT",s->io)) {
     case 1:
          return go(s,S_ATK_ASK);
     case 2:
          return go(s,S_SEC_RETRT);
     case 3:
          return go(s,S_BRI_ASK);
     case 4:
          return go(s,S_SEC_DROP);
     case 5:
          return go(s,S_WRP_ASK);
     case 6:
          return go(s,S_TEA_ASK);
     }
     if (strcmp(s->io,"?") != 0) {
          yt_warn(s,Y0353);
          yt_blank(s);
          return go(s,S_SEC_ASK);
     }
     yt_blank(s);
     yt_say(s,Y0306);
     yt_para(s,Y0354);
     yt_say(s,Y0355);
     yt_say(s,Y0356);
     yt_say(s,Y0357);
     yt_say(s,Y0358);
     yt_say(s,Y0359);
     yt_say(s,Y0360);
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0325));
     yt_says(s,s->io);
     return go(s,S_SEC_FIGHT);
}

SHORT
st_atk_ask(                            /* YT.BAS 279                         */
YTSES *s)
{
     yt_say(s,Y0361);
     if (s->figs < 1.0) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0362));
          yt_warns(s,s->io);
          return go(s,S_SEC_FIGHT);
     }
     yt_prompt(s,Y0363);
     return yt_ask(s,S_ATK_FIGS);
}

SHORT
st_atk_figs(                           /* number typed: YT.BAS 288           */
YTSES *s)
{
     s->atkfig = dtos(ytu_val(s->io));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (s->atkfig > s->figs) {
          yt_fmt(s,s->io,sizeof(s->io),Y0364,strd(s->figs));
          yt_warns(s,s->io);
          return go(s,S_SEC_FIGHT);
     }
     return go(s,S_ATK_ROUND);
}

SHORT
st_atk_round(                          /* YT.BAS 295                         */
YTSES *s)
{
     if (s->atkfig < 1.0f) {
          return go(s,S_SEC_FIGHT);
     }
     get_record(s,s->secrec);
     s->dfown = (LONG)s->rec.sec.figown;
     s->lost = 0.0;
     s->kills = 0.0;
     s->flag = 0;
     yt_getme(s);
     yt_sound(s,2);
     return go(s,S_ATK_RADIO);
}

SHORT
st_atk_radio(                          /* YT.BAS 303                         */
YTSES *s)
{
     if (s->atkfig - s->lost < s->dfigs - s->kills) {
          s->chunk = dtos(dint((s->atkfig - s->lost) / 20.0));
     }
     else {
          s->chunk = dtos(dint((s->dfigs - s->kills) / 20.0));
     }
     if (s->chunk < 1.0f) {
          s->chunk = 1.0f;
     }
     if ((s->atkfig - s->lost) / (s->dfigs - s->kills) > 10.0
       && s->flag == 0) {
          yt_getme(s);
          yt_para(s,Y0365);
          yt_sound(s,4);
          yt_fmt(s,s->io,sizeof(s->io),Y0366,strs((FLOAT)s->cursec));
          yt_paras(s,s->io);
          if (s->dfown > 1) {
               yt_warn(s,Y0367);
               yt_blank(s);
               return yt_askyn(s,S_ATK_YIELD,Y0368);
          }
          return go(s,S_ATK_NOSUR);
     }
     return go(s,S_ATK_BATTLE);
}

SHORT
st_atk_yield(                          /* answer: YT.BAS 317                 */
YTSES *s)
{
     return go(s,S_ATK_NOSUR);
}

SHORT
st_atk_nosur(                          /* YT.BAS 312                         */
YTSES *s)
{
     if (s->dfown == -1) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0369));
          yt_says(s,s->io);
          yt_sound(s,5);
     }
     if (s->dfown == -2) {
          yt_fmt(s,s->io,sizeof(s->io),Y0370,s->first);
          yt_says(s,s->io);
          yt_sound(s,5);
     }
     s->flag = 1;
     if (strcmp(s->io,"Y") == 0 || s->io[0] == '\0') {
          yt_para(s,Y0371);
          yt_sound(s,1);
          yt_news(s,Y0372,strd(s->dfigs - s->kills),strs((FLOAT)s->cursec),
               s->alias);
          s->figs = s->figs - s->lost - s->kills + s->dfigs;
          yt_fmt(s,s->io,sizeof(s->io),Y0373,strd(s->dfigs - s->kills));
          s->dfigs = 0.0;
          yt_says(s,s->io);
          return go(s,S_ATK_LOSS);
     }
     return go(s,S_ATK_BATTLE);
}

SHORT
st_atk_battle(                         /* YT.BAS 305                         */
YTSES *s)
{
     if (sadd(rnd(s),sdiv(s->cloak,10.0f)) < 0.45f) {
          s->lost = s->chunk + s->lost;
     }
     else {
          s->kills = s->chunk + s->kills;
     }
     if (s->atkfig > s->lost && s->kills < s->dfigs) {
          return go(s,S_ATK_RADIO);
     }
     s->figs = s->figs - s->lost;
     s->dfigs = s->dfigs - s->kills;
     return go(s,S_ATK_LOSS);
}

SHORT
st_atk_loss(                           /* YT.BAS 346                         */
YTSES *s)
{
     FLOAT r1;
     CHAR bonus[LINSIZ];

     yt_blank(s);
     yt_say(s,Y0374,strd(s->lost));
     yt_fmt(s,s->io,sizeof(s->io),Y0375,strd(s->kills));
     yt_says(s,s->io);
     if (s->figs < 1.0 && s->dfigs > 0.0) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0376));
          yt_warns(s,s->io);
          yt_blank(s);
          yt_figvs(s,&s->dfigs,&s->shields);
     }
     get_player(s,s->me);
     s->rec.plr.shields = s->shields;
     s->rec.plr.figs = dtos(s->figs);
     put_player(s,s->me);
     get_record(s,s->secrec);
     s->rec.sec.figs = dtos(s->dfigs);
     if (s->dfigs < 1.0) {
          s->rec.sec.figown = 0.0f;
     }
     put_record(s,s->secrec);
     if (s->figs < 1.0 && s->shields < 1.0f) {
          return go(s,S_LOG_DEAD);
     }
     yt_blank(s);
     if (s->kills > 0.0) {
          yt_getme(s);
          yt_news(s,Y0377,s->alias,strd(s->kills),s->fownam);
          if (s->dfown == -2) {
               s->hostil = TRUE;
          }
          if (s->dfown == -1) {
               yt_getme(s);
               s->tempa = dtos(dint(s->kills / 200.0));
               if (sadd(s->tempa,s->turns) > s->turnday) {
                    s->tempa = ssub((FLOAT)s->turnday,s->turns);
               }
               if (s->tempa >= 1.0f) {
                    s->turns = sadd(s->turns,s->tempa);
                    s->rec.plr.turns = s->turns;
                    put_player(s,s->me);
                    yt_fmt(s,bonus,sizeof(bonus),Y0378,strs(s->tempa),
                         strd(s->kills));
                    yt_fmt(s,s->io,sizeof(s->io),Y0379,bonus);
                    s->hi = 1;
                    yt_says(s,s->io);
                    yt_news(s,Y0380,s->alias,bonus);
                    if (s->dfigs < 1.0) {
                         yt_clrsl(s,0);
                    }
               }
          }
     }
     r1 = rnd(s);
     if (s->figs < 1.0 && s->dfown == -2 && r1 < 0.5f && s->shields < 1.0f) {
          return go(s,S_LOG_DEAD);
     }
     if (s->dfigs > 0.0) {
          return go(s,S_SEC_FIGHT);
     }
     yt_fmt(s,s->io,sizeof(s->io),Y0381,strd(s->figs));
     yt_says(s,s->io);
     if (s->cursec == s->xansec && s->dfown == -1) {
          yt_xanhq(s);
     }
     return go(s,S_SEC_SHOW);
}

SHORT
st_sec_retrt(                          /* YT.BAS 394                         */
YTSES *s)
{
     s->ret_quit = S_SEC_FIGHT;
     return go(s,S_QUI_ASK);
}

SHORT
st_bri_ask(                            /* YT.BAS 404                         */
YTSES *s)
{
     FLOAT r1;
     FLOAT r2;

     if (s->dfown != -2) {
          yt_fmt(s,s->io,sizeof(s->io),Y0382,s->first);
          yt_warns(s,s->io);
          r1 = rnd(s);
          if ((s->dfigs > s->figs && r1 < 0.33f) || s->dfown == -1) {
               s->atkfig = dtos(s->figs);
               return go(s,S_ATK_ROUND);
          }
          else {
               return go(s,S_SEC_ENTER);
          }
     }
     if (s->planet != 0) {
          yt_fmt(s,s->io,sizeof(s->io),Y0383,s->first);
          yt_warns(s,s->io);
          return go(s,S_SEC_ENTER);
     }
     r1 = rnd(s);
     r2 = rnd(s);
     if (r1 < 0.05f || (s->figs < s->dfigs && r2 > 0.9f) || s->hostil) {
          yt_fmt(s,s->io,sizeof(s->io),Y0384,s->first);
          yt_warns(s,s->io);
          s->atkfig = dtos(s->figs);
          if (s->figs < 1.0 && s->shields < 1.0f) {
               return go(s,S_LOG_DEAD);
          }
          return go(s,S_ATK_ROUND);
     }
     yt_para(s,Y0385,s->first);
     yt_prompt(s,Y0386,strd(s->credits));
     return yt_ask(s,S_BRI_PAY);
}

SHORT
st_bri_pay(                            /* number typed: YT.BAS 431           */
YTSES *s)
{
     FLOAT r1;

     if (s->io[0] == '\0') {
          return go(s,S_SEC_ENTER);
     }
     s->tempa = dtos(ytu_val(s->io));
     if (yterr != 0) {
          return yt_trap(s);
     }
     r1 = rnd(s);
     if (s->tempa > s->credits || s->tempa < r1 * s->dfigs * 2.0 + s->dfigs) {
          yt_fmt(s,s->io,sizeof(s->io),Y0387,s->first);
          yt_warns(s,s->io);
          s->atkfig = dtos(s->figs);
          if (s->figs < 1.0 && s->shields < 1.0f) {
               return go(s,S_LOG_DEAD);
          }
          return go(s,S_ATK_ROUND);
     }
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0388));
     yt_warns(s,s->io);
     yt_sound(s,1);
     get_record(s,s->secrec);
     s->rec.sec.figown = 0.0f;
     s->rec.sec.figs = 0.0f;
     put_record(s,s->secrec);
     yt_getme(s);
     s->rec.plr.figs = dtos(s->dfigs + s->figs);
     s->rec.plr.credits = dtos(s->credits - s->tempa);
     put_player(s,s->me);
     return go(s,S_SEC_ENTER);
}

SHORT
st_sec_drop(                           /* YT.BAS 453                         */
YTSES *s)
{
     s->ret_mines = S_SEC_ENTER;
     return go(s,S_MIN_ASK);
}

SHORT
st_wrp_ask(                            /* YT.BAS 455                         */
YTSES *s)
{
     yt_chkturn(s);
     if (s->flag != 0) {
          return go(s,S_SEC_ENTER);
     }
     yt_blank(s);
     s->hi = 1;
     s->fg = 7;
     yt_say(s,Y0389);
     s->hi = 1;
     yt_say(s,Y0390);
     yt_blank(s);
     s->hi = 1;
     return yt_askyn(s,S_WRP_YN,Y0391);
}

SHORT
st_wrp_yn(                             /* answer: YT.BAS 469                 */
YTSES *s)
{
     if (strcmp(s->io,"Y") == 0) {
          yt_ewarp(s);
     }
     return go(s,S_SEC_ENTER);
}

SHORT
st_sec_show(                           /* YT.BAS 472                         */
YTSES *s)
{
     s->flag = 0;
     yt_scan(s);
     return go(s,S_CMD_ASK);
}

SHORT
st_def_ask(                            /* YT.BAS 606                         */
YTSES *s)
{
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0392));
     yt_says(s,s->io);
     yt_getme(s);
     if (s->cursec < 8) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0393));
          yt_warns(s,s->io);
          return go(s,S_CMD_ASK);
     }
     get_record(s,s->secrec);
     s->there = s->rec.sec.figs;
     if (s->there > 0.0f && s->rec.sec.figown != s->me) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0394));
          yt_warns(s,s->io);
          return go(s,S_CMD_ASK);
     }
     yt_say(s,Y0395,strd(s->there + s->figs));
     yt_prompt(s,Y0396);
     return yt_ask(s,S_DEF_FIGS);
}

SHORT
st_def_figs(                           /* number typed: YT.BAS 625           */
YTSES *s)
{
     FLOAT figamt;

     if (s->io[0] == '\0') {
          return go(s,S_CMD_ASK);
     }
     figamt = dtos(dint(ytu_val(s->io)));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (figamt < 0.0f) {
          return go(s,S_CMD_ASK);
     }
     s->tempb = dtos(ssub(s->there,figamt) + s->figs);
     if (s->tempb < 0.0f) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0397));
          yt_warns(s,s->io);
          return go(s,S_CMD_ASK);
     }
     get_record(s,s->secrec);
     s->rec.sec.figs = figamt;
     s->rec.sec.figown = (FLOAT)s->me;
     put_record(s,s->secrec);
     get_player(s,s->me);
     s->rec.plr.figs = s->tempb;
     put_player(s,s->me);
     yt_fmt(s,s->io,sizeof(s->io),Y0398,strs(s->tempb));
     yt_says(s,s->io);
     yt_sound(s,4);
     return go(s,S_CMD_ASK);
}

SHORT
st_min_cmd(                            /* YT.BAS 646                         */
YTSES *s)
{
     s->ret_mines = S_SEC_SHOW;
     return go(s,S_MIN_ASK);
}

SHORT
st_min_ask(                            /* YT.BAS 648                         */
YTSES *s)
{
     yt_getme(s);
     s->tempa = s->rec.plr.mines;
     if (s->tempa < 0.0f) {
          s->rec.plr.mines = 0.0f;
          put_player(s,s->me);
     }
     if (s->tempa < 1.0f) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0399));
          yt_warns(s,s->io);
          return go(s,s->ret_mines);
     }
     if (s->cursec < 8) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0400));
          yt_warns(s,s->io);
          return go(s,s->ret_mines);
     }
     yt_blank(s);
     yt_prompt(s,Y0401,strs(s->tempa));
     return yt_ask(s,S_MIN_COUNT);
}

SHORT
st_min_count(                          /* number typed: YT.BAS 667           */
YTSES *s)
{
     get_player(s,s->me);
     s->num = dtos(ytu_val(s->io));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (s->num < 1.0f || s->num > s->tempa) {
          return go(s,s->ret_mines);
     }
     s->mindrp = 1;
     s->rec.plr.mines = ssub(s->tempa,s->num);
     put_player(s,s->me);
     get_record(s,s->secrec);
     s->rec.sec.mines = sadd(s->rec.sec.mines,s->num);
     put_record(s,s->secrec);
     s->fg = 6;
     yt_blank(s);
     s->hi = 1;
     s->blink = 1;
     yt_fmt(s,s->io,sizeof(s->io),Y0402,strs((FLOAT)s->cursec));
     yt_says(s,s->io);
     yt_sound(s,4);
     return go(s,s->ret_mines);
}

SHORT
st_wpn_missl(                          /* YT.BAS 684                         */
YTSES *s)
{
     ytu_copy(s->ws,sizeof(s->ws),yt_msg(s,Y0403));
     s->weapon = 0;
     s->tempa = s->missiles;
     return go(s,S_WPN_ASK);
}

SHORT
st_wpn_plasm(                          /* YT.BAS 688                         */
YTSES *s)
{
     ytu_copy(s->ws,sizeof(s->ws),yt_msg(s,Y0404));
     s->weapon = 2;
     s->tempa = s->bolts;
     return go(s,S_WPN_ASK);
}

SHORT
st_wpn_ask(                            /* YT.BAS 691                         */
YTSES *s)
{
     yt_blank(s);
     yt_getme(s);
     yt_chkturn(s);
     if (s->flag != 0) {
          return go(s,S_SEC_SHOW);
     }
     if ((s->weapon == 0 && s->missiles < 1.0f)
       || (s->weapon == 2 && s->bolts < 1.0f)) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0405));
          yt_warns(s,s->io);
          return go(s,S_SEC_SHOW);
     }
     yt_prompt(s,Y0406,strs(s->tempa),s->ws,
          strs((FLOAT)(s->secend - s->plrend)));
     return yt_ask(s,S_WPN_SECT);
}

SHORT
st_wpn_sect(                           /* number typed: YT.BAS 702           */
YTSES *s)
{
     if (s->io[0] == '\0') {
          return go(s,S_SEC_SHOW);
     }
     s->tempb = dtos(ytu_val(s->io));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (s->tempb < 1.0f || s->tempb > s->secend - s->plrend) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0407));
          yt_warns(s,s->io);
          return go(s,S_WPN_ASK);
     }
     yt_prompt(s,Y0408);
     return yt_ask(s,S_WPN_COUNT);
}

SHORT
st_wpn_count(                          /* number typed: YT.BAS 712           */
YTSES *s)
{
     s->shots = dtos(dint(ytu_val(s->io)));
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (s->shots < 1.0f) {
          return go(s,S_SEC_SHOW);
     }
     if ((s->weapon == 0 && s->shots > s->missiles)
       || (s->weapon == 2 && s->shots > s->bolts)) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0409));
          yt_says(s,s->io);
          return go(s,S_SEC_SHOW);
     }
     yt_blank(s);
     s->ret_usetn = S_WPN_FIRE;
     return go(s,S_USE_TURN);
}

SHORT
st_wpn_fire(                           /* YT.BAS 721                         */
YTSES *s)
{
     if (s->weapon == 0) {
          s->rec.plr.missiles = ssub(s->missiles,s->shots);
     }
     if (s->weapon == 2) {
          s->rec.plr.bolts = ssub(s->bolts,s->shots);
     }
     put_player(s,s->me);
     s->killed = FALSE;
     if (s->weapon == 2) {
          yt_plasm(s,&s->cursec,&s->tempb,s->shots,0);
     }
     else {
          yt_missl(s,&s->cursec,&s->tempb,&s->shots);
     }
     if (s->retal != 0) {
          yt_shtbk(s);
     }
     if (s->xantgt != 0) {
          yt_xanat(s);
     }
     if (s->killed) {
          return go(s,S_LOG_DEAD);
     }
     return go(s,S_SEC_SHOW);
}

SHORT
st_shp_start(                          /* YT.BAS 879                         */
YTSES *s)
{
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0361));
     yt_says(s,s->io);
     yt_getme(s);
     if (s->figs < 1.0) {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0780));
          yt_warns(s,s->io);
          return go(s,S_CMD_ASK);
     }
     s->flag = 0;
     s->plr = 2;
     return go(s,S_SHP_LOOP);
}

SHORT
st_shp_loop(                           /* YT.BAS 888                         */
YTSES *s)
{
     if (s->plr > s->plrend) {
          return go(s,S_SHP_NONE);
     }
     if (s->shpsec[IDX(s->plr)] != s->cursec || s->plr == s->me
       || s->shpclk[IDX(s->plr)] > 0.0f) {
          return go(s,S_SHP_NEXT);
     }
     s->target = s->plr;
     get_player(s,s->target);
     ytu_copy(s->oname,sizeof(s->oname),recname(s));
     if (s->rec.plr.team > 0.0f && s->rec.plr.team == s->team) {
          yt_say(s,Y0410,s->oname);
          s->flag = 1;
          return go(s,S_SHP_NEXT);
     }
     s->flag = 1;
     return yt_askyn(s,S_SHP_YN,Y0411,s->oname);
}

SHORT
st_shp_none(                           /* YT.BAS 888                         */
YTSES *s)
{
     if (s->flag != 0) {
          ytu_copy(s->io,sizeof(s->io),
               yt_msg(s,Y0781));
          yt_says(s,s->io);
     }
     else {
          ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0412));
          yt_warns(s,s->io);
     }
     return go(s,S_SEC_ENTER);
}

SHORT
st_shp_yn(                             /* answer: YT.BAS 901                 */
YTSES *s)
{
     if (strcmp(s->io,"Y") == 0 || s->io[0] == '\0') {
          return go(s,S_SHP_ASK);
     }
     return go(s,S_SHP_NEXT);
}

SHORT
st_shp_next(                           /* YT.BAS 888                         */
YTSES *s)
{
     s->plr++;
     return go(s,S_SHP_LOOP);
}

SHORT
st_shp_ask(                            /* YT.BAS 912                         */
YTSES *s)
{
     yt_prompt(s,Y0413,strd(s->figs));
     return yt_ask(s,S_SHP_FIGS);
}

SHORT
st_shp_figs(                           /* number typed: YT.BAS 914           */
YTSES *s)
{
     FLOAT tshld;
     DOUBLE afigs;

     afigs = ytu_val(s->io);
     if (yterr != 0) {
          return yt_trap(s);
     }
     if (afigs < 1.0 || s->target < 1) {
          return go(s,S_CMD_ASK);
     }
     get_player(s,s->target);
     s->dfigs = s->rec.plr.figs;
     yt_getme(s);
     s->lost = 0.0;
     s->kills = 0.0;
     if (afigs > s->figs) {
          yt_fmt(s,s->io,sizeof(s->io),Y0364,strd(s->figs));
          yt_warns(s,s->io);
          return go(s,S_CMD_ASK);
     }
     s->figs = s->figs - afigs;
     s->rec.plr.figs = dtos(s->figs);
     put_player(s,s->me);
     yt_sound(s,2);
     while (s->lost < afigs && s->kills < s->dfigs) {
          if (afigs - s->lost < s->dfigs - s->kills) {
               s->chunk = dtos(dint((afigs - s->lost) / 20.0));
          }
          else {
               s->chunk = dtos(dint((s->dfigs - s->kills) / 20.0));
          }
          if (s->chunk < 1.0f) {
               s->chunk = 1.0f;
          }
          if (sadd(sdiv(s->cloak,10.0f),rnd(s)) < 0.45f) {
               s->lost = s->chunk + s->lost;
          }
          else {
               s->kills = s->chunk + s->kills;
          }
     }
     if (s->kills > 0.0) {
          yt_figms(s,dlow(s->kills),s->target);
     }
     yt_getme(s);
     afigs = afigs - s->lost;
     s->dfigs = s->dfigs - s->kills;
     s->rec.plr.figs = dtos(s->figs + afigs);
     put_player(s,s->me);
     get_player(s,s->target);
     s->rec.plr.figs = dtos(s->dfigs);
     tshld = s->rec.plr.shields;
     put_player(s,s->target);
     yt_para(s,Y0414,strd(s->lost),strd(s->figs));
     yt_fmt(s,s->io,sizeof(s->io),Y0415,strd(s->kills),strd(s->dfigs));
     yt_says(s,s->io);
     if (s->dfigs > 0.0 || afigs < 1.0) {
          return go(s,S_CMD_ASK);
     }
     ytu_copy(s->io,sizeof(s->io),yt_msg(s,Y0416));
     yt_paras(s,s->io);
     if (tshld > 0.0f) {
          yt_figvs(s,&afigs,&tshld);
     }
     get_player(s,s->target);
     s->rec.plr.shields = tshld;
     put_player(s,s->target);
     get_player(s,s->me);
     s->rec.plr.figs = dtos(s->figs + afigs);
     put_player(s,s->me);
     if (tshld > 0.0f) {
          return go(s,S_CMD_ASK);
     }
     yt_sound(s,3);
     get_player(s,s->target);
     s->tempa = s->rec.plr.mines;
     ytu_copy(s->io,sizeof(s->io),recname(s));
     yt_shpdn(s,s->target,s->me);
     yt_salvg(s,s->target,s->me);
     if (s->tempa > 0.0f) {
          get_record(s,s->secrec);
          s->rec.sec.mines = sadd(s->rec.sec.mines,s->tempa);
          put_record(s,s->secrec);
          yt_fmt(s,s->io,sizeof(s->io),Y0417,s->io);
          yt_warns(s,s->io);
          yt_newss(s,s->io);
          yt_mines(s);
          if (s->killed) {
               return go(s,S_LOG_DEAD);
          }
     }
     return go(s,S_CMD_ASK);
}

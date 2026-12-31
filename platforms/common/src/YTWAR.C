/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTWAR.C - Mines, missiles, plasma bolts, battles, salvage.             *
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
yt_shpdn(                              /* player ship destroyed, release     */
                                       /*     holdings                       */
YTSES *s,
LONG victim,
LONG killer)
{
     LONG ptakn;
     LONG recno;
     LONG tslot;
     LONG vprts;
     LONG vteam;
     CHAR vname[LINSIZ];

     s->shpsec[IDX(victim)] = 0;
     get_player(s,victim);
     ytu_copy(vname,sizeof(vname),recname(s));
     s->rec.plr.killer = (FLOAT)killer;
     s->rec.plr.sector = 0.0f;
     vprts = (LONG)s->rec.plr.ports;
     s->rec.plr.ports = 0.0f;
     put_player(s,victim);
     for (recno = s->plrend + 1 ; recno <= s->secend ; recno++) {
          get_record(s,recno);
          if (s->rec.sec.figown == victim) {
               s->rec.sec.figown = -2.0f;
               put_record(s,recno);
          }
     }
     get_player(s,victim);
     if (s->rec.plr.team != 0.0f) {
          vteam = (LONG)s->rec.plr.team;
          yt_ldtem(s,(FLOAT)vteam);
          for (tslot = 1 ; tslot <= 4 ; tslot++) {
               if (s->member[IDX(tslot)] == victim) {
                    s->member[IDX(tslot)] = 0;
               }
          }
          get_sector(s,vteam);
          s->rec.sec.mem1 = (FLOAT)s->member[1];
          s->rec.sec.mem2 = (FLOAT)s->member[2];
          s->rec.sec.mem3 = (FLOAT)s->member[3];
          s->rec.sec.mem4 = (FLOAT)s->member[4];
          put_sector(s,vteam);
          get_player(s,victim);
          s->rec.plr.team = 0.0f;
          put_player(s,victim);
     }
     ptakn = 0;
     if (vprts != 0) {
          for (recno = 1 ; recno <= s->prtend - s->secend ; recno++) {
               get_port(s,recno);
               if (s->rec.prt.owner == victim) {
                    ptakn++;
                    if (victim != killer && killer > 1
                      && killer <= s->plrend) {
                         s->rec.prt.owner = (FLOAT)killer;
                         s->rec.prt.time = (FLOAT)killer;
                    }
                    else {
                         s->rec.prt.owner = 0.0f;
                         s->rec.prt.treas = 0.0f;
                    }
                    put_port(s,recno);
               }
          }
     }
     if (victim != killer && killer > 1 && killer <= s->plrend
       && ptakn != 0) {
          yt_line(s,Y0077,strs((FLOAT)ptakn),vname);
          get_player(s,killer);
          s->rec.plr.ports = sadd(s->rec.plr.ports,(FLOAT)ptakn);
          put_player(s,killer);
     }
     if (victim == killer) {
          yt_news(s,Y0078,s->alias);
          return;
     }
     get_player(s,victim);
     yt_news(s,Y0079,s->alias,vname);
     if (ptakn != 0) {
          yt_news(s,Y0080,strs((FLOAT)ptakn),vname);
     }
}

VOID
yt_salvg(                              /* salvage from destroyed ship        */
YTSES *s,
LONG victim,
LONG winner)
{
     LONG gotit;
     LONG hx;
     LONG ox;
     FLOAT cg;
     FLOAT gr;
     FLOAT hd;
     FLOAT hl;
     FLOAT limit;
     FLOAT mv;
     FLOAT pz;
     FLOAT rh;
     FLOAT vq;
     CHAR sr[LINSIZ];

     get_player(s,victim);
     if (winner < 2 || winner > s->plrend) {
          return;
     }
     gotit = 0;
     yt_blank(s);
     yt_hline(s,Y0081);
     yt_news(s,Y0082,s->alias,recname(s));
     yt_blank(s);
     hd = sint(smul(s->rec.plr.holds,rnd(s)));
     cg = sint(smul(rnd(s),s->rec.plr.credits));
     s->day = sint(smul(rnd(s),s->rec.plr.missiles));
     pz = sint(smul(rnd(s),s->rec.plr.bolts));
     gr = sint(smul(rnd(s),s->rec.plr.forces));
     mv = sint(smul(rnd(s),s->rec.plr.mines));
     yt_pause(s,1.0f);
     get_player(s,winner);
     if (cg != 0.0f) {
          yt_pause(s,0.5f);
          gotit = 1;
          yt_fmt(s,sr,sizeof(sr),Y0083,strs(cg));
          yt_newss(s,sr);
          yt_lines(s,sr);
          s->rec.plr.credits = sadd(s->rec.plr.credits,cg);
     }
     if (s->day != 0.0f) {
          yt_pause(s,0.5f);
          gotit = 1;
          yt_fmt(s,sr,sizeof(sr),Y0084,strs(s->day));
          yt_newss(s,sr);
          yt_lines(s,sr);
          s->rec.plr.missiles = sadd(s->rec.plr.missiles,s->day);
     }
     if (pz != 0.0f) {
          yt_pause(s,0.5f);
          gotit = 1;
          yt_fmt(s,sr,sizeof(sr),Y0085,strs(pz));
          yt_newss(s,sr);
          yt_lines(s,sr);
          s->rec.plr.bolts = sadd(s->rec.plr.bolts,pz);
     }
     if (gr != 0.0f) {
          yt_pause(s,0.5f);
          gotit = 1;
          yt_fmt(s,sr,sizeof(sr),Y0086,strs(gr));
          yt_newss(s,sr);
          yt_lines(s,sr);
          s->rec.plr.forces = sadd(s->rec.plr.forces,gr);
     }
     if (mv != 0.0f) {
          yt_pause(s,0.5f);
          gotit = 1;
          yt_fmt(s,sr,sizeof(sr),Y0087,strs(mv));
          yt_newss(s,sr);
          yt_lines(s,sr);
          s->rec.plr.mines = sadd(s->rec.plr.mines,mv);
     }
     put_player(s,winner);
     if (sadd(s->rec.plr.holds,hd) > s->maxhld) {
          hd = ssub((FLOAT)s->maxhld,s->rec.plr.holds);
     }
     if (hd > 0.0f) {
          gotit = 1;
          cg = 0.0f;
          ox = 0;
          s->day = 0.0f;
          pz = 0.0f;
          get_player(s,victim);
          gr = s->rec.plr.ore;
          mv = s->rec.plr.org;
          vq = s->rec.plr.equ;
          hl = s->rec.plr.holds;
          limit = hd;
          for (hx = 1 ; hx <= limit ; hx++) {
               hd = hl;
               yt_randn(s,&rh,hd);
               rh = ssub(rh,1.0f);
               if (rh < gr) {
                    cg = sadd(cg,1.0f);
                    gr = ssub(gr,1.0f);
               }
               else if (sadd(gr,mv) > rh) {
                    ox++;
                    mv = ssub(mv,1.0f);
               }
               else if (sadd(sadd(gr,mv),vq) > rh) {
                    s->day = sadd(s->day,1.0f);
                    vq = ssub(vq,1.0f);
               }
               else {
                    pz = sadd(pz,1.0f);
               }
               hl = ssub(hl,1.0f);
          }
          get_player(s,winner);
          s->rec.plr.holds = sadd(sadd(sadd(sadd(s->rec.plr.holds,cg),
               (FLOAT)ox),
               s->day),pz);
          s->rec.plr.ore = sadd(s->rec.plr.ore,cg);
          s->rec.plr.org = sadd(s->rec.plr.org,(FLOAT)ox);
          s->rec.plr.equ = sadd(s->rec.plr.equ,s->day);
          put_player(s,winner);
          yt_pause(s,0.5f);
          if (pz > 0.0f) {
               yt_pause(s,0.5f);
               yt_fmt(s,sr,sizeof(sr),Y0088,strs(pz));
               yt_newss(s,sr);
               yt_lines(s,sr);
          }
          if (cg != 0.0f) {
               yt_pause(s,0.5f);
               yt_fmt(s,sr,sizeof(sr),Y0089,strs(cg));
               yt_newss(s,sr);
               yt_lines(s,sr);
          }
          if (ox != 0) {
               yt_pause(s,0.5f);
               yt_fmt(s,sr,sizeof(sr),Y0090,strs((FLOAT)ox));
               yt_newss(s,sr);
               yt_lines(s,sr);
          }
          if (s->day != 0.0f) {
               yt_pause(s,0.5f);
               yt_fmt(s,sr,sizeof(sr),Y0091,strs(s->day));
               yt_newss(s,sr);
               yt_lines(s,sr);
          }
     }
     if (gotit == 0) {
          yt_pause(s,0.5f);
          ytu_copy(sr,sizeof(sr),yt_msg(s,Y0092));
          yt_newss(s,sr);
          yt_lines(s,sr);
     }
     yt_pause(s,4.0f);
}

VOID
yt_mines(                              /* hit sector mines                   */
YTSES *s)
{
     LONG nr;
     LONG shgon;
     FLOAT blast;
     FLOAT cloak;
     FLOAT eh;
     FLOAT figall;
     FLOAT hlost;
     FLOAT lost;
     FLOAT lx;
     FLOAT mc;
     FLOAT ml;
     FLOAT oh;
     FLOAT oz;
     FLOAT r1;
     FLOAT scnr;
     FLOAT sd;
     FLOAT smine;
     FLOAT th;
     CHAR news[LINSIZ];

     yt_blank(s);
     s->blink = 1;
     yt_line(s,Y0093);
     yt_sound(s,5);
     s->kbuff[0] = '\0';
     get_player(s,s->me);
     yt_fmt(s,news,sizeof(news),Y0094,s->alias,strs(s->rec.plr.sector));
     yt_newss(s,news);
     figall = 0.0f;
     hlost = 0.0f;
     shgon = 0;
boom:
     get_record(s,s->secrec);
     smine = s->rec.sec.mines;
     if (smine > 19.0f) {
          blast = sint(sdiv(smine,10.0f));
     }
     else {
          blast = 1.0f;
     }
     s->rec.sec.mines = ssub(smine,blast);
     put_record(s,s->secrec);
     s->fg = 3;
     s->bg = 1;
     s->blink = 1;
     yt_puth(s,Y0095,strs(smine),strs(blast));
     s->bg = 0;
     yt_blank(s);
     get_player(s,s->me);
     sd = s->rec.plr.shields;
     s->mnfigs = s->rec.plr.figs;
     mc = s->rec.plr.mines;
     th = s->rec.plr.holds;
     oh = s->rec.plr.ore;
     oz = s->rec.plr.org;
     eh = s->rec.plr.equ;
     ml = s->rec.plr.missiles;
     scnr = s->rec.plr.scanner;
     cloak = s->rec.plr.cloak;
     if (sd > 0.0f) {
          sd = ssub(sd,smul(sint(smul(rnd(s),1001.0f)),blast));
          if (sd < 1.0f && shgon == 0) {
               sd = 0.0f;
               shgon = 1;
               s->blink = 1;
               s->fg = 7;
               yt_hline(s,Y0096);
               s->fg = 3;
          }
          else {
               yt_hline(s,Y0097,strs(sd));
               r1 = rnd(s);
               if (scnr != 0.0f && r1 > 0.95f) {
                    scnr = 0.0f;
                    s->blink = 1;
                    s->fg = 7;
                    yt_hline(s,Y0098);
                    s->fg = 3;
               }
          }
     }
     else {
          nr = 3;
          if (s->mnfigs != 0.0f) {
               lx = smul(blast,40000.0f);
               yt_rndrp(s,&lost,&lx,nr);
               if (lost > s->mnfigs) {
                    lost = s->mnfigs;
               }
               yt_line(s,Y0099,strs(lost));
               figall = sadd(figall,lost);
               s->mnfigs = ssub(s->mnfigs,lost);
          }
          if (cloak != 0.0f) {
               lost = sdiv(sint(smul(smul(rnd(s),blast),100.0f)),100.0f);
               if (lost > cloak) {
                    lost = cloak;
               }
               yt_line(s,Y0100,strs(smul(lost,100.0f)));
               cloak = ssub(cloak,lost);
          }
          if (ml != 0.0f) {
               lx = smul(ml,blast);
               yt_randn(s,&lost,lx);
               if (lost > ml) {
                    lost = ml;
               }
               yt_line(s,Y0101,strs(lost));
               ml = ssub(ml,lost);
          }
          if (scnr != 0.0f) {
               scnr = 0.0f;
               s->blink = 1;
               s->fg = 7;
               yt_hline(s,Y0098);
               s->fg = 3;
          }
          nr = 3;
          if (mc != 0.0f) {
               lx = smul(mc,blast);
               yt_rndrp(s,&lost,&lx,nr);
               if (lost > mc) {
                    lost = mc;
               }
               yt_line(s,Y0102,strs(lost));
               mc = ssub(mc,lost);
          }
          if (oh != 0.0f) {
               lx = smul(oh,blast);
               yt_rndrp(s,&lost,&lx,nr);
               if (lost > oh) {
                    lost = oh;
               }
               yt_line(s,Y0103,strs(lost));
               oh = ssub(oh,lost);
          }
          if (oz != 0.0f) {
               lx = smul(oz,blast);
               yt_rndrp(s,&lost,&lx,nr);
               if (lost > oz) {
                    lost = oz;
               }
               yt_line(s,Y0104,strs(lost));
               oz = ssub(oz,lost);
          }
          if (eh != 0.0f) {
               lx = smul(eh,blast);
               yt_rndrp(s,&lost,&lx,nr);
               if (lost > eh) {
                    lost = eh;
               }
               yt_line(s,Y0105,strs(lost));
               eh = ssub(eh,lost);
          }
          lx = ssub(ssub(ssub(th,eh),oz),oh);
          if (lx > 0.0f) {
               yt_rndrp(s,&lost,&lx,nr);
               lost = smul(lost,blast);
               if (lost > lx) {
                    lost = lx;
               }
               hlost = sadd(hlost,lost);
               th = ssub(th,lost);
               if (th < 1.0f) {
                    s->killed = TRUE;
                    th = 0.0f;
               }
               yt_line(s,Y0106,strs(lost));
          }
     }
     get_player(s,s->me);
     s->rec.plr.shields = sd;
     s->rec.plr.figs = s->mnfigs;
     s->rec.plr.mines = mc;
     s->rec.plr.holds = th;
     s->rec.plr.ore = oh;
     s->rec.plr.org = oz;
     s->rec.plr.equ = eh;
     s->rec.plr.scanner = scnr;
     s->rec.plr.missiles = ml;
     s->rec.plr.cloak = cloak;
     put_player(s,s->me);
     yt_sound(s,2);
     r1 = rnd(s);
     if (r1 > 0.8f && th < 10.0f) {
          yt_ewarp(s);
          return;
     }
     if (ssub(smine,blast) > 0.0f && !s->killed) {
          goto boom;
     }
     yt_news(s,Y0107,strs(sd));
     get_record(s,s->secrec);
}

VOID
yt_missl(                              /* fire cruise missiles               */
YTSES *s,
LONG *from,
FLOAT *to,
FLOAT *count)
{
     LONG flag;
     LONG fownr;
     LONG lmsec;
     LONG msect;
     LONG mslno;
     LONG plntno;
     LONG pownr;
     LONG screc;
     LONG shpno;
     FLOAT grfor;
     FLOAT kild;
     FLOAT limit;
     FLOAT limit2;
     FLOAT mkill;
     FLOAT pk[4];
     FLOAT pr[4];
     FLOAT praft;
     FLOAT prbef;
     FLOAT r1;
     FLOAT shld;
     FLOAT skill;
     FLOAT tscan;
     DOUBLE dcnt;
     DOUBLE fkill;
     CHAR mmsg[LINSIZ];
     CHAR ownam[LINSIZ];
     CHAR plurs[LINSIZ];
     CHAR pnm[LINSIZ];

     yt_sound(s,4);
     yt_blank(s);
     yt_put(s,Y0108);
     yt_blank(s);
     lmsec = 0;
     yt_line(s,Y0109);
retry:
     if (s->retal != 0 || s->me == -1) {
          flag = 0;
     }
     else {
          flag = 1;
     }
     yt_pathf(s,*from,(LONG)*to,&flag);
     if (flag != 0) {
          yt_blank(s);
          s->blink = 1;
          yt_hline(s,Y0110);
          return;
     }
     msect = *from;
     if (s->me > 2 && s->me <= s->plrend) {
          get_player(s,s->me);
     }
msec:
     msect = s->path[IDX(msect)][1];
     if (msect == 0) {
          goto nomore;
     }
     if (msect == s->hole1 || msect == s->hole2) {
          yt_blank(s);
          yt_alert(s,Y0111,strs((FLOAT)msect));
          *from = msect;
          *to = sadd(sint(smul(rnd(s),(FLOAT)(s->secend - s->plrend))),1.0f);
          goto retry;
     }
     if (msect < 8 && *to < 8.0f && s->retal == 0 && s->xantgt == 0) {
          yt_line(s,Y0112);
          return;
     }
     screc = msect + s->plrend;
     get_record(s,screc);
     flag = 0;
     if (s->rec.sec.mines > 0.0f || s->rec.sec.figs > 0.0f
       || s->rec.sec.planet > 0.0f || s->rec.sec.port > 0.0f) {
          flag = 1;
     }
     for (shpno = 2 ; shpno <= s->plrend ; shpno++) {
          if ((s->shpsec[IDX(shpno)] == msect && s->shpclk[IDX(shpno)] == 0.0f)
            || (s->shpsec[IDX(shpno)] == msect && shpno == s->xantgt)) {
               flag = 1;
               break;
          }
     }
     if (flag == 0) {
          goto msec;
     }
     if (s->rec.sec.figs > 0.0f) {
          dcnt = s->rec.sec.figs;
          fownr = (LONG)s->rec.sec.figown;
          ytu_copy(ownam,sizeof(ownam),yt_msg(s,Y0054));
          if (fownr == -2) {
               ytu_copy(ownam,sizeof(ownam),yt_msg(s,Y0056));
          }
          if (fownr > 1) {
               get_player(s,fownr);
               ytu_copy(ownam,sizeof(ownam),recname(s));
               yt_mates(s,(FLOAT)fownr);
          }
          else {
               s->tmate = FALSE;
          }
          if (fownr == s->me) {
               ytu_copy(ownam,sizeof(ownam),yt_msg(s,Y0855));
               if (s->me == -1) {
                    ytu_copy(ownam,sizeof(ownam),yt_msg(s,Y0113));
               }
          }
          yt_hline(s,Y0114,strs((FLOAT)msect),ownam,strd(dcnt));
          if (fownr == s->me || s->tmate) {
               goto hm;
          }
          s->hi = 1;
          yt_sound(s,2);
          kild = 0.0f;
          if (*count > 0.0f) {
               limit = *count;
               for (mslno = 1 ; mslno <= limit ; mslno++) {
                    kild = sint(sadd(smul(rnd(s),5000.0f),kild));
                    *count = ssub(*count,1.0f);
                    if (kild >= dcnt) {
                         kild = dtos(dcnt);
                         break;
                    }
               }
               yt_line(s,Y0115,strs(kild));
               dcnt = dcnt - kild;
               if (kild > 9.0f) {
                    yt_fmt(s,mmsg,sizeof(mmsg),Y0116,s->alias,strs(kild),
                         strs((FLOAT)msect));
                    yt_newss(s,mmsg);
               }
               get_record(s,screc);
               s->rec.sec.figs = dtos(dcnt);
               if (dcnt == 0.0) {
                    s->rec.sec.figs = 0.0f;
                    s->rec.sec.figown = 0.0f;
               }
               else if (fownr == -1) {
                    s->xantgt = s->me;
               }
               put_record(s,screc);
               if (dcnt == 0.0 && msect == s->xansec && fownr == -1) {
                    yt_xanhq(s);
               }
               if (*count < 1.0f) {
                    return;
               }
          }
     }
hm:
     get_record(s,screc);
     dcnt = s->rec.sec.mines;
     plntno = (LONG)s->rec.sec.planet;
     flag = 0;
     if (dcnt > 0.0) {
          yt_hline(s,Y0117,strd(dcnt),strs((FLOAT)msect));
          yt_sound(s,5);
          if (lmsec != msect) {
               yt_fmt(s,mmsg,sizeof(mmsg),Y0118,s->alias,strs((FLOAT)msect));
               yt_newss(s,mmsg);
               lmsec = msect;
          }
          if (*count < dcnt) {
               mkill = *count;
          }
          else {
               mkill = dtos(dcnt);
          }
          if (mkill > 1.0f) {
               ytu_copy(plurs,sizeof(plurs),yt_msg(s,Y0856));
          }
          else {
               plurs[0] = '\0';
          }
          yt_hline(s,Y0119,plurs,strs(mkill),plurs);
          get_record(s,screc);
          s->rec.sec.mines = dtos(dcnt - mkill);
          put_record(s,screc);
          *count = ssub(*count,mkill);
          if (*count < 1.0f) {
               return;
          }
          goto hm;
     }
     for (shpno = 2 ; shpno <= s->plrend ; shpno++) {
          if (s->shpsec[IDX(shpno)] == msect && *count > 0.0f &&
               shpno != s->me) {
               yt_mates(s,(FLOAT)shpno);
               get_player(s,shpno);
               dcnt = s->rec.plr.figs;
               shld = s->rec.plr.shields;
               tscan = s->rec.plr.scanner;
               if (s->shpclk[IDX(shpno)] == 0.0f || shpno == s->xantgt) {
                    if (s->xantgt != 0 && shpno != s->xantgt) {
                         continue;
                    }
                    yt_sound(s,2);
                    fkill = 0.0;
                    skill = 0.0f;
                    limit2 = *count;
                    for (mslno = 1 ; mslno <= limit2 ; mslno++) {
                         *count = ssub(*count,1.0f);
                         r1 = rnd(s);
                         if (smul(r1,*count) > 100.0f && tscan != 0.0f) {
                              tscan = 0.0f;
                         }
                         fkill = dint(smul(rnd(s),4001.0f) + fkill);
                         if (rnd(s) * dcnt < fkill) {
                              skill = sadd(sint(smul(rnd(s),1001.0f)),skill);
                         }
                         if (fkill >= dcnt && skill >= shld) {
                              break;
                         }
                    }
                    if (fkill > dcnt) {
                         fkill = dcnt;
                    }
                    if (skill > shld) {
                         skill = shld;
                    }
                    s->fg = 5;
                    get_player(s,shpno);
                    yt_fmt(s,mmsg,sizeof(mmsg),Y0120,recname(s),
                         strs((FLOAT)msect));
                    yt_news(s,Y0121,s->alias,mmsg);
                    yt_hline(s,Y0122,mmsg);
                    yt_fmt(s,mmsg,sizeof(mmsg),Y0123,strs(ssub(shld,skill)),
                         strd(fkill));
                    yt_newss(s,mmsg);
                    yt_hlines(s,mmsg);
                    s->fg = s->missl_dm;
                    dcnt = dcnt - fkill;
                    shld = ssub(shld,skill);
                    if (shld < 1.0f) {
                         s->target = shpno;
                         get_player(s,s->target);
                         yt_fmt(s,mmsg,sizeof(mmsg),Y0124,recname(s));
                         s->missl_dm = (LONG)s->rec.plr.mines;
                         s->rec.plr.mines = 0.0f;
                         put_player(s,s->target);
                         s->blink = 1;
                         yt_hlines(s,mmsg);
                         if (s->missl_dm != 0) {
                              s->blink = 1;
                              yt_hline(s,Y0125,recname(s));
                              get_record(s,screc);
                              s->rec.sec.mines = sadd(s->rec.sec.mines,
                                   (FLOAT)s->missl_dm);
                              put_record(s,screc);
                         }
                         yt_shpdn(s,s->target,s->me);
                         if (s->retal == 0 && s->xantgt == 0) {
                              yt_sound(s,3);
                              yt_salvg(s,s->target,s->me);
                         }
                         if (*count > 0.0f && s->missl_dm > 0) {
                              goto hm;
                         }
                    }
                    else {
                         get_player(s,shpno);
                         s->rec.plr.shields = shld;
                         s->rec.plr.figs = dtos(dcnt);
                         s->rec.plr.scanner = tscan;
                         put_player(s,shpno);
                         if (s->me != -1) {
                              s->retal = shpno;
                         }
                    }
                    if (*count < 1.0f) {
                         return;
                    }
               }
          }
     }
     if (*count > 0.0f && plntno != 0) {
          yt_ldpln(s,plntno);
          memset(pr,0,sizeof(pr));
          memset(pk,0,sizeof(pk));
          get_planet(s,plntno);
          pr[1] = s->rec.pln.prod[0];
          pr[2] = s->rec.pln.prod[1];
          pr[3] = s->rec.pln.prod[2];
          pk[1] = s->rec.pln.stock[0];
          pk[2] = s->rec.pln.stock[1];
          pk[3] = s->rec.pln.stock[2];
          ytu_copy(pnm,sizeof(pnm),recname(s));
          grfor = s->rec.pln.forces;
          pownr = (LONG)s->rec.pln.owner;
          flag = 0;
          if (pownr == s->me) {
               flag = 1;
          }
          if (pownr > 1 && pownr <= s->plrend) {
               yt_mates(s,(FLOAT)pownr);
               if (s->tmate) {
                    flag = 1;
               }
          }
          if (flag != 0) {
               yt_line(s,Y0126,pnm);
               goto pldone;
          }
          yt_fmt(s,mmsg,sizeof(mmsg),Y0127,pnm,strs((FLOAT)msect));
          yt_line(s,Y0122,mmsg);
          yt_news(s,Y0121,s->alias,mmsg);
          yt_sound(s,2);
          if (grfor != 0.0f) {
               while (grfor > 0.0f && *count > 0.0f) {
                    grfor = ssub(grfor,smul(rnd(s),25.0f));
                    *count = ssub(*count,1.0f);
               }
               grfor = sint(grfor);
               get_planet(s,plntno);
               if (grfor < 1.0f) {
                    grfor = 0.0f;
                    s->rec.pln.owner = 0.0f;
               }
               s->rec.pln.forces = grfor;
               put_planet(s,plntno);
               yt_fmt(s,mmsg,sizeof(mmsg),Y0128,strs(grfor));
               yt_lines(s,mmsg);
               yt_newss(s,mmsg);
          }
          if (*count < 1.0f) {
               return;
          }
          prbef = sadd(sadd(pr[1],pr[2]),pr[3]);
          while ((s->prod[1] > 0.0f || pr[2] > 0.0f || pr[3] > 0.0f)
            && *count > 0.0f) {
               pr[1] = ssub(pr[1],smul(rnd(s),2000.0f));
               pr[2] = ssub(pr[2],smul(rnd(s),2000.0f));
               pr[3] = ssub(pr[3],smul(rnd(s),2000.0f));
               *count = ssub(*count,1.0f);
          }
          for (praft = 1.0f ; praft <= 3.0f ; praft = sadd(praft,1.0f)) {
               if (pr[sidx(praft)] < 0.0f) {
                    pr[sidx(praft)] = 0.0f;
               }
               if (pk[sidx(praft)] > smul(pr[sidx(praft)],10.0f)) {
                    pk[sidx(praft)] = smul(pr[sidx(praft)],10.0f);
               }
          }
          praft = sadd(sadd(pr[1],pr[2]),pr[3]);
          yt_fmt(s,mmsg,sizeof(mmsg),Y0129,strs(ssub(prbef,praft)),
               strs(praft));
          yt_lines(s,mmsg);
          yt_newss(s,mmsg);
          get_planet(s,plntno);
          s->rec.pln.prod[0] = pr[1];
          s->rec.pln.prod[1] = pr[2];
          s->rec.pln.prod[2] = pr[3];
          s->rec.pln.stock[0] = pk[1];
          s->rec.pln.stock[1] = pk[2];
          s->rec.pln.stock[2] = pk[3];
          put_planet(s,plntno);
          if (pr[1] == 0.0f && pr[2] == 0.0f && pr[3] == 0.0f) {
               get_planet(s,plntno);
               s->rec.pln.namlen = 0.0f;
               put_planet(s,plntno);
               get_sector(s,msect);
               s->rec.sec.planet = 0.0f;
               put_sector(s,msect);
               ytu_copy(mmsg,sizeof(mmsg),yt_msg(s,Y0130));
               yt_lines(s,mmsg);
               yt_sound(s,3);
               yt_newss(s,mmsg);
          }
          if (*count < 1.0f) {
               return;
          }
     }
pldone:
     if (*count > 0.0f) {
          goto msec;
     }
nomore:
     yt_line(s,Y0131);
}

VOID
yt_unclk(                              /* anti-cloak device sweep            */
YTSES *s,
FLOAT cost)
{
     LONG shipn;
     LONG uncld;
     FLOAT ncost;

     yt_line(s,Y0132);
     yt_blank(s);
     s->fg = 2;
     yt_hline(s,Y0133);
     yt_blank(s);
     yt_sound(s,2);
     s->fg = 6;
     uncld = 0;
     for (shipn = 2 ; shipn <= s->plrend ; shipn++) {
          if (s->shpclk[IDX(shipn)] > 0.0f) {
               s->shpclk[IDX(shipn)] = 0.0f;
               get_player(s,shipn);
               if (s->rec.plr.killer == 0.0f) {
                    yt_hline(s,Y0134,recname(s));
                    yt_sound(s,1);
                    uncld = 1;
               }
          }
     }
     s->fg = 2;
     if (uncld == 0) {
          yt_blank(s);
          yt_line(s,Y0135);
     }
     yt_blank(s);
     yt_hline(s,Y0136);
     yt_sound(s,5);
     ncost = -cost;
     yt_addcr(s,ncost);
     s->fg = 3;
}

VOID
yt_xanat(                              /* Xannor missile attack              */
YTSES *s)
{
     LONG frmsc;
     LONG nsect;
     LONG svplr;
     FLOAT aimsc;
     FLOAT args1;
     FLOAT nmisl;
     FLOAT svclk;
     CHAR svnam[LINSIZ];

     if (s->worth < 25000000.0f && s->xantgt == 0) {
          return;
     }
     get_sector(s,s->xansec);
     if (s->rec.sec.figs == 0.0f || s->rec.sec.figown != -1.0f) {
          return;
     }
     args1 = 100.0f;
     yt_rndrp(s,&nmisl,&args1,3);
     yt_blank(s);
     ytu_copy(svnam,sizeof(svnam),s->alias);
     svplr = s->me;
     svclk = s->shpclk[IDX(s->me)];
     if (s->xantgt != 0) {
          s->shpclk[IDX(s->me)] = 0.0f;
     }
     ytu_copy(s->alias,sizeof(s->alias),yt_msg(s,Y0054));
     s->me = -1;
     nsect = s->secend - s->plrend;
     yt_randn(s,&aimsc,(FLOAT)nsect);
     if (s->xantgt != 0) {
          aimsc = (FLOAT)s->cursec;
     }
     yt_hline(s,Y0137,strs(nmisl),strs(aimsc));
     frmsc = s->xansec;                /* yt_missl changes it at a hole      */
     yt_missl(s,&frmsc,&aimsc,&nmisl);
     s->me = svplr;
     ytu_copy(s->alias,sizeof(s->alias),svnam);
     s->shpclk[IDX(s->me)] = svclk;
     get_player(s,s->me);
     if (s->rec.plr.killer != 0.0f) {
          s->killed = TRUE;
     }
     yt_pause(s,4.0f);
     s->xantgt = 0;
}

VOID
yt_figvs(                              /* fighters vs shields battle         */
YTSES *s,
DOUBLE *figs,
FLOAT *shields)
{
     LONG chunk;

     while (*figs > 0.0 && *shields > 0.0f) {
          if (*figs > 100.0 && *shields > 100.0f) {
               chunk = 100;
          }
          else {
               chunk = 1;
          }
          if (rnd(s) >= 0.5f) {
               *figs = *figs - chunk;
          }
          else {
               *shields = ssub(*shields,(FLOAT)chunk);
          }
     }
     yt_line(s,Y0138,strd(*figs));
     yt_line(s,Y0139,strs(*shields));
}

VOID
yt_shtbk(                              /* missile victim shoots back         */
YTSES *s)
{
     LONG frmsc;
     LONG oplyr;
     FLOAT oldck;
     FLOAT tmisl;
     FLOAT tosec;
     CHAR oname[LINSIZ];
     CHAR sbmsg[LINSIZ];

     if (s->retal < 2 || s->retal > s->plrend || s->retal == s->me) {
          return;
     }
     get_player(s,s->retal);
     tmisl = s->rec.plr.missiles;
     if (s->rec.plr.killer != 0.0f || tmisl < 1.0f) {
          s->retal = 0;
          return;
     }
     oldck = s->shpclk[IDX(s->me)];
     s->shpclk[IDX(s->me)] = 0.0f;
     ytu_copy(oname,sizeof(oname),s->alias);
     oplyr = s->me;
     s->me = s->retal;
     ytu_copy(s->alias,sizeof(s->alias),recname(s));
     frmsc = (LONG)s->rec.plr.sector;
     tosec = (FLOAT)s->cursec;
     if (s->worth > 0.0) {
          s->shtbk_shots = dtos(dintq(s->worth,100000L) + 1.0);
     }
     if (s->shtbk_shots > tmisl || s->shtbk_shots == 0.0f) {
          s->shtbk_shots = sadd(sint(smul(rnd(s),tmisl)),1.0f);
     }
     get_player(s,s->me);
     s->rec.plr.missiles = ssub(tmisl,s->shtbk_shots);
     put_player(s,s->me);
     yt_blank(s);
     yt_fmt(s,sbmsg,sizeof(sbmsg),Y0140,s->alias,strs(s->shtbk_shots));
     yt_hline(s,Y0141,sbmsg);
     yt_news(s,Y0142,sbmsg,oname);
     yt_missl(s,&frmsc,&tosec,&s->shtbk_shots);
     s->retal = 0;
     s->me = oplyr;
     s->shpclk[IDX(s->me)] = oldck;
     ytu_copy(s->alias,sizeof(s->alias),oname);
     get_player(s,s->me);
     if (s->rec.plr.killer != 0.0f) {
          s->killed = TRUE;
     }
     yt_pause(s,4.0f);
}

VOID
yt_ewarp(                              /* emergency warp                     */
YTSES *s)
{
     LONG heati;
     LONG pausn;
     LONG stars;
     FLOAT limit;
     FLOAT newsc;
     FLOAT r1;
     FLOAT r2;
     FLOAT rchrg;
     FLOAT wrprg;

     yt_blank(s);
     s->fg = 3;
     yt_alert(s,Y0143);
     yt_blank(s);
     yt_hline(s,Y0144);
     yt_blank(s);
     s->fg = 6;
     yt_hline(s,Y0145);
     yt_hline(s,Y0146);
     s->fg = 2;
     yt_hline(s,Y0147);
     s->fg = 6;
     yt_puth(s,Y0148);
     s->fg = 2;
     stars = 0;
     r1 = rnd(s);
     r2 = rnd(s);
     limit = sadd(smul(r1,70.0f),smul(r2,70.0f));
     for (heati = 1 ; heati <= limit ; heati++) {
          if (rnd(s) > 0.75f) {
               stars++;
               if (stars < 10) {
                    s->fg = 2;
               }
               else if (stars >= 10 && stars < 20) {
                    s->fg = 3;
               }
               else {
                    s->fg = 1;
               }
               if (s->fg == 1) {
                    s->blink = 1;
               }
               yt_puth(s,Y0149);
               yt_pause(s,0.33f);
          }
          if (stars >= 31) {
               break;
          }
     }
     get_player(s,s->me);
     s->workn = s->rec.plr.turns;
     wrprg = (FLOAT)(s->secend - s->plrend);
     yt_randn(s,&rchrg,wrprg);
     newsc = rchrg;
     if (rnd(s) > 0.95f) {
          rchrg = (FLOAT)s->xansec;
     }
     rchrg = sadd(smul((FLOAT)stars,4.0f),sint(smul(rnd(s),4.0f)));
     if (rchrg > s->workn) {
          rchrg = s->workn;
     }
     s->fg = 2;
     yt_blank(s);
     yt_blank(s);
     if (stars >= 31) {
          rchrg = s->workn;
          yt_alert(s,Y0150);
          s->fg = 1;
          yt_blank(s);
          yt_hline(s,Y0151);
          yt_blank(s);
          yt_line(s,Y0152);
          for (pausn = 1 ; pausn <= 5 ; pausn++) {
               yt_sound(s,5);
          }
          yt_blank(s);
          yt_line(s,Y0153,strs(newsc));
     }
     else {
          yt_sound(s,1);
          yt_line(s,Y0154);
          yt_line(s,Y0155,strs(newsc),strs(rchrg));
     }
     s->rec.plr.sector = newsc;
     s->rec.plr.turns = ssub(s->workn,rchrg);
     put_player(s,s->me);
     s->shpsec[IDX(s->me)] = (LONG)newsc;
}

VOID
yt_xanhq(                              /* Xannor HQ destroyed bonus          */
YTSES *s)
{
     LONG beepn;
     FLOAT bonus;
     CHAR congr[LINSIZ];
     CHAR txlin[LINSIZ];

     s->fg = 7;
     yt_hqtext(s);
     yt_put(s,Y0156);
     yt_pause(s,99.0f);
     yt_blank(s);
     s->blink = 1;
     yt_hline(s,Y0157);
     s->kbuff[0] = '\0';
     bonus = 1000000.0f;
     yt_addcr(s,bonus);
     for (beepn = 1 ; beepn <= 3 ; beepn++) {
          yt_sound(s,2);
     }
     ytu_copy(txlin,sizeof(txlin),
          "*****************************************************************"
          "**************");
     yt_fmt(s,congr,sizeof(congr),Y0158,s->alias);
     yt_newss(s,txlin);
     yt_newss(s,congr);
     yt_newss(s,txlin);
     msg_add(s,-2,-2,txlin);
     msg_add(s,-2,-2,congr);
     msg_add(s,-2,-2,txlin);
     get_sector(s,21);
     s->rec.sec.xanwin = (FLOAT)s->me;
     put_sector(s,21);
}

VOID
yt_plasm(                              /* fire plasma bolts                  */
YTSES *s,
LONG *from,
FLOAT *to,
FLOAT bolts,
LONG merc)
{
     LONG argi2;
     LONG downr;
     LONG found;
     LONG plnum;
     LONG secrc;
     LONG sect;
     LONG shplp;
     LONG tmpcm;
     FLOAT dmgpr;
     FLOAT grfrc;
     FLOAT grorg;
     FLOAT mdest;
     FLOAT mwlos;
     FLOAT n;
     FLOAT prodn[4];
     FLOAT prsum;
     FLOAT sdest;
     FLOAT shlds;
     FLOAT stock[4];
     DOUBLE fdest;
     DOUBLE mwatt;
     DOUBLE tally;
     CHAR bmsg[LINSIZ];
     CHAR defnm[LINSIZ];
     CHAR firer[LINSIZ];
     CHAR pltnm[LINSIZ];

     if (merc != 0) {
          ytu_copy(firer,sizeof(firer),yt_msg(s,Y0159));
     }
     else {
          ytu_copy(firer,sizeof(firer),s->alias);
     }
     mwatt = smul(bolts,2500000.0f);
     mwlos = dtos(mwatt / 50.0);
     yt_blank(s);
     yt_put(s,Y0160);
     yt_blank(s);
     yt_sound(s,4);
     yt_pause(s,1.0f);
     yt_line(s,Y0161,strd(mwatt));
     yt_blank(s);
     yt_pause(s,1.0f);
     for (n = 1.0f ; n <= bolts ; n = sadd(n,1.0f)) {
#ifdef YT_NOLOCAL
          if (yt_more(s) && n < bolts) {
               continue;               /* hundreds would not fit             */
          }
#endif
          yt_line(s,Y0162,strs(n));
          yt_sound(s,7);
     }
     yt_blank(s);
     yt_line(s,Y0163);
     yt_blank(s);
boltgoplotcoursefromorigintotargetsector:
     if (*from == *to) {
          *from = 0;
          s->path[IDX(*from)][1] = scint(*to);
          s->path[sidx(*to)][1] = 0;
     }
     else {
          argi2 = 0;
          yt_pathf(s,*from,(LONG)*to,&argi2);
     }
     sect = *from;
boltsectoradvancealongcourseandlosepower:
     if (*from != sect) {
          mwatt = mwatt - mwlos;
     }
     sect = s->path[IDX(sect)][1];
     if (sect == 0 || mwatt < 1.0) {
          goto boltend;
     }
     yt_line(s,Y0164,strs((FLOAT)sect),strd(dint(mwatt)));
     yt_pause(s,0.5f);
     if (sect == s->hole1 || sect == s->hole2) {
          *from = sect;
          *to = sint(sadd(smul(rnd(s),(FLOAT)(s->secend - s->plrend)),1.0f));
          yt_blank(s);
          yt_alert(s,Y0165,strs((FLOAT)sect),strs(*to));
          yt_blank(s);
          goto boltgoplotcoursefromorigintotargetsector;
     }
     secrc = sect + s->plrend;
     get_record(s,secrc);
     found = 0;
     if (s->rec.sec.mines > 0.0f || s->rec.sec.figs > 0.0f
       || s->rec.sec.planet > 0.0f || s->rec.sec.port > 0.0f) {
          found = 1;
     }
     for (shplp = 2 ; shplp <= s->plrend ; shplp++) {
          if (s->shpsec[IDX(shplp)] == sect) {
               found = 1;
               break;
          }
     }
     if (found == 0) {
          goto boltsectoradvancealongcourseandlosepower;
     }
     if (s->rec.sec.figs > 0.0f) {
          tally = s->rec.sec.figs;
          downr = (LONG)s->rec.sec.figown;
          ytu_copy(defnm,sizeof(defnm),yt_msg(s,Y0054));
          if (downr == -2) {
               ytu_copy(defnm,sizeof(defnm),yt_msg(s,Y0056));
          }
          if (downr > 1) {
               get_player(s,downr);
               ytu_copy(defnm,sizeof(defnm),recname(s));
          }
          if (downr == s->me) {
               ytu_copy(defnm,sizeof(defnm),yt_msg(s,Y0855));
          }
          yt_hline(s,Y0114,strs((FLOAT)sect),defnm,strd(tally));
          s->hi = 1;
          yt_sound(s,2);
          fdest = 0.0;
          if (mwatt > 0.0) {
               while (mwatt > 0.0 && fdest < tally) {
                    fdest = dint(mwatt / 5000.0) + fdest + 1.0;
                    mwatt = mwatt - smul(rnd(s),25000.0f);
               }
               if (mwatt < 0.0) {
                    mwatt = 0.0;
               }
               if (fdest > tally) {
                    fdest = tally;
               }
               yt_line(s,Y0166,strd(fdest));
               tally = tally - fdest;
               if (fdest > 9.0) {
                    yt_fmt(s,bmsg,sizeof(bmsg),Y0167,firer,strd(fdest),
                         strs((FLOAT)sect));
                    yt_newss(s,bmsg);
               }
               get_record(s,secrc);
               s->rec.sec.figs = dtos(tally);
               if (tally == 0.0) {
                    s->rec.sec.figs = 0.0f;
                    s->rec.sec.figown = 0.0f;
               }
               put_record(s,secrc);
               if (tally == 0.0 && sect == s->xansec) {
                    yt_xanhq(s);
               }
               if (mwatt < 1.0) {
                    goto boltend;
               }
          }
     }
boltmin:
     get_record(s,secrc);
     tally = s->rec.sec.mines;
     plnum = (LONG)s->rec.sec.planet;
     if (tally > 0.0) {
          yt_sound(s,5);
          yt_fmt(s,bmsg,sizeof(bmsg),Y0168,firer,strs((FLOAT)sect));
          yt_newss(s,bmsg);
          mdest = 0.0f;
          while (mwatt > 0.0 && mdest < tally) {
               mdest = dtos(mdest + dintq(mwatt,1000000L) + 1.0);
               mwatt = mwatt - smul(rnd(s),25000.0f);
          }
          if (mwatt < 0.0) {
               mwatt = 0.0;
          }
          if (mdest > tally) {
               mdest = dtos(tally);
          }
          yt_fmt(s,bmsg,sizeof(bmsg),Y0169,strs(mdest),strs((FLOAT)sect));
          yt_news(s,Y0121,firer,bmsg);
          yt_hline(s,Y0122,bmsg);
          get_record(s,secrc);
          s->rec.sec.mines = dtos(tally - mdest);
          put_record(s,secrc);
          if (mwatt < 1.0) {
               goto boltend;
          }
     }
     for (shplp = 2 ; shplp <= s->plrend ; shplp++) {
          if (s->shpsec[IDX(shplp)] == sect && mwatt > 0.0) {
               get_player(s,shplp);
               tally = s->rec.plr.figs;
               shlds = s->rec.plr.shields;
               tmpcm = s->fg;
               s->fg = 5;
               yt_sound(s,2);
               fdest = 0.0;
               while (mwatt > 0.0 && fdest < tally) {
                    fdest = dint(mwatt / 5000.0) + fdest + 1.0;
                    mwatt = mwatt - smul(rnd(s),25000.0f);
               }
               sdest = 0.0f;
               while (mwatt > 0.0 && sdest < shlds) {
                    sdest = dtos(sdest + dint(mwatt / 10000.0) + 1.0);
                    mwatt = mwatt - smul(rnd(s),25000.0f);
               }
               if (fdest > tally) {
                    fdest = tally;
               }
               if (sdest > shlds) {
                    sdest = shlds;
               }
               tally = tally - fdest;
               shlds = ssub(shlds,sdest);
               get_player(s,shplp);
               yt_fmt(s,bmsg,sizeof(bmsg),Y0170,recname(s),strs((FLOAT)sect));
               yt_news(s,Y0121,firer,bmsg);
               yt_hline(s,Y0122,bmsg);
               yt_fmt(s,bmsg,sizeof(bmsg),Y0123,strs(shlds),strd(fdest));
               yt_newss(s,bmsg);
               yt_hlines(s,bmsg);
               s->fg = tmpcm;
               if (shlds < 1.0f) {
                    s->target = shplp;
                    get_player(s,s->target);
                    if (s->target != s->me) {
                         yt_fmt(s,bmsg,sizeof(bmsg),Y0124,recname(s));
                    }
                    else {
                         ytu_copy(bmsg,sizeof(bmsg),yt_msg(s,Y0171));
                    }
                    tmpcm = (LONG)s->rec.plr.mines;
                    s->rec.plr.mines = 0.0f;
                    s->rec.plr.scanner = 0.0f;
                    put_player(s,s->target);
                    s->blink = 1;
                    yt_hlines(s,bmsg);
                    if (tmpcm != 0) {
                         s->blink = 1;
                         yt_hline(s,Y0125,recname(s));
                         get_record(s,secrc);
                         s->rec.sec.mines = sadd(s->rec.sec.mines,
                              (FLOAT)tmpcm);
                         put_record(s,secrc);
                    }
                    if (s->target != s->me) {
                         yt_shpdn(s,s->target,s->me);
                         yt_sound(s,3);
                         yt_salvg(s,s->target,s->me);
                    }
                    else {
                         s->killed = TRUE;
                         s->shpsec[IDX(s->me)] = 0;
                    }
                    if (mwatt > 0.0 && tmpcm > 0) {
                         goto boltmin;
                    }
               }
               else {
                    get_player(s,shplp);
                    s->rec.plr.shields = shlds;
                    s->rec.plr.figs = dtos(tally);
                    put_player(s,shplp);
               }
               if (mwatt < 1.0) {
                    goto boltend;
               }
          }
     }
     if (mwatt > 0.0 && plnum != 0) {
          memset(prodn,0,sizeof(prodn));
          memset(stock,0,sizeof(stock));
          yt_ldpln(s,plnum);
          get_planet(s,plnum);
          prodn[1] = s->rec.pln.prod[0];
          prodn[2] = s->rec.pln.prod[1];
          prodn[3] = s->rec.pln.prod[2];
          stock[1] = s->rec.pln.stock[0];
          stock[2] = s->rec.pln.stock[1];
          stock[3] = s->rec.pln.stock[2];
          ytu_copy(pltnm,sizeof(pltnm),recname(s));
          grfrc = s->rec.pln.forces;
          grorg = grfrc;
          yt_fmt(s,bmsg,sizeof(bmsg),Y0172,pltnm,strs((FLOAT)sect));
          yt_line(s,Y0122,bmsg);
          yt_news(s,Y0121,firer,bmsg);
          yt_sound(s,2);
          prsum = sadd(sadd(prodn[1],prodn[2]),prodn[3]);
          while ((s->prod[1] > 0.0f || prodn[2] > 0.0f || prodn[3] > 0.0f)
            && mwatt > 0.0) {
               dmgpr = dtos(mwatt * 0.000004);
               grfrc = ssub(grfrc,dmgpr);
               prodn[1] = ssub(prodn[1],dmgpr);
               prodn[2] = ssub(prodn[2],dmgpr);
               prodn[3] = ssub(prodn[3],dmgpr);
               mwatt = mwatt - smul(rnd(s),25000.0f);
          }
          for (n = 1.0f ; n <= 3.0f ; n = sadd(n,1.0f)) {
               if (prodn[sidx(n)] < 0.0f) {
                    prodn[sidx(n)] = 0.0f;
               }
               if (stock[sidx(n)] > smul(prodn[sidx(n)],10.0f)) {
                    stock[sidx(n)] = smul(prodn[sidx(n)],10.0f);
               }
          }
          n = sadd(sadd(prodn[1],prodn[2]),prodn[3]);
          yt_fmt(s,bmsg,sizeof(bmsg),Y0129,strs(ssub(prsum,n)),strs(n));
          yt_lines(s,bmsg);
          yt_newss(s,bmsg);
          get_planet(s,plnum);
          s->rec.pln.prod[0] = prodn[1];
          s->rec.pln.prod[1] = prodn[2];
          s->rec.pln.prod[2] = prodn[3];
          s->rec.pln.stock[0] = stock[1];
          s->rec.pln.stock[1] = stock[2];
          s->rec.pln.stock[2] = stock[3];
          grfrc = sint(grfrc);
          if (grfrc < 1.0f) {
               grfrc = 0.0f;
               s->rec.pln.owner = 0.0f;
          }
          s->rec.pln.forces = grfrc;
          put_planet(s,plnum);
          if (prodn[1] == 0.0f && prodn[2] == 0.0f && prodn[3] == 0.0f) {
               get_planet(s,plnum);
               s->rec.pln.namlen = 0.0f;
               put_planet(s,plnum);
               get_sector(s,sect);
               s->rec.sec.planet = 0.0f;
               put_sector(s,sect);
               ytu_copy(bmsg,sizeof(bmsg),yt_msg(s,Y0130));
               yt_lines(s,bmsg);
               yt_sound(s,3);
               yt_newss(s,bmsg);
          }
          else if (grorg != 0.0f) {
               yt_fmt(s,bmsg,sizeof(bmsg),Y0173,strs(ssub(grorg,grfrc)),
                    strs(grfrc));
               yt_lines(s,bmsg);
               yt_newss(s,bmsg);
          }
          if (mwatt < 1.0) {
               goto boltend;
          }
     }
     if (mwatt > 0.0) {
          goto boltsectoradvancealongcourseandlosepower;
     }
boltend:
     yt_blank(s);
     yt_line(s,Y0174);
     yt_blank(s);
}

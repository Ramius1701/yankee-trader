/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTENG.C - The engine and the table of states.                          *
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

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "YTENG.H"
#include "YTDATA.H"
#include "YTGAME.H"
#include "YTPLAT.H"
#include "YTSTATE.H"

/* ---- The engine: states, output queue, typed input ---------------------- */

#define PAGELEN 23                     /* lines before the page prompt       */
#define CTRL_R  18
#define CTRL_X  24
#define KEYCR   13
#define KEYBS   8

/*--- running the game ------------------------------------------------------*/

VOID
yt_start(                              /* fresh session                      */
YTSES *s)
{
     SHORT i;
     FLOAT span,base;

     s->seed = YTRND_START;
     for (i = 1 ; i <= 3 ; i++) {      /* prices: 20, 30, 40 less and more   */
          base = (FLOAT)(10 + 10 * i);
          span = i == 1 ? 5.0f : i == 2 ? 7.0f : 10.0f;
          base = ssub(base,smul(rnd(s),span));
          s->baspri[i] = sadd(base,smul(rnd(s),span));
     }
     yt_randomize(s);
     ytu_copy(s->versn,sizeof(s->versn),yt_msg(s,Y0747));
     for (i = 0 ; i < 9 ; i++) {
          ytu_copy(s->itname[i + 1],sizeof(s->itname[0]),
               yt_msg(s,(SHORT)(Y0748 + i)));
     }
     s->st = S_START;
     s->kind = K_STATE;
     s->waiting = FALSE;
     s->exiting = FALSE;
     yterr = 0;
}

SHORT
go(                                    /* next state                         */
YTSES *s,
SHORT st)
{
     s->st = st;
     return st;
}

SHORT
yt_run(                                /* run until input is wanted          */
YTSES *s)
{
     SHORT r;

     while (!s->exiting) {
          if (yterr != 0) {
               yt_trap(s);
               s->waiting = FALSE;
          }
          if (s->waiting) {
               return YT_WAIT;
          }
          r = yt_state[s->st].run(s);
          if (r < 0 && yterr == 0 && !s->exiting) {
               return r;
          }
     }
     return YT_EXIT;
}


SHORT
yt_ask(                                /* wait for input, go on at st        */
YTSES *s,
SHORT st)
{
     s->st = st;
     s->kind = yt_state[st].kind;
     s->waiting = TRUE;
     return YT_WAIT;
}

SHORT
yt_askyn(                              /* yes or no question                 */
YTSES *s,
SHORT st,
SHORT id,
...)
{
     va_list ap;

     va_start(ap,id);
     yt_vfmt(s->ynprm,sizeof(s->ynprm),yt_msg(s,id),ap);
     va_end(ap);
     yt_puts(s,s->ynprm);
     yt_ask(s,st);
     s->kind = K_YN;
     return YT_WAIT;
}

SHORT
yt_yield(                              /* let the host run, go on at st      */
YTSES *s,
SHORT st)
{
     s->st = st;
     return YT_YIELD;
}

SHORT
yt_exit(                               /* end of the session                 */
YTSES *s)
{
     s->exiting = TRUE;
     return YT_EXIT;
}

SHORT
yt_trap(                               /* arithmetic error in the game       */
YTSES *s)
{
     SHORT err;

     err = yterr;
     yterr = 0;
     if (err == YTE_ILLEGAL || err == YTE_OVERFLOW || err == YTE_TYPE) {
          return go(s,S_SEC_ENTER);    /* back to the sector display         */
     }
     yt_fatal(s,err);
     return YT_EXIT;
}

SHORT
yt_abort(                              /* leave what is going on             */
YTSES *s)
{
     if (s->showfp != NULL) {
          fil_close(s);
     }
     s->kbuff[0] = '\0';
     s->qhead = 0;
     s->qtail = 0;
     s->qlast = 0;
     s->gates = 0;
     s->waiting = FALSE;
     return go(s,S_SEC_ENTER);
}

VOID
yt_fatal(                              /* log an error and end the session   */
YTSES *s,
SHORT err)
{
     if (s->exiting) {
          return;
     }
     yt_fmt(s,s->io,sizeof(s->io),
          Y0001,
          strs(0.0f),strs((FLOAT)err),yt_date(s),yt_time(s));
     yt_says(s,s->io);
     log_error(s->io);
     s->exiting = TRUE;
}

GBOOL
yt_more(                               /* host must show the output first    */
YTSES *s)
{
     return s->gates > 0 || (USHORT)(s->qtail - s->qhead) > QUESIZ / 4;
}

/*--- output queue ----------------------------------------------------------*/

static VOID
column(                                /* follow the local cursor            */
YTSES *s,
const CHAR *text)
{
     for ( ; *text != '\0' ; text++) {
          if (*text == '\r' || *text == '\n') {
               s->col = 1;
          }
          else if (*text != '\007' && ++s->col > 80) {
               s->col = 1;
          }
     }
}

#ifdef YT_NOLOCAL
static GBOOL
addtext(                               /* to the last item in the queue      */
YTSES *s,
const CHAR *text)
{
     YTQHDR h;
     USHORT n;
     CHAR *at;

     if (s->qlast == 0) {
          return FALSE;
     }
     at = s->que + s->qlast - 1;
     memcpy(&h,at,sizeof(h));
     n = (USHORT)strlen(text);
     if (h.len + n > LINSIZ || n > QUESIZ - s->qtail) {
          return FALSE;
     }
     h.len += n;
     memcpy(at,&h,sizeof(h));
     memcpy(s->que + s->qtail - 1,text,n + 1);      /* over the old end      */
     s->qtail += n;
     return TRUE;
}
#endif

VOID
yt_emit(                               /* one item for the screens           */
YTSES *s,
SHORT what,
SHORT num,
FLOAT secs,
const CHAR *text)
{
     USHORT len,need;
     YTQHDR h;
     YTQNUM n;

     if (s->exiting) {
          return;
     }
     if (s->ldisp) {
          if (what == YQ_TEXT || what == YQ_LOCAL) {
               column(s,text);
          }
          else if (what == YQ_LINE || what == YQ_EMIT) {
               s->col = 1;
          }
          else if (what == YQ_COLUMN) {
               s->col = num;
          }
          else if (what == YQ_BACK && s->col > 1) {
               s->col--;
          }
     }
     if (s->perform != NULL) {
          s->perform(s,what,num,secs,text);
          return;
     }
#ifdef YT_NOLOCAL
     if (what == YQ_LOCAL || what == YQ_COLOR || what == YQ_PLAY
       || what == YQ_BACK || what == YQ_ANSEND || what == YQ_STATUS
       || what == YQ_CLOCK || what == YQ_COLUMN) {
          return;
     }
     if (what == YQ_TEXT || what == YQ_REMOTE) {
          if (text[0] == '\0' || addtext(s,text)) {
               return;
          }
          what = YQ_REMOTE;
     }
#endif
     len = text[0] == '\0' ? 0 : (USHORT)(strlen(text) + 1);
     h.what = (UCHAR)what;
     h.more = (UCHAR)(num != 0 || secs != 0.0f);
     h.len = len;
     n.num = num;
     n.secs = secs;
     need = (USHORT)(sizeof(h) + (h.more ? sizeof(n) : 0) + len);
     if (need > QUESIZ - s->qtail) {
          memmove(s->que,s->que + s->qhead,s->qtail - s->qhead);
          s->qtail -= s->qhead;
          s->qhead = 0;
          s->qlast = 0;
          if (need > QUESIZ - s->qtail) {
               s->qlost++;
               return;
          }
     }
     s->qlast = (USHORT)(what == YQ_REMOTE ? s->qtail + 1 : 0);
     memcpy(s->que + s->qtail,&h,sizeof(h));
     s->qtail += (USHORT)sizeof(h);
     if (h.more) {
          memcpy(s->que + s->qtail,&n,sizeof(n));
          s->qtail += (USHORT)sizeof(n);
     }
     memcpy(s->que + s->qtail,text,len);
     s->qtail += len;
}

GBOOL
yt_next(                               /* take one item from the queue       */
YTSES *s,
YTITEM *q)
{
     YTQHDR h;
     YTQNUM n;

     if (s->qhead >= s->qtail) {
          s->qhead = 0;
          s->qtail = 0;
          s->qlast = 0;
          return FALSE;
     }
     if (s->qlast == s->qhead + 1) {
          s->qlast = 0;
     }
     memcpy(&h,s->que + s->qhead,sizeof(h));
     s->qhead += (USHORT)sizeof(h);
     n.num = 0;
     n.secs = 0.0f;
     if (h.more) {
          memcpy(&n,s->que + s->qhead,sizeof(n));
          s->qhead += (USHORT)sizeof(n);
     }
     q->what = h.what;
     q->num = n.num;
     q->secs = n.secs;
     q->text = h.len != 0 ? s->que + s->qhead : "";
     s->qhead += h.len;
     return TRUE;
}

/*--- typed input -----------------------------------------------------------*/

GBOOL
yt_line_begin(                         /* start of an input line             */
YTSES *s)
{
     s->nstop = 0;
     s->inbuf[0] = '\0';
     s->lncnt = 0;
     s->stopq = FALSE;
     return yt_line_ahead(s);
}

GBOOL
yt_line_ahead(                         /* take what was typed ahead          */
YTSES *s)
{
     CHAR ch;

     while (s->kbuff[0] != '\0') {
          ch = s->kbuff[0];
          memmove(s->kbuff,s->kbuff + 1,strlen(s->kbuff));
          if (ch != CTRL_R && yt_line_key(s,(SHORT)(UCHAR)ch)) {
               return TRUE;
          }
     }
     return FALSE;
}

GBOOL
yt_line_key(                           /* one key, TRUE: line complete       */
YTSES *s,
SHORT ch)
{
     CHAR one[2];
     SHORT n;

     n = ytu_len(s->inbuf);
     if (ch == CTRL_R) {               /* use the saved command again        */
          s->noeol = TRUE;
          yt_emits(s,s->inbuf);
          ytu_copy(s->inbuf,sizeof(s->inbuf),s->savcmd);
          ch = KEYCR;
     }
     if (ch == KEYCR) {
          s->noeol = FALSE;
          yt_blank(s);
          return TRUE;
     }
     if (ch == KEYBS && n > 0) {
          s->inbuf[n - 1] = '\0';
          yt_emit(s,YQ_REMOTE,0,0.0f,"\b \b");
          yt_emit(s,YQ_BACK,1,0.0f,"");
          return FALSE;
     }
     if (ch < ' ' || ch > 127 || n >= INBSIZ - 2) {
          return FALSE;
     }
     one[0] = (CHAR)ch;
     one[1] = '\0';
     yt_emit(s,YQ_TEXT,0,0.0f,one);
     ytu_copy(s->pend,sizeof(s->pend),one);
     s->noeol = TRUE;
     ytu_cat(s->inbuf,sizeof(s->inbuf),one);
     return FALSE;
}

VOID
yt_line_set(                           /* the line, from a host that echoes  */
YTSES *s,                              /*     itself: nothing is shown       */
const CHAR *text)
{
     SHORT n;

     n = ytu_len(s->inbuf);             /* after what yt_line_begin found     */
     for ( ; *text != '\0' && n < INBSIZ - 2 ; text++) {
          if (*text >= ' ') {
               s->inbuf[n++] = *text;
          }
     }
     s->inbuf[n] = '\0';
     s->noeol = FALSE;
}

static VOID
repeat(                                /* handle /R in a line                */
YTSES *s)
{
     SHORT at,n;
     USHORT len,pos;

     ytu_copy(s->work,sizeof(s->work),s->inbuf);
     ytu_upper(s->work);
     at = ytu_instr(1,s->work,"/R");
     if (at == 0) {
          return;
     }
     n = (SHORT)dint(ytu_val(s->work + at + 1));
     s->inbuf[at - 1] = '\0';
     ytu_cat(s->inbuf,sizeof(s->inbuf),";");
     if (n <= 0) {
          return;
     }
     if (n > 10) {
          n = 20;
     }
     len = (USHORT)strlen(s->inbuf);
     s->work[0] = '\0';
     pos = 0;
     for (s->j = 1 ; s->j <= n ; s->j++) {
          if (pos > 500) {
               break;
          }
          ytu_copy(s->work + pos,(USHORT)(sizeof(s->work) - pos),s->inbuf);
          pos += len;
     }
     s->work[pos - 1] = '\0';
     ytu_copy(s->inbuf,sizeof(s->inbuf),s->work);
     ytu_copy(s->savcmd,sizeof(s->savcmd),s->inbuf);
     s->hi = 1;
     yt_para(s,Y0002,
          strs((FLOAT)n));
     yt_pause(s,1.0f);
}

static VOID
lineend(                               /* commands inside a finished line    */
YTSES *s)
{
     SHORT n,at;
     CHAR *p;

     n = ytu_len(s->inbuf);
     if (n > 0 && s->inbuf[n - 1] == '/') {
          s->inbuf[n - 1] = '\0';
          s->kbuff[0] = '\0';
          ytu_copy(s->savcmd,sizeof(s->savcmd),s->inbuf);
          yt_para(s,Y0003);
          yt_pause(s,1.0f);
     }
     repeat(s);
     at = ytu_instr(1,s->inbuf,";");
     if (at != 0) {                    /* the rest is typed ahead            */
          ytu_cat(s->kbuff,sizeof(s->kbuff),s->inbuf + at);
          s->inbuf[at - 1] = '\0';
          for (p = s->kbuff ; *p != '\0' ; p++) {
               if (*p == ';') {
                    *p = '\r';
               }
          }
          ytu_cat(s->kbuff,sizeof(s->kbuff),"\r");
     }
     s->noeol = FALSE;
}

VOID
yt_feed_line(                          /* line for the waiting state         */
YTSES *s)
{
     lineend(s);
     ytu_copy(s->io,sizeof(s->io),s->inbuf);
     if (s->kind != K_LINE) {
          ytu_upper(s->io);
     }
     if (s->kind == K_NOE && ytu_instr(1,s->io,"E") != 0) {
          s->io[0] = '\0';
     }
     if (s->kind == K_YN && s->io[0] != '\0') {
          s->io[1] = '\0';
          if (s->io[0] != 'Y' && s->io[0] != 'N') {
               s->hi = 1;
               s->kbuff[0] = '\0';
               yt_puts(s,s->ynprm);
               return;                 /* ask again                          */
          }
     }
     s->waiting = FALSE;
}

VOID
yt_feed_key(                           /* key for the waiting state          */
YTSES *s,
SHORT ch)
{
     s->key[0] = (CHAR)ch;
     s->key[1] = '\0';
     s->waiting = FALSE;
}

VOID
yt_feed_more(                          /* answer to the page prompt          */
YTSES *s)
{
     if (s->gates > 0) {
          s->gates--;
     }
     lineend(s);
     ytu_upper(s->inbuf);
     s->stopq = strcmp(s->inbuf,"Q") == 0;
     if (strcmp(s->inbuf,"NS") == 0) {
          s->nstop = 1;
          yt_emits(s,yt_msg(s,Y0004));
     }
     if (ytu_instr(1,s->inbuf,"E") != 0) {
          s->stopq = TRUE;
     }
     ytu_copy(s->io,sizeof(s->io),"\r");
}

VOID
yt_typed(                              /* key found while text goes out      */
YTSES *s,
SHORT ch)
{
     CHAR one[2];

     if (ch == CTRL_X) {
          s->inbuf[0] = '\0';
          s->kbuff[0] = '\0';
          s->stopq = TRUE;
     }
     else if ((ch >= ' ' && ch <= 127) || ch == KEYCR) {
          one[0] = (CHAR)ch;
          one[1] = '\0';
          ytu_cat(s->kbuff,sizeof(s->kbuff),one);
     }
}

/*--- lines that count for the page prompt ----------------------------------*/

VOID
yt_emits(                              /* text, new line unless s->noeol     */
YTSES *s,
const CHAR *text)
{
     LONG fg;

     if (text != s->pend) {
          ytu_copy(s->pend,sizeof(s->pend),text);
     }
     yt_emit(s,YQ_POLL,0,0.0f,"");
     yt_setcl(s);
     yt_emit(s,YQ_TEXT,0,0.0f,text);
     if (!s->noeol) {
          yt_emit(s,YQ_EMIT,0,0.0f,"");
     }
     yt_emit(s,YQ_COLOR,7,0.0f,"");
     s->lncnt++;
     if (s->nstop == 0 && s->lncnt >= PAGELEN && !s->noeol) {
          fg = s->fg;
          s->lncnt = 0;
          s->fg = 3;
          s->hi = 1;
          if (s->perform != NULL) {
               s->noeol = TRUE;
               yt_emits(s,yt_msg(s,Y0005));
          }
          s->gates++;
          yt_emit(s,YQ_GATE,0,0.0f,"");
          if (s->perform == NULL) {
               s->hi = 0;
               s->lncnt = 0;
          }
          s->fg = fg;
     }
     s->noeol = FALSE;
}

/* ---- Table of the states ------------------------------------------------ */

const YTSTATE yt_state[S_COUNT] = {
     {NULL,K_STATE},
     {st_map_start,K_STATE},
     {st_map_scan,K_STATE},
     {st_map_more,K_STATE},
     {st_map_morek,K_STATE},
     {st_map_key,K_KEY},
     {st_map_next,K_STATE},
     {st_map_end,K_STATE},
     {st_rad_read,K_STATE},
     {st_rad_loop,K_STATE},
     {st_rad_end,K_STATE},
     {st_rad_pause,K_ANY},
     {st_rad_mark,K_STATE},
     {st_rad_next,K_STATE},
     {st_trd_start,K_STATE},
     {st_trd_loop,K_STATE},
     {st_trd_end,K_STATE},
     {st_trd_near,K_STATE},
     {st_trd_more,K_STATE},
     {st_trd_morek,K_STATE},
     {st_trd_key,K_KEY},
     {st_trd_nxtnr,K_STATE},
     {st_trd_next,K_STATE},
     {st_bye_score,K_STATE},
     {st_bye_end,K_STATE},
     {st_log_open,K_STATE},
     {st_log_opend,K_STATE},
     {st_start,K_STATE},
     {st_log_init,K_STATE},
     {st_log_find,K_STATE},
     {st_log_new,K_STATE},
     {st_log_dead,K_STATE},
     {st_log_ready,K_STATE},
     {st_log_key,K_ANY},
     {st_log_msgs,K_STATE},
     {st_sec_enter,K_STATE},
     {st_sec_fight,K_STATE},
     {st_sec_ask,K_STATE},
     {st_sec_cmd,K_UPPER},
     {st_atk_ask,K_STATE},
     {st_atk_figs,K_NOE},
     {st_atk_round,K_STATE},
     {st_atk_radio,K_STATE},
     {st_atk_yield,K_YN},
     {st_atk_nosur,K_STATE},
     {st_atk_battle,K_STATE},
     {st_atk_loss,K_STATE},
     {st_sec_retrt,K_STATE},
     {st_qui_ask,K_STATE},
     {st_qui_yn,K_YN},
     {st_bri_ask,K_STATE},
     {st_bri_pay,K_NOE},
     {st_sec_drop,K_STATE},
     {st_wrp_ask,K_STATE},
     {st_wrp_yn,K_YN},
     {st_sec_show,K_STATE},
     {st_cmd_ask,K_STATE},
     {st_cmd_cmd,K_UPPER},
     {st_cmd_quit,K_STATE},
     {st_mov_show,K_STATE},
     {st_mov_ask,K_STATE},
     {st_mov_sect,K_NOE},
     {st_mov_warn,K_STATE},
     {st_mov_yn,K_YN},
     {st_mov_check,K_STATE},
     {st_mov_go,K_STATE},
     {st_def_ask,K_STATE},
     {st_def_figs,K_NOE},
     {st_min_cmd,K_STATE},
     {st_min_ask,K_STATE},
     {st_min_count,K_NOE},
     {st_wpn_missl,K_STATE},
     {st_wpn_plasm,K_STATE},
     {st_wpn_ask,K_STATE},
     {st_wpn_sect,K_NOE},
     {st_wpn_count,K_NOE},
     {st_wpn_fire,K_STATE},
     {st_buy_ask,K_STATE},
     {st_buy_yn,K_YN},
     {st_buy_done,K_STATE},
     {st_prt_coll,K_STATE},
     {st_gen_ask,K_STATE},
     {st_gen_yn,K_YN},
     {st_prt_name,K_STATE},
     {st_shp_start,K_STATE},
     {st_shp_loop,K_STATE},
     {st_shp_none,K_STATE},
     {st_shp_yn,K_YN},
     {st_shp_next,K_STATE},
     {st_shp_ask,K_STATE},
     {st_shp_figs,K_NOE},
     {st_ins_ask,K_STATE},
     {st_ins_yn,K_YN},
     {st_ins_end,K_STATE},
     {st_pmv_ask,K_STATE},
     {st_pmv_sect,K_NOE},
     {st_pmv_cost,K_STATE},
     {st_pmv_yn,K_YN},
     {st_pmv_step,K_STATE},
     {st_pmv_moved,K_NONE},
     {st_grn_ask,K_STATE},
     {st_grn_count,K_NOE},
     {st_lnd_start,K_STATE},
     {st_lnd_force,K_YN},
     {st_lnd_buy,K_YN},
     {st_lnd_troop,K_NOE},
     {st_lnd_made,K_STATE},
     {st_pln_land,K_STATE},
     {st_pln_ask,K_STATE},
     {st_pln_cmd,K_UPPER},
     {st_tak_ask,K_STATE},
     {st_tak_count,K_NOE},
     {st_tak_all,K_STATE},
     {st_giv_ask,K_STATE},
     {st_giv_item,K_UPPER},
     {st_giv_count,K_NOE},
     {st_giv_mines,K_STATE},
     {st_bnk_ask,K_STATE},
     {st_bnk_sum,K_NOE},
     {st_rai_ask,K_STATE},
     {st_rai_sum,K_NOE},
     {st_pnm_ask,K_STATE},
     {st_pnm_name,K_LINE},
     {st_pnm_yn,K_YN},
     {st_tea_ask,K_STATE},
     {st_tea_cmd,K_LINE},
     {st_tea_named,K_STATE},
     {st_tea_join,K_NOE},
     {st_tea_quit,K_YN},
     {st_tfr_ask,K_STATE},
     {st_ban_loop,K_STATE},
     {st_ban_none,K_STATE},
     {st_ban_yn,K_YN},
     {st_ban_next,K_STATE},
     {st_ban_out,K_STATE},
     {st_tea_made,K_STATE},
     {st_tea_pass,K_UPPER},
     {st_tfr_figs,K_NOE},
     {st_ban_do,K_STATE},
     {st_ban_save,K_STATE},
     {st_tnm_ask,K_STATE},
     {st_tnm_name,K_LINE},
     {st_tpw_ask,K_STATE},
     {st_tpw_word,K_UPPER},
     {st_doc_start,K_STATE},
     {st_doc_mined,K_STATE},
     {st_doc_sell,K_STATE},
     {st_doc_sold,K_STATE},
     {st_doc_nsell,K_STATE},
     {st_doc_buy,K_STATE},
     {st_doc_end,K_STATE},
     {st_doc_nbuy,K_STATE},
     {st_ear_ask,K_STATE},
     {st_ear_item,K_UPPER},
     {st_hld_ask,K_STATE},
     {st_hld_count,K_NOE},
     {st_fig_ask,K_STATE},
     {st_fig_count,K_NOE},
     {st_lot_start,K_STATE},
     {st_lot_ask,K_STATE},
     {st_lot_num,K_LINE},
     {st_ear_missl,K_STATE},
     {st_clk_ask,K_STATE},
     {st_clk_count,K_NOE},
     {st_ear_scan,K_STATE},
     {st_acl_ask,K_STATE},
     {st_acl_yn,K_YN},
     {st_acl_enter,K_LINE},
     {st_gfo_ask,K_STATE},
     {st_gfo_count,K_NOE},
     {st_shd_ask,K_STATE},
     {st_shd_count,K_NOE},
     {st_spy_ask,K_STATE},
     {st_spy_count,K_NOE},
     {st_spy_loop,K_STATE},
     {st_spy_end,K_STATE},
     {st_spy_where,K_STATE},
     {st_spy_put,K_STATE},
     {st_spy_sect,K_NOE},
     {st_spy_next,K_STATE},
     {st_ear_mines,K_STATE},
     {st_ear_broke,K_STATE},
     {st_tra_start,K_STATE},
     {st_tra_ask,K_STATE},
     {st_tra_count,K_UPPER},
     {st_tra_yn,K_YN},
     {st_com_start,K_STATE},
     {st_com_help,K_STATE},
     {st_com_ask,K_STATE},
     {st_com_cmd,K_UPPER},
     {st_com_ports,K_UPPER},
     {st_avo_loop,K_STATE},
     {st_avo_slot,K_NOE},
     {st_avo_end,K_STATE},
     {st_com_buys,K_UPPER},
     {st_com_map,K_STATE},
     {st_avo_sect,K_NOE},
     {st_new_loop,K_STATE},
     {st_new_show,K_STATE},
     {st_new_day,K_UPPER},
     {st_rep_ask,K_STATE},
     {st_rep_sect,K_LINE},
     {st_pth_ask,K_STATE},
     {st_pth_from,K_NOE},
     {st_pth_askto,K_STATE},
     {st_pth_to,K_NOE},
     {st_pth_cost,K_STATE},
     {st_pth_askap,K_STATE},
     {st_pth_yn,K_YN},
     {st_pth_done,K_STATE},
     {st_sco_ask,K_STATE},
     {st_sco_which,K_UPPER},
     {st_msg_ask,K_STATE},
     {st_msg_who,K_LINE},
     {st_msg_found,K_STATE},
     {st_msg_tune,K_STATE},
     {st_msg_new,K_STATE},
     {st_msg_line,K_STATE},
     {st_msg_wait,K_STATE},
     {st_msg_key,K_KEY},
     {st_msg_menu,K_STATE},
     {st_msg_cmd,K_UPPER},
     {st_msg_abort,K_YN},
     {st_msg_edit,K_NOE},
     {st_msg_end,K_STATE},
     {st_msg_old,K_STATE},
     {st_fnd_start,K_STATE},
     {st_msg_find,K_LINE},
     {st_fnd_loop,K_STATE},
     {st_fnd_none,K_STATE},
     {st_fnd_yn,K_YN},
     {st_fnd_next,K_STATE},
     {st_msg_repl,K_LINE},
     {st_pre_ask,K_STATE},
     {st_msg_check,K_STATE},
     {st_pre_sect,K_NOE},
     {st_msg_save,K_YN},
     {st_pre_again,K_STATE},
     {st_com_findp,K_STATE},
     {st_fgs_loop,K_STATE},
     {st_fgs_next,K_NONE},
     {st_com_end,K_STATE},
     {st_fil_start,K_STATE},
     {st_fil_loop,K_STATE},
     {st_fil_end,K_STATE},
     {st_fil_next,K_NONE},
     {st_fil_none,K_STATE},
     {st_use_turn,K_STATE},
     {st_nam_start,K_STATE},
     {st_nam_ask,K_STATE},
     {st_nam_save,K_STATE},
     {st_nam_name,K_LINE},
     {st_ali_start,K_STATE},
     {st_nam_yn,K_YN},
     {st_nam_retry,K_STATE},
     {st_ali_ask,K_STATE},
     {st_ali_name,K_LINE},
     {st_ali_yn,K_UPPER}
};

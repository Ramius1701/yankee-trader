/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTSTATE.H - The states of the game.                                    *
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

#ifndef YTSTATE_H
#define YTSTATE_H

#include "YTDATA.H"

/* States of the game in the order of the original source                    */

enum {
     S_NONE,
     S_MAP_START,
     S_MAP_SCAN,
     S_MAP_MORE,
     S_MAP_MOREK,
     S_MAP_KEY,
     S_MAP_NEXT,
     S_MAP_END,
     S_RAD_READ,
     S_RAD_LOOP,
     S_RAD_END,
     S_RAD_PAUSE,
     S_RAD_MARK,
     S_RAD_NEXT,
     S_TRD_START,
     S_TRD_LOOP,
     S_TRD_END,
     S_TRD_NEAR,
     S_TRD_MORE,
     S_TRD_MOREK,
     S_TRD_KEY,
     S_TRD_NXTNR,
     S_TRD_NEXT,
     S_BYE_SCORE,
     S_BYE_END,
     S_LOG_OPEN,
     S_LOG_OPEND,
     S_START,
     S_LOG_INIT,
     S_LOG_FIND,
     S_LOG_NEW,
     S_LOG_DEAD,
     S_LOG_READY,
     S_LOG_KEY,
     S_LOG_MSGS,
     S_SEC_ENTER,
     S_SEC_FIGHT,
     S_SEC_ASK,
     S_SEC_CMD,
     S_ATK_ASK,
     S_ATK_FIGS,
     S_ATK_ROUND,
     S_ATK_RADIO,
     S_ATK_YIELD,
     S_ATK_NOSUR,
     S_ATK_BATTLE,
     S_ATK_LOSS,
     S_SEC_RETRT,
     S_QUI_ASK,
     S_QUI_YN,
     S_BRI_ASK,
     S_BRI_PAY,
     S_SEC_DROP,
     S_WRP_ASK,
     S_WRP_YN,
     S_SEC_SHOW,
     S_CMD_ASK,
     S_CMD_CMD,
     S_CMD_QUIT,
     S_MOV_SHOW,
     S_MOV_ASK,
     S_MOV_SECT,
     S_MOV_WARN,
     S_MOV_YN,
     S_MOV_CHECK,
     S_MOV_GO,
     S_DEF_ASK,
     S_DEF_FIGS,
     S_MIN_CMD,
     S_MIN_ASK,
     S_MIN_COUNT,
     S_WPN_MISSL,
     S_WPN_PLASM,
     S_WPN_ASK,
     S_WPN_SECT,
     S_WPN_COUNT,
     S_WPN_FIRE,
     S_BUY_ASK,
     S_BUY_YN,
     S_BUY_DONE,
     S_PRT_COLL,
     S_GEN_ASK,
     S_GEN_YN,
     S_PRT_NAME,
     S_SHP_START,
     S_SHP_LOOP,
     S_SHP_NONE,
     S_SHP_YN,
     S_SHP_NEXT,
     S_SHP_ASK,
     S_SHP_FIGS,
     S_INS_ASK,
     S_INS_YN,
     S_INS_END,
     S_PMV_ASK,
     S_PMV_SECT,
     S_PMV_COST,
     S_PMV_YN,
     S_PMV_STEP,
     S_PMV_MOVED,
     S_GRN_ASK,
     S_GRN_COUNT,
     S_LND_START,
     S_LND_FORCE,
     S_LND_BUY,
     S_LND_TROOP,
     S_LND_MADE,
     S_PLN_LAND,
     S_PLN_ASK,
     S_PLN_CMD,
     S_TAK_ASK,
     S_TAK_COUNT,
     S_TAK_ALL,
     S_GIV_ASK,
     S_GIV_ITEM,
     S_GIV_COUNT,
     S_GIV_MINES,
     S_BNK_ASK,
     S_BNK_SUM,
     S_RAI_ASK,
     S_RAI_SUM,
     S_PNM_ASK,
     S_PNM_NAME,
     S_PNM_YN,
     S_TEA_ASK,
     S_TEA_CMD,
     S_TEA_NAMED,
     S_TEA_JOIN,
     S_TEA_QUIT,
     S_TFR_ASK,
     S_BAN_LOOP,
     S_BAN_NONE,
     S_BAN_YN,
     S_BAN_NEXT,
     S_BAN_OUT,
     S_TEA_MADE,
     S_TEA_PASS,
     S_TFR_FIGS,
     S_BAN_DO,
     S_BAN_SAVE,
     S_TNM_ASK,
     S_TNM_NAME,
     S_TPW_ASK,
     S_TPW_WORD,
     S_DOC_START,
     S_DOC_MINED,
     S_DOC_SELL,
     S_DOC_SOLD,
     S_DOC_NSELL,
     S_DOC_BUY,
     S_DOC_END,
     S_DOC_NBUY,
     S_EAR_ASK,
     S_EAR_ITEM,
     S_HLD_ASK,
     S_HLD_COUNT,
     S_FIG_ASK,
     S_FIG_COUNT,
     S_LOT_START,
     S_LOT_ASK,
     S_LOT_NUM,
     S_EAR_MISSL,
     S_CLK_ASK,
     S_CLK_COUNT,
     S_EAR_SCAN,
     S_ACL_ASK,
     S_ACL_YN,
     S_ACL_ENTER,
     S_GFO_ASK,
     S_GFO_COUNT,
     S_SHD_ASK,
     S_SHD_COUNT,
     S_SPY_ASK,
     S_SPY_COUNT,
     S_SPY_LOOP,
     S_SPY_END,
     S_SPY_WHERE,
     S_SPY_PUT,
     S_SPY_SECT,
     S_SPY_NEXT,
     S_EAR_MINES,
     S_EAR_BROKE,
     S_TRA_START,
     S_TRA_ASK,
     S_TRA_COUNT,
     S_TRA_YN,
     S_COM_START,
     S_COM_HELP,
     S_COM_ASK,
     S_COM_CMD,
     S_COM_PORTS,
     S_AVO_LOOP,
     S_AVO_SLOT,
     S_AVO_END,
     S_COM_BUYS,
     S_COM_MAP,
     S_AVO_SECT,
     S_NEW_LOOP,
     S_NEW_SHOW,
     S_NEW_DAY,
     S_REP_ASK,
     S_REP_SECT,
     S_PTH_ASK,
     S_PTH_FROM,
     S_PTH_ASKTO,
     S_PTH_TO,
     S_PTH_COST,
     S_PTH_ASKAP,
     S_PTH_YN,
     S_PTH_DONE,
     S_SCO_ASK,
     S_SCO_WHICH,
     S_MSG_ASK,
     S_MSG_WHO,
     S_MSG_FOUND,
     S_MSG_TUNE,
     S_MSG_NEW,
     S_MSG_LINE,
     S_MSG_WAIT,
     S_MSG_KEY,
     S_MSG_MENU,
     S_MSG_CMD,
     S_MSG_ABORT,
     S_MSG_EDIT,
     S_MSG_END,
     S_MSG_OLD,
     S_FND_START,
     S_MSG_FIND,
     S_FND_LOOP,
     S_FND_NONE,
     S_FND_YN,
     S_FND_NEXT,
     S_MSG_REPL,
     S_PRE_ASK,
     S_MSG_CHECK,
     S_PRE_SECT,
     S_MSG_SAVE,
     S_PRE_AGAIN,
     S_COM_FINDP,
     S_FGS_LOOP,
     S_FGS_NEXT,
     S_COM_END,
     S_FIL_START,
     S_FIL_LOOP,
     S_FIL_END,
     S_FIL_NEXT,
     S_FIL_NONE,
     S_USE_TURN,
     S_NAM_START,
     S_NAM_ASK,
     S_NAM_SAVE,
     S_NAM_NAME,
     S_ALI_START,
     S_NAM_YN,
     S_NAM_RETRY,
     S_ALI_ASK,
     S_ALI_NAME,
     S_ALI_YN,
     S_COUNT
};

typedef struct {
     SHORT (*run)(YTSES *s);           /* the code of the state              */
     SHORT kind;                       /* input it starts with, K_ code      */
} YTSTATE;

extern const YTSTATE yt_state[S_COUNT];

SHORT st_map_start(YTSES *s);
SHORT st_map_scan(YTSES *s);
SHORT st_map_more(YTSES *s);
SHORT st_map_morek(YTSES *s);
SHORT st_map_key(YTSES *s);
SHORT st_map_next(YTSES *s);
SHORT st_map_end(YTSES *s);
SHORT st_rad_read(YTSES *s);
SHORT st_rad_loop(YTSES *s);
SHORT st_rad_end(YTSES *s);
SHORT st_rad_pause(YTSES *s);
SHORT st_rad_mark(YTSES *s);
SHORT st_rad_next(YTSES *s);
SHORT st_trd_start(YTSES *s);
SHORT st_trd_loop(YTSES *s);
SHORT st_trd_end(YTSES *s);
SHORT st_trd_near(YTSES *s);
SHORT st_trd_more(YTSES *s);
SHORT st_trd_morek(YTSES *s);
SHORT st_trd_key(YTSES *s);
SHORT st_trd_nxtnr(YTSES *s);
SHORT st_trd_next(YTSES *s);
SHORT st_bye_score(YTSES *s);
SHORT st_bye_end(YTSES *s);
SHORT st_log_open(YTSES *s);
SHORT st_log_opend(YTSES *s);
SHORT st_start(YTSES *s);
SHORT st_log_init(YTSES *s);
SHORT st_log_find(YTSES *s);
SHORT st_log_new(YTSES *s);
SHORT st_log_dead(YTSES *s);
SHORT st_log_ready(YTSES *s);
SHORT st_log_key(YTSES *s);
SHORT st_log_msgs(YTSES *s);
SHORT st_sec_enter(YTSES *s);
SHORT st_sec_fight(YTSES *s);
SHORT st_sec_ask(YTSES *s);
SHORT st_sec_cmd(YTSES *s);
SHORT st_atk_ask(YTSES *s);
SHORT st_atk_figs(YTSES *s);
SHORT st_atk_round(YTSES *s);
SHORT st_atk_radio(YTSES *s);
SHORT st_atk_yield(YTSES *s);
SHORT st_atk_nosur(YTSES *s);
SHORT st_atk_battle(YTSES *s);
SHORT st_atk_loss(YTSES *s);
SHORT st_sec_retrt(YTSES *s);
SHORT st_qui_ask(YTSES *s);
SHORT st_qui_yn(YTSES *s);
SHORT st_bri_ask(YTSES *s);
SHORT st_bri_pay(YTSES *s);
SHORT st_sec_drop(YTSES *s);
SHORT st_wrp_ask(YTSES *s);
SHORT st_wrp_yn(YTSES *s);
SHORT st_sec_show(YTSES *s);
SHORT st_cmd_ask(YTSES *s);
SHORT st_cmd_cmd(YTSES *s);
SHORT st_cmd_quit(YTSES *s);
SHORT st_mov_show(YTSES *s);
SHORT st_mov_ask(YTSES *s);
SHORT st_mov_sect(YTSES *s);
SHORT st_mov_warn(YTSES *s);
SHORT st_mov_yn(YTSES *s);
SHORT st_mov_check(YTSES *s);
SHORT st_mov_go(YTSES *s);
SHORT st_def_ask(YTSES *s);
SHORT st_def_figs(YTSES *s);
SHORT st_min_cmd(YTSES *s);
SHORT st_min_ask(YTSES *s);
SHORT st_min_count(YTSES *s);
SHORT st_wpn_missl(YTSES *s);
SHORT st_wpn_plasm(YTSES *s);
SHORT st_wpn_ask(YTSES *s);
SHORT st_wpn_sect(YTSES *s);
SHORT st_wpn_count(YTSES *s);
SHORT st_wpn_fire(YTSES *s);
SHORT st_buy_ask(YTSES *s);
SHORT st_buy_yn(YTSES *s);
SHORT st_buy_done(YTSES *s);
SHORT st_prt_coll(YTSES *s);
SHORT st_gen_ask(YTSES *s);
SHORT st_gen_yn(YTSES *s);
SHORT st_prt_name(YTSES *s);
SHORT st_shp_start(YTSES *s);
SHORT st_shp_loop(YTSES *s);
SHORT st_shp_none(YTSES *s);
SHORT st_shp_yn(YTSES *s);
SHORT st_shp_next(YTSES *s);
SHORT st_shp_ask(YTSES *s);
SHORT st_shp_figs(YTSES *s);
SHORT st_ins_ask(YTSES *s);
SHORT st_ins_yn(YTSES *s);
SHORT st_ins_end(YTSES *s);
SHORT st_pmv_ask(YTSES *s);
SHORT st_pmv_sect(YTSES *s);
SHORT st_pmv_cost(YTSES *s);
SHORT st_pmv_yn(YTSES *s);
SHORT st_pmv_step(YTSES *s);
SHORT st_pmv_moved(YTSES *s);
SHORT st_grn_ask(YTSES *s);
SHORT st_grn_count(YTSES *s);
SHORT st_lnd_start(YTSES *s);
SHORT st_lnd_force(YTSES *s);
SHORT st_lnd_buy(YTSES *s);
SHORT st_lnd_troop(YTSES *s);
SHORT st_lnd_made(YTSES *s);
SHORT st_pln_land(YTSES *s);
SHORT st_pln_ask(YTSES *s);
SHORT st_pln_cmd(YTSES *s);
SHORT st_tak_ask(YTSES *s);
SHORT st_tak_count(YTSES *s);
SHORT st_tak_all(YTSES *s);
SHORT st_giv_ask(YTSES *s);
SHORT st_giv_item(YTSES *s);
SHORT st_giv_count(YTSES *s);
SHORT st_giv_mines(YTSES *s);
SHORT st_bnk_ask(YTSES *s);
SHORT st_bnk_sum(YTSES *s);
SHORT st_rai_ask(YTSES *s);
SHORT st_rai_sum(YTSES *s);
SHORT st_pnm_ask(YTSES *s);
SHORT st_pnm_name(YTSES *s);
SHORT st_pnm_yn(YTSES *s);
SHORT st_tea_ask(YTSES *s);
SHORT st_tea_cmd(YTSES *s);
SHORT st_tea_named(YTSES *s);
SHORT st_tea_join(YTSES *s);
SHORT st_tea_quit(YTSES *s);
SHORT st_tfr_ask(YTSES *s);
SHORT st_ban_loop(YTSES *s);
SHORT st_ban_none(YTSES *s);
SHORT st_ban_yn(YTSES *s);
SHORT st_ban_next(YTSES *s);
SHORT st_ban_out(YTSES *s);
SHORT st_tea_made(YTSES *s);
SHORT st_tea_pass(YTSES *s);
SHORT st_tfr_figs(YTSES *s);
SHORT st_ban_do(YTSES *s);
SHORT st_ban_save(YTSES *s);
SHORT st_tnm_ask(YTSES *s);
SHORT st_tnm_name(YTSES *s);
SHORT st_tpw_ask(YTSES *s);
SHORT st_tpw_word(YTSES *s);
SHORT st_doc_start(YTSES *s);
SHORT st_doc_mined(YTSES *s);
SHORT st_doc_sell(YTSES *s);
SHORT st_doc_sold(YTSES *s);
SHORT st_doc_nsell(YTSES *s);
SHORT st_doc_buy(YTSES *s);
SHORT st_doc_end(YTSES *s);
SHORT st_doc_nbuy(YTSES *s);
SHORT st_ear_ask(YTSES *s);
SHORT st_ear_item(YTSES *s);
SHORT st_hld_ask(YTSES *s);
SHORT st_hld_count(YTSES *s);
SHORT st_fig_ask(YTSES *s);
SHORT st_fig_count(YTSES *s);
SHORT st_lot_start(YTSES *s);
SHORT st_lot_ask(YTSES *s);
SHORT st_lot_num(YTSES *s);
SHORT st_ear_missl(YTSES *s);
SHORT st_clk_ask(YTSES *s);
SHORT st_clk_count(YTSES *s);
SHORT st_ear_scan(YTSES *s);
SHORT st_acl_ask(YTSES *s);
SHORT st_acl_yn(YTSES *s);
SHORT st_acl_enter(YTSES *s);
SHORT st_gfo_ask(YTSES *s);
SHORT st_gfo_count(YTSES *s);
SHORT st_shd_ask(YTSES *s);
SHORT st_shd_count(YTSES *s);
SHORT st_spy_ask(YTSES *s);
SHORT st_spy_count(YTSES *s);
SHORT st_spy_loop(YTSES *s);
SHORT st_spy_end(YTSES *s);
SHORT st_spy_where(YTSES *s);
SHORT st_spy_put(YTSES *s);
SHORT st_spy_sect(YTSES *s);
SHORT st_spy_next(YTSES *s);
SHORT st_ear_mines(YTSES *s);
SHORT st_ear_broke(YTSES *s);
SHORT st_tra_start(YTSES *s);
SHORT st_tra_ask(YTSES *s);
SHORT st_tra_count(YTSES *s);
SHORT st_tra_yn(YTSES *s);
SHORT st_com_start(YTSES *s);
SHORT st_com_help(YTSES *s);
SHORT st_com_ask(YTSES *s);
SHORT st_com_cmd(YTSES *s);
SHORT st_com_ports(YTSES *s);
SHORT st_avo_loop(YTSES *s);
SHORT st_avo_slot(YTSES *s);
SHORT st_avo_end(YTSES *s);
SHORT st_com_buys(YTSES *s);
SHORT st_com_map(YTSES *s);
SHORT st_avo_sect(YTSES *s);
SHORT st_new_loop(YTSES *s);
SHORT st_new_show(YTSES *s);
SHORT st_new_day(YTSES *s);
SHORT st_rep_ask(YTSES *s);
SHORT st_rep_sect(YTSES *s);
SHORT st_pth_ask(YTSES *s);
SHORT st_pth_from(YTSES *s);
SHORT st_pth_askto(YTSES *s);
SHORT st_pth_to(YTSES *s);
SHORT st_pth_cost(YTSES *s);
SHORT st_pth_askap(YTSES *s);
SHORT st_pth_yn(YTSES *s);
SHORT st_pth_done(YTSES *s);
SHORT st_sco_ask(YTSES *s);
SHORT st_sco_which(YTSES *s);
SHORT st_msg_ask(YTSES *s);
SHORT st_msg_who(YTSES *s);
SHORT st_msg_found(YTSES *s);
SHORT st_msg_tune(YTSES *s);
SHORT st_msg_new(YTSES *s);
SHORT st_msg_line(YTSES *s);
SHORT st_msg_wait(YTSES *s);
SHORT st_msg_key(YTSES *s);
SHORT st_msg_menu(YTSES *s);
SHORT st_msg_cmd(YTSES *s);
SHORT st_msg_abort(YTSES *s);
SHORT st_msg_edit(YTSES *s);
SHORT st_msg_end(YTSES *s);
SHORT st_msg_old(YTSES *s);
SHORT st_fnd_start(YTSES *s);
SHORT st_msg_find(YTSES *s);
SHORT st_fnd_loop(YTSES *s);
SHORT st_fnd_none(YTSES *s);
SHORT st_fnd_yn(YTSES *s);
SHORT st_fnd_next(YTSES *s);
SHORT st_msg_repl(YTSES *s);
SHORT st_pre_ask(YTSES *s);
SHORT st_msg_check(YTSES *s);
SHORT st_pre_sect(YTSES *s);
SHORT st_msg_save(YTSES *s);
SHORT st_pre_again(YTSES *s);
SHORT st_com_findp(YTSES *s);
SHORT st_fgs_loop(YTSES *s);
SHORT st_fgs_next(YTSES *s);
SHORT st_com_end(YTSES *s);
SHORT st_fil_start(YTSES *s);
SHORT st_fil_loop(YTSES *s);
SHORT st_fil_end(YTSES *s);
SHORT st_fil_next(YTSES *s);
SHORT st_fil_none(YTSES *s);
SHORT st_use_turn(YTSES *s);
SHORT st_nam_start(YTSES *s);
SHORT st_nam_ask(YTSES *s);
SHORT st_nam_save(YTSES *s);
SHORT st_nam_name(YTSES *s);
SHORT st_ali_start(YTSES *s);
SHORT st_nam_yn(YTSES *s);
SHORT st_nam_retry(YTSES *s);
SHORT st_ali_ask(YTSES *s);
SHORT st_ali_name(YTSES *s);
SHORT st_ali_yn(YTSES *s);

#endif                                 /* YTSTATE_H                          */

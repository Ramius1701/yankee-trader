/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTPLAT.H - What each platform supplies.                                *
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

#ifndef YTPLAT_H
#define YTPLAT_H

#include <stdio.h>
#include "YTDROP.H"

/* What each platform supplies.  The game itself uses only the clock and     */
/* plat_open; the rest is for the door host (YTHOST.C).                      */

#define PLAT_READ   0                  /* must exist                         */
#define PLAT_RDWR   1                  /* made when it does not exist        */
#define PLAT_WRITE  2                  /* always new                         */

FILE *plat_open(const CHAR *name,SHORT mode);
VOID plat_kill(const CHAR *name);
VOID plat_rename(const CHAR *from,const CHAR *to);
FLOAT plat_timer(VOID);                /* seconds since midnight             */
VOID plat_date(CHAR *buf);             /* mm-dd-yyyy                         */
VOID plat_time(CHAR *buf);             /* hh:mm:ss                           */

/* Start and end of the door                                                 */

const CHAR *plat_usage(VOID);          /* command line, for the help text    */
VOID plat_option(const CHAR *arg);     /* a word after the drop file         */
GBOOL plat_start(const YTDROP *d,GBOOL *local);      /* connect to the caller*/
VOID plat_stop(VOID);
GBOOL plat_lock(const CHAR *name);     /* FALSE: another copy is running     */

/* Keys.  Function keys come back as PLAT_F1 + n - 1.                        */

#define PLAT_LOCAL  0                  /* src: this machine's keyboard       */
#define PLAT_REMOTE 1                  /* src: the caller                    */
#define PLAT_F1     0x100

SHORT plat_key(SHORT ms,SHORT *src);   /* wait up to ms, -1 = none           */
GBOOL plat_typed(SHORT src);           /* a key there?  Local: takes it      */
VOID plat_idle(VOID);                  /* give time away                     */

/* The caller                                                                */

GBOOL plat_carrier(VOID);
VOID plat_out(const CHAR *buf,USHORT n);

/* The local screen, rows and columns from 1                                 */

GBOOL plat_screen(VOID);               /* is there one?                      */
VOID plat_lout(const CHAR *buf,USHORT n);
VOID plat_lattr(SHORT fg,SHORT bg);    /* fg 0-15, 16 more = blinking        */
VOID plat_lgoto(SHORT row,SHORT col);
VOID plat_lpos(SHORT *row,SHORT *col);
VOID plat_lclear(VOID);
VOID plat_ansi(const CHAR *buf,USHORT n);    /* text with ANSI sequences     */
VOID plat_play(const CHAR *tune);
VOID plat_beep(VOID);

/* A plain console, for the utilities                                        */

VOID plat_conput(const CHAR *text);
SHORT plat_conkey(VOID);               /* wait for a key, -1 = end of input  */
GBOOL plat_conline(CHAR *buf,USHORT size);   /* line, FALSE = end        */
VOID plat_concls(VOID);
GBOOL plat_rundoor(const CHAR *drop);  /* run the game, FALSE = failed      */
VOID plat_concol(SHORT fg);            /* text colour 0-15, -1 = as before   */

#endif                                 /* YTPLAT_H                           */

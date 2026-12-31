/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    PLATVT.H - Keys and screen on a terminal.                              *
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

#ifndef PLATVT_H
#define PLATVT_H

#include "YTTYPES.H"

#define VT_KEYS 1024                   /* keys waiting, per side             */

typedef struct {                       /* keys waiting                       */
     SHORT key[VT_KEYS];
     USHORT head;
     USHORT tail;
     SHORT esc;                        /* escape sequence: characters so far */
     CHAR seq[8];
     GBOOL aftercr;
} VTKEYS;

extern VTKEYS vt_here,vt_away;         /* this terminal, the caller          */
extern GBOOL vt_screen;                /* there is a local screen            */
extern GBOOL vt_sock;                  /* the caller is a socket: telnet     */

VOID vt_addkey(VTKEYS *k,SHORT ch);
VOID vt_caller(UCHAR ch);              /* a byte from the caller             */
VOID vt_local(UCHAR ch);               /* a byte from this terminal          */
VOID vt_open(SHORT rows);              /* there is a terminal: its height    */
VOID vt_close(VOID);
VOID vt_text(const CHAR *text);

/* Supplied by the platform's file                                           */

VOID vt_look(SHORT ms);                /* take what was typed, wait up to ms */
VOID vt_show(const CHAR *buf,USHORT n);     /* UTF-8 to this terminal        */
VOID vt_send(const CHAR *buf,USHORT n);     /* to the caller                 */

#endif                                 /* PLATVT_H                           */

/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTDROP.H - Drop files.                                                 *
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

#ifndef YTDROP_H
#define YTDROP_H

#include "YTTYPES.H"

#define DROPLEN 256

/* Who is calling, and how, from the drop file of the BBS.                   */

typedef struct {
     CHAR bbs[DROPLEN];                /* name of the BBS                    */
     CHAR sysfst[DROPLEN];             /* sysop                              */
     CHAR syslst[DROPLEN];
     CHAR first[DROPLEN];              /* caller                             */
     CHAR last[DROPLEN];
     CHAR parity[DROPLEN];             /* line 5 of DORINFO.DEF              */
     CHAR tleft[DROPLEN];              /* minutes left                       */
     SHORT ansi;                       /* 1: caller has ANSI colour          */
     SHORT port;                       /* COM port, 0 = local                */
     LONG baud;                        /* 0 = not given                      */
     GBOOL sock;                       /* handle below is a socket           */
     LONG handle;
} YTDROP;

/* DOOR32.SYS and DOOR.SYS go by their names, anything else is read as a     */
/* DORINFO.DEF.  FALSE: file missing or too short.                           */

GBOOL drop_read(const CHAR *path,YTDROP *d);

#endif                                 /* YTDROP_H                           */

/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    PLATDOS.H - Parts of the DOS door.                                     *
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

#ifndef PLATDOS_H
#define PLATDOS_H

#include "YTTYPES.H"

/* The serial port: UART.C drives the chip, FOSSIL.C a FOSSIL driver.        */

typedef struct {
     GBOOL (*start)(SHORT port,SHORT lcr);   /* FALSE: not there             */
     VOID (*stop)(VOID);               /* leaves DTR up                      */
     GBOOL (*carrier)(VOID);
     SHORT (*get)(VOID);               /* a character, -1 = none             */
     GBOOL (*waiting)(VOID);
     GBOOL (*put)(UCHAR ch);           /* FALSE: no room yet                 */
     GBOOL (*empty)(VOID);             /* all has been sent                  */
} SERIAL;

extern const SERIAL uart,fossil;

/* Music in the background, TUNE.C                                           */

VOID tune_play(const CHAR *tune);
VOID tune_stop(VOID);

#endif                                 /* PLATDOS_H                          */

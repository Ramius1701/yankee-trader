/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    FOSSIL.C - Serial port through a FOSSIL driver.                        *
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

#include <dos.h>
#include "PLATDOS.H"

#define SIGN    0x1954                 /* at entry point + 6, and from init  */

static SHORT port;                     /* 0 = COM1                           */

static USHORT
call(                                  /* function, returns AX               */
UCHAR func,
UCHAR al)
{
     union REGS r;

     r.h.ah = func;
     r.h.al = al;
     r.x.bx = 0;
     r.x.dx = (USHORT)port;
     int86(0x14,&r,&r);
     return r.x.ax;
}

static GBOOL
start(                                 /* speed and format stay as they are  */
SHORT num,
SHORT lcr)
{
     USHORT __far *vec;
     USHORT __far *sign;

     (VOID)lcr;
     vec = (USHORT __far *)MK_FP(0,0x14 * 4);
     sign = (USHORT __far *)MK_FP(vec[1],vec[0] + 6);
     if ((vec[0] == 0 && vec[1] == 0) || *sign != SIGN) {
          return FALSE;
     }
     port = (SHORT)(num - 1);
     return call(4,0) == SIGN;
}

static VOID
stop(VOID)                             /* DTR stays as it is                 */
{
     call(5,0);
}

static GBOOL
carrier(VOID)
{
     return (call(3,0) & 0x0080) != 0;
}

static GBOOL
waiting(VOID)
{
     return (call(3,0) & 0x0100) != 0;
}

static SHORT
get(VOID)
{
     return (SHORT)(waiting() ? call(2,0) & 0xFF : -1);
}

static GBOOL
put(
UCHAR ch)
{
     return call(0x0B,ch) == 1;
}

static GBOOL
empty(VOID)
{
     return (call(3,0) & 0x4000) != 0;
}

const SERIAL fossil = {start,stop,carrier,get,waiting,put,empty};

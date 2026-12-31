/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    UART.C - Serial port, COM1 to COM4, by interrupt.                      *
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

#include <conio.h>
#include <dos.h>
#include "PLATDOS.H"

#define RXSIZE  8192                   /* received, not yet read             */

#define DATA    0                      /* registers, from the base           */
#define IER     1
#define IIR     2
#define LCR     3
#define MCR     4
#define LSR     5
#define MSR     6

#define PICCMD  0x20
#define PICMASK 0x21

static USHORT base;
static USHORT irq;
static volatile UCHAR buf[RXSIZE];
static volatile USHORT head,tail;
static UCHAR oldier,oldlcr,oldmcr,oldmask;
static GBOOL usects;                   /* the modem uses CTS                 */
static VOID (__interrupt __far *oldvec)();

static VOID __interrupt __far
received(VOID)
{
     USHORT next;
     UCHAR ch;

     while (inp(base + LSR) & 1) {
          ch = (UCHAR)inp(base + DATA);
          next = (tail + 1) % RXSIZE;
          if (next != head) {
               buf[tail] = ch;
               tail = next;
          }
     }
     inp(base + IIR);
     outp(PICCMD,0x20);
}

static GBOOL
start(                                 /* the speed stays as it is           */
SHORT port,
SHORT lcr)
{
     static const USHORT addr[4] = {0x3F8,0x2F8,0x3E8,0x2E8};

     if (port < 1 || port > 4) {
          return FALSE;
     }
     base = addr[port - 1];
     irq = port == 1 || port == 3 ? 4 : 3;
     oldier = (UCHAR)inp(base + IER);
     oldlcr = (UCHAR)inp(base + LCR);
     oldmcr = (UCHAR)inp(base + MCR);
     if (oldlcr == 0xFF && inp(base + LSR) == 0xFF) {
          return FALSE;                /* nothing at this address            */
     }
     head = tail = 0;
     _disable();
     oldvec = _dos_getvect(8 + irq);
     _dos_setvect(8 + irq,received);
     outp(base + LCR,lcr);
     outp(base + MCR,0x0B);            /* DTR, RTS, interrupt on             */
     oldmask = (UCHAR)inp(PICMASK);
     outp(PICMASK,oldmask & ~(1 << irq));
     inp(base + DATA);
     inp(base + LSR);
     usects = (inp(base + MSR) & 0x10) != 0;
     outp(base + IER,1);
     _enable();
     return TRUE;
}

static VOID
stop(VOID)
{
     _disable();
     outp(base + IER,oldier);
     outp(PICMASK,(inp(PICMASK) & ~(1 << irq)) | (oldmask & (1 << irq)));
     outp(base + MCR,oldmcr | 1);      /* DTR up: the caller stays           */
     outp(base + LCR,oldlcr & 0x7F);
     _dos_setvect(8 + irq,oldvec);
     _enable();
}

static GBOOL
carrier(VOID)
{
     return (inp(base + MSR) & 0x80) != 0;
}

static GBOOL
waiting(VOID)
{
     return head != tail;
}

static SHORT
get(VOID)
{
     SHORT ch;

     if (head == tail) {
          return -1;
     }
     ch = buf[head];
     head = (head + 1) % RXSIZE;
     return ch;
}

static GBOOL
put(
UCHAR ch)
{
     if ((inp(base + LSR) & 0x20) == 0
       || (usects && (inp(base + MSR) & 0x10) == 0)) {
          return FALSE;
     }
     outp(base + DATA,ch);
     return TRUE;
}

static GBOOL
empty(VOID)
{
     return (inp(base + LSR) & 0x40) != 0;
}

const SERIAL uart = {start,stop,carrier,get,waiting,put,empty};

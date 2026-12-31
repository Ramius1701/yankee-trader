/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    PLATWIN.C - The door on Windows.                                       *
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <io.h>
#include <winsock2.h>
#include <windows.h>
#include "YTUTIL.H"
#include "YTPLAT.H"
#include "PLATVT.H"

/* The caller is a socket handed over by the BBS (DOOR32.SYS), or the person */
/* at this console.  The local screen is the console window, if there is one.*/

#define SLICE   10                     /* ms between looks at the keyboard   */

static SOCKET caller = INVALID_SOCKET;
static GBOOL gone;                     /* caller hung up                     */
static HANDLE conin,conout;
static DWORD inmode,outmode;           /* console as it was                  */
static UINT outcp;
static volatile LONG hangup;           /* window closed                      */
static volatile LONG ended;

/*--- start and end ---------------------------------------------------------*/

const CHAR *
plat_usage(VOID)
{
     return "YT DROPFILE [-nolock]\n"
            "  DROPFILE  DORINFO1.DEF, DOOR.SYS or DOOR32.SYS\n"
            "  -nolock   allow more than one copy at a time";
}

VOID
plat_option(                           /* no more options here               */
const CHAR *arg)
{
     (VOID)arg;
}

static BOOL WINAPI
onclose(                               /* window closed, Windows ends        */
DWORD type)
{
     INT i;

     if (type == CTRL_C_EVENT || type == CTRL_BREAK_EVENT) {
          return TRUE;
     }
     hangup = 1;
     for (i = 0 ; i < 80 && !ended ; i++) {
          Sleep(50);                   /* the game saves, then ends          */
     }
     return TRUE;
}

VOID
vt_show(
const CHAR *buf,
USHORT n)
{
     DWORD done;

     WriteFile(conout,buf,n,&done,NULL);
}

VOID
vt_send(
const CHAR *buf,
USHORT n)
{
     fd_set fds;
     struct timeval tv;
     INT r;

     while (n > 0 && !gone && caller != INVALID_SOCKET) {
          r = send(caller,buf,n,0);
          if (r > 0) {
               buf += r;
               n = (USHORT)(n - r);
          }
          else if (r < 0 && WSAGetLastError() == WSAEWOULDBLOCK) {
               FD_ZERO(&fds);
               FD_SET(caller,&fds);
               tv.tv_sec = 30;
               tv.tv_usec = 0;
               if (select(0,NULL,&fds,NULL,&tv) <= 0) {
                    gone = TRUE;
               }
          }
          else {
               gone = TRUE;
          }
     }
}

static GBOOL
console(VOID)                          /* take over the console              */
{
     CONSOLE_SCREEN_BUFFER_INFO info;

     conin = GetStdHandle(STD_INPUT_HANDLE);
     conout = GetStdHandle(STD_OUTPUT_HANDLE);
     if (!GetConsoleMode(conin,&inmode) || !GetConsoleMode(conout,&outmode)
       || !SetConsoleMode(conout,ENABLE_PROCESSED_OUTPUT
          | ENABLE_WRAP_AT_EOL_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING
          | DISABLE_NEWLINE_AUTO_RETURN)) {
          return FALSE;
     }
     SetConsoleMode(conin,ENABLE_EXTENDED_FLAGS);
     outcp = GetConsoleOutputCP();
     SetConsoleOutputCP(CP_UTF8);
     vt_open((SHORT)(GetConsoleScreenBufferInfo(conout,&info)
          ? info.srWindow.Bottom - info.srWindow.Top + 1 : 0));
     return TRUE;
}

GBOOL
plat_start(
const YTDROP *d,
GBOOL *local)
{
     WSADATA wsa;
     GBOOL ok;

     *local = FALSE;
     SetConsoleCtrlHandler(onclose,TRUE);
     if (d->sock) {
          if (WSAStartup(MAKEWORD(2,2),&wsa) != 0) {
               fprintf(stderr,"Windows sockets are not available.\n");
               return FALSE;
          }
          caller = (SOCKET)(ULONG)d->handle;
          vt_sock = TRUE;
     }
     else if (d->port != 0) {
          fprintf(stderr,"This drop file is for a caller on a serial port.  "
               "Use DOOR32.SYS.\n");
          return FALSE;
     }
     else {
          *local = TRUE;
     }
     ok = console();
     if (*local && !ok) {
          fprintf(stderr,"A local game needs a console window.\n");
          return FALSE;
     }
     return TRUE;
}

VOID
plat_stop(VOID)
{
     if (vt_screen) {
          vt_close();
          SetConsoleOutputCP(outcp);
          SetConsoleMode(conout,outmode);
          SetConsoleMode(conin,inmode);
     }
     ended = 1;
}

/*--- clock -----------------------------------------------------------------*/

FLOAT
plat_timer(VOID)
{
     SYSTEMTIME t;

     GetLocalTime(&t);
     return (FLOAT)(t.wHour * 3600.0 + t.wMinute * 60 + t.wSecond
          + t.wMilliseconds / 10 / 100.0);
}

VOID
plat_date(
CHAR *buf)
{
     SYSTEMTIME t;

     GetLocalTime(&t);
     sprintf(buf,"%02d-%02d-%04d",t.wMonth % 100,t.wDay % 100,
          t.wYear % 10000);
}

VOID
plat_time(
CHAR *buf)
{
     SYSTEMTIME t;

     GetLocalTime(&t);
     sprintf(buf,"%02d:%02d:%02d",t.wHour % 100,t.wMinute % 100,
          t.wSecond % 100);
}

/*--- files -----------------------------------------------------------------*/

FILE *
plat_open(
const CHAR *name,
SHORT mode)
{
     FILE *fp;

     if (mode == PLAT_WRITE) {
          return fopen(name,"w+b");
     }
     if (mode == PLAT_READ) {
          return fopen(name,"rb");
     }
     fp = fopen(name,"r+b");
     if (fp == NULL && GetFileAttributesA(name) == INVALID_FILE_ATTRIBUTES) {
          fp = fopen(name,"w+b");
     }
     return fp;
}

VOID
plat_kill(                             /* delete a file                      */
const CHAR *name)
{
     remove(name);
}

VOID
plat_rename(
const CHAR *from,
const CHAR *to)
{
     rename(from,to);
}

GBOOL
plat_lock(                             /* held until the program ends        */
const CHAR *name)
{
     return CreateFileA(name,GENERIC_READ | GENERIC_WRITE,0,NULL,OPEN_ALWAYS,
          FILE_ATTRIBUTE_NORMAL,NULL) != INVALID_HANDLE_VALUE
          || GetLastError() != ERROR_SHARING_VIOLATION;
}

/*--- keys ------------------------------------------------------------------*/

static VOID
keyboard(VOID)                         /* what was typed at this console     */
{
     INPUT_RECORD rec;
     KEY_EVENT_RECORD *k;
     DWORD n;
     WORD i;

     while (GetNumberOfConsoleInputEvents(conin,&n) && n > 0
       && ReadConsoleInputA(conin,&rec,1,&n) && n > 0) {
          k = &rec.Event.KeyEvent;
          if (rec.EventType != KEY_EVENT || !k->bKeyDown) {
               continue;
          }
          for (i = 0 ; i < k->wRepeatCount ; i++) {
               if (k->wVirtualKeyCode >= VK_F1
                 && k->wVirtualKeyCode <= VK_F10) {
                    vt_addkey(&vt_here,
                         (SHORT)(PLAT_F1 + k->wVirtualKeyCode - VK_F1));
               }
               else if (k->uChar.AsciiChar != '\0') {
                    vt_addkey(&vt_here,(SHORT)(UCHAR)k->uChar.AsciiChar);
               }
          }
     }
}

static VOID
network(                               /* what the caller sent               */
SHORT ms)
{
     fd_set fds;
     struct timeval tv;
     CHAR buf[256];
     INT n,i;

     FD_ZERO(&fds);
     FD_SET(caller,&fds);
     tv.tv_sec = 0;
     tv.tv_usec = ms * 1000L;
     n = select(0,&fds,NULL,NULL,&tv);
     if (n == 0) {
          return;
     }
     n = n < 0 ? 0 : recv(caller,buf,sizeof(buf),0);
     if (n == 0 || (n < 0 && WSAGetLastError() != WSAEWOULDBLOCK)) {
          gone = TRUE;
     }
     for (i = 0 ; i < n ; i++) {
          vt_caller((UCHAR)buf[i]);
     }
}

VOID
vt_look(                               /* take what was typed                */
SHORT ms)
{
     SHORT now;

     do {
          now = (SHORT)(ms > SLICE ? SLICE : ms);
          ms = (SHORT)(ms - now);
          if (hangup) {
               gone = TRUE;
          }
          if (!gone && caller != INVALID_SOCKET) {
               network(now);
          }
          else if (now > 0) {
               Sleep(now);
          }
          if (vt_screen) {
               keyboard();
          }
     } while (ms > 0 && !gone && vt_here.head == vt_here.tail
       && vt_away.head == vt_away.tail);
}

VOID
plat_idle(VOID)
{
     Sleep(20);
}

/*--- caller ----------------------------------------------------------------*/

GBOOL
plat_carrier(VOID)
{
     vt_look(0);
     return !gone;
}

/*--- plain console, for the utilities --------------------------------------*/

VOID
plat_conput(
const CHAR *text)
{
     fputs(text,stdout);
}

SHORT
plat_conkey(VOID)
{
     INT c;

     fflush(stdout);
     if (_isatty(0)) {
          c = _getch();
          if (c == 0 || c == 0xE0) {   /* function and cursor keys           */
               _getch();
               c = 0;
          }
     }
     else {
          c = getchar();
     }
     return (SHORT)(c == EOF ? -1 : c == '\n' ? '\r' : c);
}

GBOOL
plat_conline(
CHAR *buf,
USHORT size)
{
     return fgets(buf,(INT)size,stdin) != NULL;
}

VOID
plat_concls(VOID)
{
     CONSOLE_SCREEN_BUFFER_INFO info;
     HANDLE con;
     COORD top;
     DWORD n,done;

     fflush(stdout);
     con = GetStdHandle(STD_OUTPUT_HANDLE);
     if (GetConsoleScreenBufferInfo(con,&info)) {
          top.X = top.Y = 0;
          n = (DWORD)info.dwSize.X * (DWORD)info.dwSize.Y;
          FillConsoleOutputCharacterA(con,' ',n,top,&done);
          FillConsoleOutputAttribute(con,info.wAttributes,n,top,&done);
          SetConsoleCursorPosition(con,top);
     }
}

VOID
plat_concol(
SHORT fg)
{
     static WORD before;
     static GBOOL known;
     CONSOLE_SCREEN_BUFFER_INFO info;
     HANDLE con;

     fflush(stdout);
     con = GetStdHandle(STD_OUTPUT_HANDLE);
     if (!GetConsoleScreenBufferInfo(con,&info)) {
          return;
     }
     if (!known) {
          before = info.wAttributes;
          known = TRUE;
     }
     SetConsoleTextAttribute(con,(WORD)(fg < 0 ? before : fg & 15));
}

GBOOL
plat_rundoor(
const CHAR *drop)
{
     CHAR line[80];

     sprintf(line,"YT.EXE %.60s",drop);
     return system(line) == 0;
}

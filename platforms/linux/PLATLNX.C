/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    PLATLNX.C - The door on Linux.                                         *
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
#include <errno.h>
#include <poll.h>
#include <signal.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/time.h>
#include "YTUTIL.H"
#include "YTPLAT.H"
#include "PLATVT.H"

/* The caller is a socket handed over by the BBS (DOOR32.SYS), or standard   */
/* input and output (-stdio), or the person at this terminal.  The local     */
/* screen is the terminal, if there is one and the caller does not use it.   */

static INT infd = -1;                  /* caller                             */
static INT outfd = -1;
static GBOOL usestdio;                 /* -stdio                             */
static GBOOL gone;                     /* caller hung up                     */
static struct termios saved;
static INT savfd = -1;                 /* terminal to put back               */
static volatile sig_atomic_t hangup;

/*--- start and end ---------------------------------------------------------*/

const CHAR *
plat_usage(VOID)
{
     return "YT DROPFILE [-stdio] [-nolock]\n"
            "  DROPFILE  DORINFO1.DEF, DOOR.SYS or DOOR32.SYS\n"
            "  -stdio    the caller is on standard input and output\n"
            "  -nolock   allow more than one copy at a time";
}

VOID
plat_option(
const CHAR *arg)
{
     if (strcmp(arg,"-stdio") == 0) {
          usestdio = TRUE;
     }
}

static VOID
onhangup(
INT sig)
{
     (VOID)sig;
     hangup = 1;
}

static VOID
rawmode(                               /* keys one by one, not echoed        */
INT fd)
{
     struct termios t;

     if (!isatty(fd) || tcgetattr(fd,&saved) != 0) {
          return;
     }
     savfd = fd;
     t = saved;
     t.c_iflag &= (tcflag_t)~(BRKINT | ICRNL | INLCR | IGNCR | ISTRIP | IXON);
     t.c_oflag &= (tcflag_t)~OPOST;
     t.c_lflag &= (tcflag_t)~(ECHO | ICANON | IEXTEN | ISIG);
     t.c_cflag |= CS8;
     t.c_cc[VMIN] = 1;
     t.c_cc[VTIME] = 0;
     tcsetattr(fd,TCSAFLUSH,&t);
}

static VOID
put(                                   /* all of it to a descriptor          */
INT fd,
const CHAR *buf,
size_t n)
{
     ssize_t r;
     struct pollfd p;

     while (n > 0) {
          r = write(fd,buf,n);
          if (r > 0) {
               buf += r;
               n -= (size_t)r;
          }
          else if (r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
               p.fd = fd;
               p.events = POLLOUT;
               if (poll(&p,1,30000) <= 0) {
                    gone = gone || fd == outfd;
                    return;
               }
          }
          else if (r < 0 && errno == EINTR && !hangup) {
               continue;
          }
          else {
               gone = gone || fd == outfd;
               return;
          }
     }
}

VOID
vt_show(                               /* to this terminal                   */
const CHAR *buf,
USHORT n)
{
     put(STDOUT_FILENO,buf,n);
}

VOID
vt_send(                               /* to the caller                      */
const CHAR *buf,
USHORT n)
{
     if (!gone && outfd >= 0) {
          put(outfd,buf,n);
     }
}

GBOOL
plat_start(
const YTDROP *d,
GBOOL *local)
{
     struct winsize ws;
     struct sigaction sa;
     GBOOL tty;

     memset(&sa,0,sizeof(sa));
     sa.sa_handler = SIG_IGN;
     sigaction(SIGPIPE,&sa,NULL);
     sa.sa_handler = onhangup;
     sigaction(SIGHUP,&sa,NULL);
     sigaction(SIGTERM,&sa,NULL);
     *local = FALSE;
     if (usestdio) {
          infd = STDIN_FILENO;
          outfd = STDOUT_FILENO;
          rawmode(infd);
          return TRUE;
     }
     if (d->sock) {
          infd = outfd = (INT)d->handle;
          vt_sock = TRUE;
     }
     else if (d->port != 0) {
          fprintf(stderr,"This drop file is for a caller on a serial port.  "
               "Use DOOR32.SYS, or -stdio.\n");
          return FALSE;
     }
     else {
          *local = TRUE;
     }
     tty = isatty(STDOUT_FILENO) && isatty(STDIN_FILENO);
     if (*local && !tty) {
          fprintf(stderr,"A local game needs a terminal.\n");
          return FALSE;
     }
     if (tty) {
          rawmode(STDIN_FILENO);
          vt_open((SHORT)(ioctl(STDOUT_FILENO,TIOCGWINSZ,&ws) != 0 ? 0
               : ws.ws_row));
     }
     return TRUE;
}

VOID
plat_stop(VOID)
{
     vt_close();
     if (savfd >= 0) {
          tcsetattr(savfd,TCSADRAIN,&saved);
          savfd = -1;
     }
}

/*--- clock -----------------------------------------------------------------*/

static struct tm *
clocktm(
LONG *hund)
{
     struct timeval tv;
     time_t t;

     gettimeofday(&tv,NULL);
     t = tv.tv_sec;
     *hund = (LONG)(tv.tv_usec / 10000);
     return localtime(&t);
}

FLOAT
plat_timer(VOID)
{
     struct tm *t;
     LONG hund;

     t = clocktm(&hund);
     return (FLOAT)(t->tm_hour * 3600.0 + t->tm_min * 60 + t->tm_sec
          + hund / 100.0);
}

VOID
plat_date(
CHAR *buf)
{
     struct tm *t;
     LONG hund;

     t = clocktm(&hund);
     sprintf(buf,"%02d-%02d-%04d",(t->tm_mon + 1) % 100,t->tm_mday % 100,
          (t->tm_year + 1900) % 10000);
}

VOID
plat_time(
CHAR *buf)
{
     struct tm *t;
     LONG hund;

     t = clocktm(&hund);
     sprintf(buf,"%02d:%02d:%02d",t->tm_hour % 100,t->tm_min % 100,
          t->tm_sec % 100);
}

/*--- keys ------------------------------------------------------------------*/

VOID
vt_look(                               /* take what was typed                */
SHORT ms)
{
     struct pollfd p[2];
     UCHAR buf[256];
     ssize_t n,i;
     INT np,r;

     np = 0;
     if (infd >= 0 && !gone) {
          p[np].fd = infd;
          p[np++].events = POLLIN;
     }
     if (vt_screen) {
          p[np].fd = STDIN_FILENO;
          p[np++].events = POLLIN;
     }
     if (hangup) {
          gone = TRUE;
          return;
     }
     if (np == 0) {
          return;
     }
     p[0].revents = p[np - 1].revents = 0;
     r = poll(p,(nfds_t)np,ms);
     if (vt_here.esc == 1 && (r <= 0 || p[np - 1].revents == 0) && ms > 0) {
          vt_here.esc = 0;             /* it was the Esc key                 */
          vt_addkey(&vt_here,27);
     }
     if (r <= 0) {
          return;
     }
     if (infd >= 0 && !gone && p[0].revents != 0) {
          n = read(infd,buf,sizeof(buf));
          if (n == 0 || (n < 0 && errno != EAGAIN && errno != EINTR)) {
               gone = TRUE;
          }
          for (i = 0 ; i < n ; i++) {
               vt_caller(buf[i]);
          }
     }
     if (vt_screen && p[np - 1].revents != 0) {
          n = read(STDIN_FILENO,buf,sizeof(buf));
          if (n == 0 || (n < 0 && errno == EIO)) {
               hangup = 1;
          }
          for (i = 0 ; i < n ; i++) {
               vt_local(buf[i]);
          }
     }
}

VOID
plat_idle(VOID)
{
     usleep(20000);
}

/*--- caller ----------------------------------------------------------------*/

GBOOL
plat_carrier(VOID)
{
     if (hangup) {
          gone = TRUE;
     }
     if (infd >= 0 && !gone) {
          vt_look(0);
     }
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
     struct termios old,t;
     GBOOL raw;
     INT c;

     fflush(stdout);
     raw = isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO,&old) == 0;
     if (raw) {
          t = old;
          t.c_lflag &= (tcflag_t)~(ECHO | ICANON);
          tcsetattr(STDIN_FILENO,TCSADRAIN,&t);
     }
     c = getchar();
     if (raw) {
          tcsetattr(STDIN_FILENO,TCSADRAIN,&old);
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
     if (isatty(STDOUT_FILENO)) {
          printf("\033[2J\033[H");
     }
}

VOID
plat_concol(
SHORT fg)
{
     static const CHAR ansi[] = "04261537";

     if (!isatty(STDOUT_FILENO)) {
          return;
     }
     if (fg < 0) {
          printf("\033[0m");
     }
     else {
          printf("\033[0;%d;3%cm",fg > 7 ? 1 : 22,ansi[fg & 7]);
     }
     fflush(stdout);
}

/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    PLATPOS.C - Files on Linux and other POSIX systems.                    *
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
#include <strings.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include "YTUTIL.H"
#include "YTPLAT.H"

/* The game's files are looked up without regard to upper and lower case, as */
/* they come from DOS.  A new file gets an upper case name.                  */

static const CHAR *
actual(                                /* name as it is in the directory     */
const CHAR *name)
{
     static CHAR path[512];
     CHAR *base;
     DIR *dp;
     struct dirent *e;

     ytu_copy(path,sizeof(path),name);
     if (access(path,F_OK) == 0) {
          return path;
     }
     base = strrchr(path,'/');
     if (base == NULL) {
          base = path;
          dp = opendir(".");
     }
     else {
          *base = '\0';
          dp = opendir(base == path ? "/" : path);
          *base++ = '/';
     }
     if (dp != NULL) {
          while ((e = readdir(dp)) != NULL) {
               if (strcasecmp(e->d_name,base) == 0) {
                    strcpy(base,e->d_name);
                    closedir(dp);
                    return path;
               }
          }
          closedir(dp);
     }
     ytu_upper(base);
     return path;
}

FILE *
plat_open(
const CHAR *name,
SHORT mode)
{
     FILE *fp;
     const CHAR *path;

     path = actual(name);
     if (mode == PLAT_WRITE) {
          return fopen(path,"w+b");
     }
     if (mode == PLAT_READ) {
          return fopen(path,"rb");
     }
     fp = fopen(path,"r+b");
     if (fp == NULL && access(path,F_OK) != 0) {
          fp = fopen(path,"w+b");
     }
     return fp;
}

VOID
plat_kill(                             /* delete a file                      */
const CHAR *name)
{
     remove(actual(name));
}

VOID
plat_rename(                           /* the new name is upper case         */
const CHAR *from,
const CHAR *to)
{
     CHAR old[512];

     ytu_copy(old,sizeof(old),actual(from));
     rename(old,to);
}

GBOOL
plat_lock(                             /* held until the program ends        */
const CHAR *name)
{
     struct flock lk;
     INT fd;

     fd = open(actual(name),O_RDWR | O_CREAT,0666);
     if (fd < 0) {
          return TRUE;
     }
     memset(&lk,0,sizeof(lk));
     lk.l_type = F_WRLCK;
     lk.l_whence = SEEK_SET;
     if (fcntl(fd,F_SETLK,&lk) != 0) {
          close(fd);
          return FALSE;
     }
     return TRUE;
}

GBOOL
plat_rundoor(
const CHAR *drop)
{
     CHAR line[80];

     sprintf(line,"./YT %.60s",drop);
     return system(line) == 0;
}

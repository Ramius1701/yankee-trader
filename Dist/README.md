<pre>
      __  __            __                ______               __
      \ \/ /___ _____  / /_____  ___     /_  __/________ _____/ /__  _____
       \  / __ `/ __ \/ //_/ _ \/ _ \     / / / ___/ __ `/ __  / _ \/ ___/
       / / /_/ / / / / ,< /  __/  __/    / / / /  / /_/ / /_/ /  __/ /
      /_/\__,_/_/ /_/_/|_|\___/\___/    /_/ /_/   \__,_/\__,_/\___/_/

                                  Version 3.6
                             By: Alan D. Davenport
                    Copyright (C) 2026 Elwynor Technologies
</pre>

## WHAT IS YANKEE TRADER?

Yankee Trader is a multi-player space trading and combat door game for BBSes,
written by Alan D. Davenport between 1989 and 1994. You start with a small ship
and a few credits, trade ore, organics and equipment between a thousand ports,
and become a trader baron, or somebody's target. There are planets to settle,
teams, mercenaries, spies, and the Xannor, who have a headquarters somewhere
among 3000 sectors.

This is version 3.6 of the game in C, for DOS, Windows (64-bit) and Linux
(x86-64). The game, its texts, its data files and its bugs are those of version
3.6 of 16 March 1994, so a game of the DOS original can be used, and taken
back.

## INSTALLATION AND CONFIGURATION

Unzip the archive of your system into a directory of its own, run YT-INIT to
make a new game, run YTCONFIG to change its settings, and run YTMAINT once a
day. PORT.TXT in each archive tells how to start the door from your BBS.
YTSYSOP.DOC and YTINSTR.DOC are the original manuals.

## DOOR HISTORY

Yankee Trader was written by Alan D. Davenport in QuickBASIC, from 1989 on.
Version 3.6 of March 1994 was the last one. Davenport was part of the 
Trade Wars team prior to Yankee Trader, and created an expanded version 
he called Trade Wars 1000, which increased the number of sectors in the
Trade Wars game to 1000, in 1987. This became Yankee Trader, as this split
from the core Trade Wars led to discord in the Trade Wars community. The
first release under the Yankee Trader name was in 1990. 

Interestingly, Gary Martin's Trade Wars 2002 incorporated many of the
innovations introduced by Yankee Trader. Later, Trade Wars 2002 got a 
Major BBS / Worldgroup release of its own, written by High Velocity Software.

In 2026, Rick Hadsall of Elwynor Technologies converted the QuickBasic to C,
releasing both an updated door version for DOS, Windows, and Linux, and 
a version for The Major BBS v10, Worldgroup 3.2, and Worldgroup 2 DOS.

## LICENSE

This project is licensed under the AGPL v3. Please see the LICENSE file for
more details.

## CONTRIBUTING

We welcome contributions from the community. By contributing, you agree to the
terms outlined in the CONTRIBUTING file.

## COMPILATION

Run these from the top folder.

| System  | Tools            | Commands |
|---------|------------------|----------|
| DOS     | Open Watcom      | cd platforms/dos, then wmake |
| Linux   | gcc and CMake    | cmake -S platforms/linux -B build-linux && cmake --build build-linux |
| Windows | MinGW-w64, CMake | cmake -S platforms/win11 -B build-win -DCMAKE_TOOLCHAIN_FILE=toolchain-mingw-w64.cmake && cmake --build build-win |

Each build makes the game, YT, and its six utility programs. The DOS ones are
left in platforms/dos, the others in the build folder.

The message texts are in platforms/common/msg/YT.MST. After a change there, in
platforms/common run:

    python3 tools/mkmsg.py msg/YT.MST include/YTMSG.H src/YTMSGT.C

## PACKING UP

platforms/package.sh makes the archive of one system from the built programs,
with the files in platforms/common/files and the documents in Dist:

    platforms/package.sh dos|win11|linux PROGRAMFOLDER OUTPUTFOLDER

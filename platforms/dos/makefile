# Yankee Trader for DOS, Open Watcom, large model:  wmake
# Run it here with WATCOM, PATH and INCLUDE set.

C      = ../common
CC     = wcc
# -obmilr is -ox without inlining of functions, which needs more stack than
# there is and has given wrong text
CFLAGS = -q -bt=dos -ml -wx -we -obmilr -s -zc -za99 -fpc -dYT_DOOR16 -i=$(C)/include -i=.
LINK   = wcl -q -bt=dos -ml -k24576

CORE = YTCMD.obj YTDATA.obj YTDBF.obj YTDROP.obj YTENG.obj YTINIT.obj &
       YTMAINT.obj YTMAP.obj YTMISC.obj YTMSGT.obj YTPLN.obj YTPORT.obj &
       YTSECT.obj YTTEAM.obj YTTEXT.obj YTUTIL.obj YTUTIL2.obj YTWAR.obj
PLAT = PLATDOS.obj TUNE.obj UART.obj FOSSIL.obj
ALL  = YT.EXE YT-INIT.EXE RMT-INIT.EXE YTMAINT.EXE PORTNAME.EXE YTCONFIG.EXE &
       LOCAL.EXE

all: $(ALL) .SYMBOLIC

.EXTENSIONS:
.EXTENSIONS: .EXE .obj .C

.C: $(C)/src;$(C)/utils;.

.C.obj:
	$(CC) $(CFLAGS) -fo=$^@ $[@

# a changed header compiles everything again
HDRS = $(C)/include/*.H *.H
PROG = YTHOST.obj YTCON.obj YTCFG.obj YTLOCAL.obj PINIT.obj PREGEN.obj &
       PMAINT.obj PNAME.obj
$(CORE) $(PLAT) $(PROG): $(HDRS)

# interrupt handlers run on any stack
UART.obj: UART.C
	$(CC) $(CFLAGS) -zu -fo=UART.obj UART.C
TUNE.obj: TUNE.C
	$(CC) $(CFLAGS) -zu -fo=TUNE.obj TUNE.C

yt.lib: $(CORE) $(PLAT)
	%create yt.lbc
	@for %f in ($(CORE) $(PLAT)) do @%append yt.lbc +%f
	wlib -q -n -b yt.lib @yt.lbc

YT.EXE: YTHOST.obj yt.lib
	$(LINK) -fe=$@ YTHOST.obj yt.lib
YT-INIT.EXE: PINIT.obj YTCON.obj yt.lib
	$(LINK) -fe=$@ PINIT.obj YTCON.obj yt.lib
RMT-INIT.EXE: PREGEN.obj YTCON.obj yt.lib
	$(LINK) -fe=$@ PREGEN.obj YTCON.obj yt.lib
YTMAINT.EXE: PMAINT.obj YTCON.obj yt.lib
	$(LINK) -fe=$@ PMAINT.obj YTCON.obj yt.lib
PORTNAME.EXE: PNAME.obj YTCON.obj yt.lib
	$(LINK) -fe=$@ PNAME.obj YTCON.obj yt.lib
YTCONFIG.EXE: YTCFG.obj YTCON.obj yt.lib
	$(LINK) -fe=$@ YTCFG.obj YTCON.obj yt.lib
LOCAL.EXE: YTLOCAL.obj YTCON.obj yt.lib
	$(LINK) -fe=$@ YTLOCAL.obj YTCON.obj yt.lib

clean: .SYMBOLIC
	rm -f *.obj *.EXE *.lib *.lbc

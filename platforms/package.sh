#!/bin/bash
# package.sh dos|win11|linux PROGRAMDIR OUTDIR: make the archive of one platform
#   dos     yt36-dos.zip               programs from platforms/dos (wmake)
#   win11   yt36-win64.zip             programs from the cmake build
#   linux   yt36-linux-x86_64.tar.gz   programs from the cmake build
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
KIND=$1
BIN=$2
[ -d "$BIN" ] && [ -n "$3" ] || { sed -n 2,5p "$0"; exit 1; }
mkdir -p "$3"
OUT=$(cd "$3" && pwd)
PROGRAMS="YT YT-INIT RMT-INIT YTMAINT PORTNAME YTCONFIG LOCAL"
case $KIND in
dos)   EXT=.EXE; NAME=yt36-dos.zip ;;
win11) EXT=.exe; NAME=yt36-win64.zip ;;
linux) EXT=; NAME=yt36-linux-x86_64.tar.gz ;;
*)     echo "unknown platform $KIND"; exit 1 ;;
esac
WORK=$(mktemp -d)
trap 'rm -r "$WORK"' EXIT
mkdir "$WORK/yt36"
for p in $PROGRAMS; do
     if [ $KIND = linux ]; then
          install -s -m 755 "$BIN/$p" "$WORK/yt36/$p"
     else
          install -m 644 "$BIN/$p$EXT" "$WORK/yt36/$p.EXE"
     fi
done
install -m 644 "$HERE"/common/files/* "$HERE/$KIND/PORT.TXT" "$WORK/yt36"
DIST=$HERE/../Dist
install -m 644 "$DIST/README.md" "$DIST/LICENSE.txt" "$DIST/CONTRIBUTING.txt" "$WORK/yt36"
case $KIND in dos) ID=DOS ;; win11) ID=W64 ;; linux) ID=LNX ;; esac
install -m 644 "$DIST/FILE_ID.$ID" "$WORK/yt36/FILE_ID.DIZ"
rm -f "$OUT/$NAME"
if [ $KIND = linux ]; then
     tar -C "$WORK" --owner=0 --group=0 -czf "$OUT/$NAME" yt36
else
     (cd "$WORK/yt36" && zip -q -9 -X "$OUT/$NAME" *)
fi
echo "$OUT/$NAME"

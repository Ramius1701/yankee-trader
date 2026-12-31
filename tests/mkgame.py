"""mkgame.py REPO BUILD GAME: make the disposable game the tests use.  A fixed clock
makes it the same every time: YT-INIT on 2027-01-01, then YTMAINT up to 01-15."""
import os, shutil, subprocess, sys
here = os.path.dirname(os.path.abspath(__file__))
repo, bld, game = (os.path.abspath(a) for a in sys.argv[1:4])
if os.path.exists(game): sys.exit(game + " exists already")
shutil.copytree(os.path.join(repo, "platforms", "common", "files"), game)
def run(day, exe, inp=""):
    r = subprocess.run([os.path.join(here, "fakeclock.exe"), "2027-01-%02d 03:00:00" % day, "7", os.path.join(bld, exe)],
                       cwd=game, input=inp, capture_output=True, text=True, errors="replace", timeout=30)
    if r.returncode: sys.exit("%s day %d: %d" % (exe, day, r.returncode))
run(1, "YT-INIT.EXE", "Y\n\n")
for d in range(2, 16): run(d, "YTMAINT.EXE")

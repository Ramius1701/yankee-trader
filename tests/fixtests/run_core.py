"""run_core.py REPO BUILD GAME CHECK...: compile t_core.c against one build and
run each check in its own copy of the disposable game GAME.  Exit 0 = all passed."""
import os, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
here = os.path.dirname(os.path.abspath(__file__))
repo, bld, game = (os.path.abspath(a) for a in sys.argv[1:4])
top = tempfile.mkdtemp(prefix="ytcore")
exe = os.path.join(top, "t_core.exe")
cmd = [os.path.join(here, "..", "cc.cmd"), "/nologo", "/O2", "/MT", "/D_CRT_SECURE_NO_WARNINGS",
       "/I" + os.path.join(repo, "platforms", "common", "include"), "/I" + os.path.join(repo, "platforms", "win11"),
       "/Fe" + exe, "/Tc" + os.path.join(here, "t_core.c"), os.path.join(bld, "ytcore.lib"), "ws2_32.lib", "user32.lib"]
r = subprocess.run(cmd, cwd=top, capture_output=True, text=True)
if not os.path.exists(exe):
    print(r.stdout, r.stderr); sys.exit(9)
def one(c):
    d = os.path.join(top, c); shutil.copytree(game, d)
    try:
        p = subprocess.run([exe, c], cwd=d, capture_output=True, text=True, timeout=10)
        rc, out = p.returncode, p.stdout
    except subprocess.TimeoutExpired:
        rc, out = 1, c + "\n  FAIL: never ends (stopped after 10 s)\n"
    return rc, out + "  => %s" % ("PASS" if rc == 0 else "FAIL (rc %d)" % rc)
bad = 0
with ThreadPoolExecutor(5) as ex:
    for rc, out in ex.map(one, sys.argv[4:]):
        print(out); bad |= rc != 0
shutil.rmtree(top, ignore_errors=True)
sys.exit(bad)

"""play.py GAME SECONDS SEEDS BUILD...: random but repeatable play with a frozen clock.
Every build gets the same keys at the same points; screens and data files must match
those of the first build.  Keys go out only when the screen has come to rest."""
import os, random, sys, time
from concurrent.futures import ThreadPoolExecutor
game, secs, seeds = sys.argv[1], float(sys.argv[2]), int(sys.argv[3])
builds = [os.path.abspath(b) for b in sys.argv[4:]]
sys.argv = [sys.argv[0], builds[0], game]
import run_prog as R, shutil, re

MAIN = ["m", "m", "m", "p", "l", "a", "b", "c", "f", "s", "i", "d", "t", "!", "+", "$", "g", "n", "v", "?", "", "w"]
COMP = ["1", "2", "3", "4", "5", "6", "7", "8", "10", "11", "12", "13", "14", "15", "16", "17", "i", "s", "?", "", ""]
PLAN = ["d", "1", "2", "3", "4", "9", "t", "a", "b", "$", "f", "i", "s", "n", "", "l", "l"]
def key(rnd, t):
    last = t.rstrip().splitlines()[-1] if t.strip() else ""
    warps = re.findall(r"arps[^\n:]*:?[^\n]*?((?: ?\d+,?)+)", t)
    r = rnd.random()
    if "omputer" in last: return rnd.choice(COMP)
    if "lanet" in last and "ommand" in last: return rnd.choice(PLAN)
    if "ommand" in last: return rnd.choice(MAIN)
    if re.search(r"\(Y/|\[Y|Y/N", last): return rnd.choice("yyn")
    if re.search(r"-\+> *$", last): return ""
    if warps and r < .6: return rnd.choice(re.findall(r"\d+", warps[-1]))
    return rnd.choice(["", "", "1", "2", "5", "10", "25", "100", "3", "n", "y", "q", "Test World", "abcd"])

def play(build, seed, ref=None):
    R.bld = build; rnd = random.Random(seed)
    d = os.path.join(R.top, "%s_%d_%d" % (os.path.basename(build), seed, id(rnd))); shutil.copytree(game, d)
    saved = R.clock; c = Caller(build, d); end = time.time() + secs; keys = []; marks = []
    for step in range(100000):
        if ref:                       # the same keys at the same place on the screen
            if step >= len(ref[2]): c.settle(.4, 5); break
            t0 = time.time()
            while len(c.buf) < ref[4][step] and c.p.poll() is None and time.time() - t0 < 6: time.sleep(.01)
            k = ref[2][step]
        else:
            c.settle(.25, 5)
            if step >= limit: c.settle(.4, 5)
            if c.p.poll() is not None or step >= limit: break
            k = key(rnd, c.text()[-1500:])
        if c.p.poll() is not None: break
        keys.append(k); marks.append(len(c.buf)); c.send(k + "\r")
    c.close(); out = c.text()
    data = {f: open(os.path.join(d, f), "rb").read() for f in ("YTDATA.DAT", "YTRMSG.DAT", "YTNEWS.DAT", "YTNAME.DAT")}
    return out, data, keys, bytes(c.buf), marks

def Caller(build, d):
    c = R.Caller.__new__(R.Caller); real = R.subprocess.Popen
    def popen(cmd, **kw):
        cmd = [R.clock, "2027-01-20 12:00:00", "f", os.path.join(build, "YT.EXE")] + cmd[-1:]
        return real(cmd, **kw)
    class P: pass
    p = P(); p.__dict__.update(R.subprocess.__dict__); p.Popen = popen
    g = R.Caller.__init__.__globals__
    import types
    f = types.FunctionType(R.Caller.__init__.__code__, dict(g, subprocess=p), "init", (1, None))
    f(c, d, "Alpha Tester"); return c

limit = int(secs / .33); sys.stdout.reconfigure(errors='replace')
bad = 0; jobs = [(b, s) for s in range(1, seeds + 1) for b in builds[1:]]
with ThreadPoolExecutor(6) as ex:
    first = dict(zip(range(1, seeds + 1), ex.map(lambda s: play(builds[0], s), range(1, seeds + 1))))
    res = dict(zip(jobs, ex.map(lambda j: play(j[0], j[1], first[j[1]]), jobs)))
for s in first: res[(builds[0], s)] = first[s]
for s in range(1, seeds + 1):
    a = res[(builds[0], s)]
    for b in builds[1:]:
        r = res[(b, s)]; n = next((i for i, (x, y) in enumerate(zip(a[0], r[0])) if x != y), min(len(a[0]), len(r[0])))
        same = a[3] == r[3]; files = [f for f in a[1] if a[1][f] != r[1][f]]
        print("seed %d %-10s keys %d screen %d bytes: %s; files that differ: %s" % (s, os.path.basename(b), len(r[2]), len(r[3]), "same" if same else "DIFFERS at %d" % n, files or "none"))
        if not same: print("   first: %r\n   other: %r" % (a[0][max(0, n - 60):n + 80], r[0][max(0, n - 60):n + 80]))
        bad |= not same or bool(files)
shutil.rmtree(R.top, ignore_errors=True); sys.exit(int(bad))

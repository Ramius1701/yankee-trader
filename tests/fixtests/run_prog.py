"""run_prog.py BUILD GAME CHECK...: checks that need the real programs.
Each check works in its own copies of the disposable game GAME.  Exit 0 = all passed."""
import filecmp, os, re, shutil, socket, subprocess, sys, tempfile, threading, time
from concurrent.futures import ThreadPoolExecutor
here = os.path.dirname(os.path.abspath(__file__))
bld, game = (os.path.abspath(a) for a in sys.argv[1:3])
clock = os.path.join(here, "..", "fakeclock.exe")
top = tempfile.mkdtemp(prefix="ytprog")

class T:
    def __init__(t, name): t.name, t.log, t.bad, t.n = name, [name], 0, 0
    def check(t, ok, what):
        t.log.append("  %s: %s" % ("ok  " if ok else "FAIL", what)); t.bad |= not ok
    def dir(t, data=True):
        t.n += 1; d = os.path.join(top, "%s%d" % (t.name, t.n))
        if data: shutil.copytree(game, d)
        else: os.mkdir(d)
        return d
    def run(t, d, exe, when=None, inp="", step="7", limit=20):
        cmd = [os.path.join(bld, exe)]
        if when: cmd = [clock, when, step] + cmd
        try:
            p = subprocess.run(cmd, cwd=d, input=inp, capture_output=True, text=True, errors="replace", timeout=limit)
            return p.returncode, p.stdout
        except subprocess.TimeoutExpired:
            return 124, ""

class Caller:
    """A DOOR32 caller on a socket."""
    def __init__(c, d, name, node=1, when=None):
        srv = socket.socket(); srv.bind(("127.0.0.1", 0)); srv.listen(1)
        c.cli = socket.create_connection(srv.getsockname()); c.conn, _ = srv.accept(); srv.close()
        os.set_handle_inheritable(c.conn.fileno(), True)
        f = os.path.join(tempfile.mkdtemp(dir=top), "DOOR32.SYS")
        open(f, "w", newline="\r\n").write("\n".join(["2", str(c.conn.fileno()), "115200", "Test BBS", "900%d" % node,
                                                     name, name, "100", "60", "1", str(node)]) + "\n")
        cmd = [os.path.join(bld, "YT.EXE"), f]
        if when: cmd = [clock, when, "0"] + cmd
        c.p = subprocess.Popen(cmd, cwd=d, close_fds=False, creationflags=subprocess.CREATE_NEW_CONSOLE,
                               startupinfo=subprocess.STARTUPINFO(dwFlags=1, wShowWindow=0))
        c.buf = bytearray(); threading.Thread(target=c.read, daemon=True).start()
    def read(c):
        while True:
            try: b = c.cli.recv(4096)
            except OSError: return
            if not b: return
            c.buf.extend(b)
    def text(c, a=0): return re.sub(rb"\x1b\[[0-9;?]*[A-Za-z]", b"", bytes(c.buf[a:])).decode("cp437")
    def send(c, k): c.cli.sendall(k.encode())
    def settle(c, quiet=0.7, limit=8):
        end = time.time() + limit; n = -1; last = time.time()
        while time.time() < end and c.p.poll() is None:
            if len(c.buf) != n: n = len(c.buf); last = time.time()
            elif time.time() - last > quiet: break
            time.sleep(.05)
    def wait(c, limit):
        try: return c.p.wait(limit)
        except subprocess.TimeoutExpired: return None
    def join(c):
        """log on; returns True if the game asked for an alias"""
        asked = False
        c.settle(1.2, 10)
        for _ in range(25):
            t = c.text()[-300:]
            if c.p.poll() is not None or re.search(r"Main Command|Command.*\? *$", t): break
            if re.search(r"-\+> *$", t): asked = True; c.send("\r")
            elif re.search(r"Is this OK \(Y/\[N\]\)\? *$", t): c.send("y\r")
            elif re.search(r"nstructions[^\n]*$", t): c.send("n\r")
            else: c.send("\r")
            c.settle(.6, 5)
        return asked
    def close(c):
        c.cli.close(); c.conn.close()
        if c.wait(6) is None: c.p.kill(); c.p.wait()

def size(f): return os.path.getsize(f) if os.path.exists(f) else -1
def raw(d): return open(os.path.join(d, "YTDATA.DAT"), "rb").read()

def maint_hunter_loop(t):
    d = t.dir(); rc, out = t.run(d, "YTMAINT.EXE", "2027-01-16 03:00:00", limit=15)
    t.check(rc == 0 and "Completed OK" in out, "maintenance of 16 January ends (rc %d)" % rc)

def maint_once_a_day(t):
    d = t.dir(); rc, out = t.run(d, "YTMAINT.EXE", "2027-01-16 01:00:00")
    t.check(rc == 0 and "Completed OK" in out, "first run of the day does the work")
    a = raw(d); rc, out = t.run(d, "YTMAINT.EXE", "2027-01-16 05:00:00")
    t.check(rc == 0 and "not needed" in out and "Completed OK" not in out, "second run says it is not needed")
    t.check(raw(d) == a, "and changes nothing")
    rc, out = t.run(d, "YTMAINT.EXE", "2027-01-17 02:00:00")
    t.check(rc == 0 and "Completed OK" in out, "next day works again")
    rc, out = t.run(d, "YT-INIT.EXE", "2027-01-17 06:00:00", "Y\n\n")
    t.check(rc == 0 and "Completed OK" in out, "YT-INIT still runs its maintenance")

def utility_lock(t):
    d = t.dir(); c = Caller(d, "Alpha Tester"); c.join(); c.settle(); a = raw(d)
    t.check(c.p.poll() is None, "a caller is in the game")
    for exe, inp in (("YTMAINT.EXE", ""), ("YT-INIT.EXE", "Y\n\n"), ("RMT-INIT.EXE", "Y\n"), ("PORTNAME.EXE", "Y\n"), ("YTCONFIG.EXE", "")):
        rc, out = t.run(d, exe, None, inp)
        t.check(rc == 1 and "in use" in out and raw(d) == a, "%s refuses, data untouched (rc %d)" % (exe, rc))
        if raw(d) != a: break
    c.close(); rc, out = t.run(d, "YTMAINT.EXE")
    t.check(rc == 0 and "Completed OK" in out, "YTMAINT works when the caller has gone")

def missing_game(t):
    for what in ("empty folder", "empty YTDATA.DAT"):
        d = t.dir(False)
        if what != "empty folder": open(os.path.join(d, "YTDATA.DAT"), "w").close()
        before = os.listdir(d); c = Caller(d, "Alpha Tester"); rc = c.wait(12); time.sleep(.3)
        t.check(rc == 1, "%s: ends with an error code (%s)" % (what, rc))
        t.check("No Yankee Trader game" in c.text(), "%s: the caller is told" % what)
        t.check(os.listdir(d) == before, "%s: no stray files (%s)" % (what, os.listdir(d)))
        c.close()
    d = t.dir(); c = Caller(d, "Alpha Tester"); c.settle(1.2, 10)
    t.check("No Yankee Trader game" not in c.text() and c.p.poll() is None, "a real game still starts"); c.close()

def midnight_timers(t):
    d = t.dir(); c = Caller(d, "Alpha Tester", when="2027-01-20 23:59:59"); time.sleep(7)
    t.check("Yankee" in c.text(), "a one second pause across midnight ends (%d bytes shown)" % len(c.buf)); c.close()
    d = t.dir(); c = Caller(d, "Alpha Tester", when="2027-01-20 12:00:00"); time.sleep(7)
    t.check("Yankee" in c.text(), "the same at noon"); c.close()

def name_comma(t):
    d = t.dir(); names = ("Smith, Jr", "Zed Zebra")
    for n in names:
        c = Caller(d, n); t.check(c.join(), "%s is new and picks an alias" % n); c.close()
    for n in names:
        c = Caller(d, n); a = c.join(); t.check(not a, "%s is known the next time" % n); c.close()
    t.log.append("       " + open(os.path.join(d, "YTNAME.DAT"), "rb").read().decode("cp437").replace("\r\n", " | "))

def one(n):
    t = T(n)
    try: globals()[n.replace("-", "_")](t)
    except Exception as e: t.check(False, "test broke: %r" % e)
    return t
if __name__ == "__main__":
    bad = 0
    with ThreadPoolExecutor(6) as ex:
        for t in ex.map(one, sys.argv[3:]):
            print("\n".join(t.log)); print("  => %s" % ("FAIL" if t.bad else "PASS")); bad |= t.bad
    shutil.rmtree(top, ignore_errors=True)
    sys.exit(int(bad))

import html as htmllib, http.cookiejar, re, subprocess, sys, time, urllib.request, urllib.parse, os, shutil
# Website test for the History page and the reader's Previous/Next book.
# Run from the project folder after building:  python tests/web_history_test.py [path-to-jolmerl_backend.exe]
# It starts its own server on port 8080 with a temporary data folder, so stop other servers first.
EXE = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build", "jolmerl_backend.exe")
DATA = os.path.join(os.environ["TEMP"], "jm-hist-data")
shutil.rmtree(DATA, ignore_errors=True)
BASE = "http://127.0.0.1:8080"
failed = 0
def check(ok, name):
    global failed
    print(("PASS " if ok else "FAIL ") + name)
    if not ok: failed += 1
def start():
    env = dict(os.environ, JOLMERL_DATA_DIR=DATA)
    p = subprocess.Popen([EXE], env=env, cwd=os.path.dirname(os.path.abspath(EXE)), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    for _ in range(50):
        try: urllib.request.urlopen(BASE + "/", timeout=1); return p
        except Exception: time.sleep(0.2)
    raise SystemExit("server did not start")
class NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, *a, **k): return None
class Browser:
    def __init__(self):
        self.jar = http.cookiejar.CookieJar()
        self.op = urllib.request.build_opener(urllib.request.HTTPCookieProcessor(self.jar), NoRedirect)
    def get(self, path):
        try:
            r = self.op.open(BASE + path); return r.status, htmllib.unescape(r.read().decode("utf-8", "replace")), r.headers
        except urllib.error.HTTPError as e: return e.code, htmllib.unescape(e.read().decode("utf-8", "replace")), e.headers
    def token(self):
        for c in self.jar:
            if c.name == "jm_csrf": return c.value
        return ""
    def post(self, path, data, csrf=True):
        if csrf: data = dict(data, csrf_token=self.token())
        body = urllib.parse.urlencode(data).encode()
        req = urllib.request.Request(BASE + path, data=body)
        try:
            r = self.op.open(req); return r.status, htmllib.unescape(r.read().decode("utf-8", "replace")), r.headers
        except urllib.error.HTTPError as e: return e.code, htmllib.unescape(e.read().decode("utf-8", "replace")), e.headers
def titles(page): return re.findall(r'<strong>(.*?)</strong>', page.split("<main")[1])
srv = start()
try:
    guest = Browser()
    s, _, h = guest.get("/history")
    check(s in (302, 303) and "/login" in h.get("Location", ""), "guest is sent to sign in")
    b = Browser(); b.get("/register")
    s, _, h = b.post("/register", {"name": "Hist Tester", "username": "histtest", "password": "made-up-pass-1"})
    check(s == 303, "register")
    s, html, _ = b.get("/history")
    check(s == 200 and "history is empty" in html, "new user: empty history")
    for i in (1, 2, 3): b.get(f"/reader/{i}")
    s, html, _ = b.get("/history")
    t = titles(html)
    check(s == 200 and len(t) == 3, f"history lists 3 books {t}")
    check("?source=history" in html, "Resume links carry source=history")
    ids = re.findall(r'href="/book/(\d+)"', html)
    check(ids == ["3", "2", "1"], f"newest first {ids}")
    s, html, _ = b.get("/reader/2?source=history")
    check('href="/reader/1?source=history"' in html and 'href="/reader/3?source=history"' in html, "reader shows Previous book (1) and Next book (3)")
    s, html, _ = b.get("/reader/3?source=history")
    check("Next book" not in html and "Previous book" in html, "newest book: no Next book")
    s, html, _ = b.get("/reader/1")
    check("Previous book" not in html and "Next book" not in html, "no source: no book buttons")
    s, _, _ = b.post("/history/remove", {"book_id": "2"}, csrf=False)
    check(s == 400, "remove without token is refused")
    s, _, h = b.post("/history/remove", {"book_id": "2"})
    check(s == 303, "remove one")
    s, html, _ = b.get("/history")
    check(re.findall(r'href="/book/(\d+)"', html) == ["3", "1"] and "Removed from your history" in html, "list after remove, with message")
    srv.terminate(); srv.wait(); srv = start()
    b2 = Browser(); b2.get("/login")
    s, _, _ = b2.post("/login", {"username": "histtest", "password": "made-up-pass-1"})
    s, html, _ = b2.get("/history")
    check(re.findall(r'href="/book/(\d+)"', html) == ["3", "1"], "history survives a restart")
    other = Browser(); other.get("/register")
    other.post("/register", {"name": "Other", "username": "othertest", "password": "made-up-pass-2"})
    s, html, _ = other.get("/history")
    check("history is empty" in html, "another user has their own history")
    s, _, _ = b2.post("/history/clear", {}, csrf=False)
    check(s == 400, "clear without token is refused")
    s, _, _ = b2.post("/history/clear", {})
    s, html, _ = b2.get("/history")
    check(s == 200 and "history is empty" in html and "Your history is cleared" in html, "clear")
    srv.terminate(); srv.wait(); srv = start()
    b3 = Browser(); b3.get("/login"); b3.post("/login", {"username": "histtest", "password": "made-up-pass-1"})
    s, html, _ = b3.get("/history")
    check("history is empty" in html, "clear survives a restart")
finally:
    srv.terminate()
print("FAILED:", failed)
sys.exit(1 if failed else 0)

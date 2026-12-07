import html as htmllib, http.cookiejar, re, subprocess, sys, time, urllib.request, urllib.parse, os, shutil
# Website test for the Playlist page, the Add to playlist button and the reader's Previous/Next book.
# Run from the project folder after building:  python tests/web_playlist_test.py [path-to-jolmerl_backend.exe]
# It starts its own server on port 8080 with a temporary data folder, so stop other servers first.
EXE = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build", "jolmerl_backend.exe")
DATA = os.path.join(os.environ["TEMP"], "jm-playlist-data")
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

def ids(page): return re.findall(r'href="/book/(\d+)"', page.split("<main")[1])
srv = start()
try:
    guest = Browser()
    s, _, h = guest.get("/playlist")
    check(s in (302, 303) and "/login" in h.get("Location", ""), "guest is sent to sign in")
    b = Browser(); b.get("/register")
    check(b.post("/register", {"name": "Playlist Tester", "username": "plisttest", "password": "made-up-pass-1"})[0] == 303, "register")
    s, html, _ = b.get("/playlist")
    check(s == 200 and "playlist is empty" in html, "new user: empty playlist")
    s, html, _ = b.get("/book/2")
    check("Add to playlist" in html and "In your playlist" not in html, "book page shows Add to playlist")
    s, _, _ = b.post("/playlist/add", {"book_id": "2"}, csrf=False)
    check(s == 400, "add without token is refused")
    check(b.post("/playlist/add", {"book_id": "2"})[0] == 303, "add book 2")
    b.post("/playlist/add", {"book_id": "5"}); b.post("/playlist/add", {"book_id": "3"})
    s, html, _ = b.get("/playlist")
    check(ids(html) == ["2", "5", "3"] and "Added to your playlist" in html, f"playlist keeps the order added {ids(html)}")
    b.post("/playlist/add", {"book_id": "5"})
    s, html, _ = b.get("/playlist")
    check(ids(html) == ["2", "5", "3"] and "already in your playlist" in html, "a book is not added twice")
    s, html, _ = b.get("/book/2")
    check("In your playlist" in html and "Add to playlist" not in html, "book page shows In your playlist")
    s, _, _ = b.post("/playlist/add", {"book_id": "9999"})
    check(s == 404, "adding a missing book gives 404")
    check("?source=playlist" in b.get("/playlist")[1], "Read links carry source=playlist")
    s, html, _ = b.get("/reader/5?source=playlist")
    check('href="/reader/2?source=playlist"' in html and 'href="/reader/3?source=playlist"' in html, "reader: Previous (2) and Next (3) book from the playlist")
    s, html, _ = b.get("/reader/2?source=playlist")
    check("Previous book" not in html and "Next book" in html, "first book: no Previous book")
    s, html, _ = b.get("/reader/3?source=playlist")
    check("Next book" not in html and "Previous book" in html, "last book: no Next book")
    check(b.post("/playlist/remove", {"book_id": "5"})[0] == 303, "remove book 5")
    s, html, _ = b.get("/playlist")
    check(ids(html) == ["2", "3"] and "Removed from your playlist" in html, "list after remove")
    srv.terminate(); srv.wait(); srv = start()
    b2 = Browser(); b2.get("/login"); b2.post("/login", {"username": "plisttest", "password": "made-up-pass-1"})
    check(ids(b2.get("/playlist")[1]) == ["2", "3"], "playlist survives a restart")
    other = Browser(); other.get("/register")
    other.post("/register", {"name": "Other", "username": "otherplist", "password": "made-up-pass-2"})
    check("playlist is empty" in other.get("/playlist")[1], "another user has their own playlist")
    # An admin deletes a book: it leaves every playlist.
    adm = Browser(); adm.get("/login")
    s, _, _ = adm.post("/login", {"username": "admin", "password": "jolmerl-demo"})
    if s == 303:
        check(adm.post("/admin/books/3/delete", {})[0] == 303, "admin deletes book 3")
        check(ids(b2.get("/playlist")[1]) == ["2"], "deleted book leaves the playlist")
        srv.terminate(); srv.wait(); srv = start()
        b3 = Browser(); b3.get("/login"); b3.post("/login", {"username": "plisttest", "password": "made-up-pass-1"})
        check(ids(b3.get("/playlist")[1]) == ["2"], "the cleanup is saved")
    else:
        print("SKIP admin delete (demo admin account not available)")
finally:
    srv.terminate()
print("FAILED:", failed)
sys.exit(1 if failed else 0)

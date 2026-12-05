import html as htmllib, http.cookiejar, re, subprocess, sys, time, urllib.request, urllib.parse, os, shutil
# Website test for writing a book: drafts, autosave, publish and who may see what.
# Run from the project folder after building:  python tests/web_write_test.py [path-to-jolmerl_backend.exe]
# It starts its own server on port 8080 with a temporary data folder, so stop other servers first.
EXE = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build", "jolmerl_backend.exe")
DATA = os.path.join(os.environ["TEMP"], "jm-write-data")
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
import json
def ids(page): return re.findall(r'href="/book/(\d+)"', page.split("<main")[1])
def where(h): return h.get("Location", "").replace(BASE, "")
def raw(b, path):
    return b.op.open(BASE + path).read().decode("utf-8", "replace")
srv = start()
try:
    guest = Browser()
    for path in ("/write-book", "/write-book/new", "/write-book/1"):
        s, _, h = guest.get(path)
        check(s in (302, 303) and "/login" in h.get("Location", ""), f"guest is sent to sign in: {path}")
    s, _, _ = guest.post("/write-book/autosave", {"title": "x"}, csrf=False)
    check(s in (302, 303, 401), "guest cannot autosave")

    a = Browser(); a.get("/register")
    check(a.post("/register", {"name": "Writer A", "username": "writera", "password": "made-up-pass-1"})[0] == 303, "register writer A")
    s, html, _ = a.get("/write-book")
    check(s == 200 and "no drafts yet" in html and "not posted a book yet" in html, "hub: empty at the start")
    check("Write a Book" in html, "menu shows Write a Book")
    s, html, _ = a.get("/write-book/new")
    check(s == 200 and 'name="content"' in html and 'name="title"' in html, "new writing page opens")

    # Drafts
    s, _, _ = a.post("/write-book", {"intent": "draft", "title": "Draft one", "category": "Story", "content": "Hello"}, csrf=False)
    check(s == 400, "save without token is refused")
    s, _, h = a.post("/write-book", {"intent": "draft", "title": "", "category": "", "content": ""})
    check(s == 400, "an empty draft is refused")
    s, _, h = a.post("/write-book", {"intent": "draft", "title": "Draft one", "category": "Story", "content": "Hello there"})
    check(s == 303 and where(h) == "/write-book/1", "save draft goes to the draft page")
    s, html, _ = a.get("/write-book/1")
    check(s == 200 and "Draft saved" in html and "Draft one" in html and "Hello there" in html, "draft page shows the saved text")
    s, _, h = a.post("/write-book", {"intent": "draft", "draft_id": "1", "title": "Draft one", "category": "Story", "content": "Hello there, again"})
    check(where(h) == "/write-book/1" and "again" in a.get("/write-book/1")[1], "saving again updates the same draft")
    s, body, _ = a.post("/write-book/autosave", {"draft_id": "1", "title": "Draft one", "category": "Story", "content": "Autosaved text"})
    j = json.loads(body) if s == 200 else {}
    check(s == 200 and j.get("draft_id") == "1" and j.get("saved_at"), "autosave answers with JSON")
    s, body, _ = a.post("/write-book/autosave", {"draft_id": "", "title": "Second", "category": "", "content": ""})
    check(s == 200 and json.loads(body).get("draft_id") == "2", "autosave makes a new draft")
    s, _, _ = a.post("/write-book/autosave", {"draft_id": "", "title": "", "category": "", "content": ""})
    check(s == 400, "autosave of nothing is refused")
    s, html, _ = a.get("/write-book")
    check("Draft one" in html and "Second" in html and "Untitled" not in html, "hub lists both drafts")

    # Another user cannot see or delete my drafts
    b = Browser(); b.get("/register")
    b.post("/register", {"name": "Writer B", "username": "writerb", "password": "made-up-pass-2"})
    check(b.get("/write-book/1")[0] == 404, "another user cannot open my draft")
    check("no drafts yet" in b.get("/write-book")[1], "another user has their own empty hub")
    b.post("/write-book/1/delete", {})
    check(a.get("/write-book/1")[0] == 200, "another user cannot delete my draft")
    s, _, _ = b.post("/write-book/autosave", {"draft_id": "1", "title": "Hack", "category": "x", "content": "hack"})
    check(s == 500 and "Autosaved text" in a.get("/write-book/1")[1], "another user cannot overwrite my draft")

    # Publishing
    story = "First paragraph of my story.\n\n" + ("A long sentence to fill the page. " * 120)
    s, html, _ = a.post("/write-book", {"intent": "publish", "draft_id": "1", "title": "My Story", "category": "", "content": story})
    check(s == 400 and "before you publish" in html and "My Story" in html, "publish without a category is refused and keeps the text")
    s, html, _ = a.post("/write-book", {"intent": "publish", "draft_id": "1", "title": "x" * 121, "category": "Story", "content": story})
    check(s == 400, "a too long title is refused")
    s, _, _ = a.post("/write-book", {"intent": "publish", "draft_id": "1", "title": "My Story", "category": "Story", "content": story}, csrf=False)
    check(s == 400, "publish without token is refused")
    s, _, h = a.post("/write-book", {"intent": "publish", "draft_id": "1", "title": "My Story <b>bold</b>", "category": "Story", "content": story})
    loc = where(h)
    check(s == 303 and loc.startswith("/book/"), f"publish goes to the book page {loc}")
    s, html, _ = a.get(loc)
    check(s == 200 and "Your book is published" in html and "My Story" in html, "book page shows the published message")
    check("writera" in html, "the author is the writer")
    check("<b>bold</b>" not in raw(a, loc), "the title is escaped on the book page")
    new_id = loc.split("/")[-1]
    s, html, _ = a.get("/")
    check(new_id in ids(html) and "My Story" in html, "the book is in the catalog")
    s, html, _ = a.get(f"/reader/{new_id}")
    check(s == 200 and "First paragraph of my story" in html, "the book can be read")
    s, html, _ = a.get(f"/reader/{new_id}?page=2")
    check(s == 200 and "A long sentence" in html, "a long story has more than one page")
    check(a.get("/write-book/1")[0] == 404, "the draft is removed after publishing")
    s, html, _ = a.get("/write-book")
    check(new_id in ids(html) and "My Story" in html, "hub lists my posted book")
    check(new_id not in ids(b.get("/write-book")[1]), "another user's hub does not list it")
    check(b.get(f"/reader/{new_id}")[0] == 200, "another user can read my book")
    s, _, _ = b.post(f"/admin/books/{new_id}/delete", {})
    check(s in (302, 303, 403) and a.get(f"/book/{new_id}")[0] == 200, "another user cannot delete my book")

    # Big stories: the limit is 100,000 bytes
    s, _, h = a.post("/write-book", {"intent": "publish", "title": "Big", "category": "Story", "content": "word " * 19999})
    check(s == 303, "a story of about 100,000 bytes is published")
    s, html, _ = a.post("/write-book", {"intent": "draft", "title": "Too big", "category": "Story", "content": "a" * 100001})
    check(s == 400 and "too long" in html, "a story over 100,000 bytes is refused with a message")
    s, _, _ = a.post("/write-book/autosave", {"title": "Too big", "category": "Story", "content": "a" * 100001})
    check(s == 400, "autosave of a too big story is refused")

    # Delete a draft
    s, _, _ = a.post("/write-book/2/delete", {}, csrf=False)
    check(s == 400 and a.get("/write-book/2")[0] == 200, "delete draft without token is refused")
    s, _, h = a.post("/write-book/2/delete", {})
    check(s == 303 and a.get("/write-book/2")[0] == 404 and "Draft deleted" in a.get("/write-book")[1], "delete my draft")
    check(a.get("/write-book/abc")[0] == 404 and a.get("/write-book/99999")[0] == 404, "bad draft numbers give 404")

    # Khmer text and a restart
    khmer = "សួស្តី ពិភពលោក " * 300
    s, _, h = a.post("/write-book", {"intent": "publish", "title": "សៀវភៅខ្ញុំ", "category": "រឿង", "content": khmer})
    kid = where(h).split("/")[-1]
    check(s == 303 and "សួស្តី" in a.get(f"/reader/{kid}")[1], "Khmer story is published and readable")
    srv.terminate(); srv.wait(); srv = start()
    a2 = Browser(); a2.get("/login"); a2.post("/login", {"username": "writera", "password": "made-up-pass-1"})
    a2.post("/write-book", {"intent": "draft", "title": "Kept", "category": "Story", "content": "Still here"})
    srv.terminate(); srv.wait(); srv = start()
    a3 = Browser(); a3.get("/login"); a3.post("/login", {"username": "writera", "password": "made-up-pass-1"})
    check(new_id in ids(a3.get("/write-book")[1]) and "Kept" in a3.get("/write-book")[1], "books and drafts survive a restart")
    check("A long sentence" in a3.get(f"/reader/{new_id}?page=2")[1], "published text survives a restart")

    # An admin can write too
    adm = Browser(); adm.get("/login")
    s, _, _ = adm.post("/login", {"username": "admin", "password": "jolmerl-demo"})
    if s == 303:
        check(adm.get("/write-book")[0] == 200, "admin can open Write a Book")
        s, _, h = adm.post("/write-book", {"intent": "publish", "title": "Admin Book", "category": "News", "content": "From the admin."})
        check(s == 303 and "admin" in adm.get(where(h))[1], "admin can publish a book")
finally:
    srv.terminate()
print("FAILED:", failed)
sys.exit(1 if failed else 0)

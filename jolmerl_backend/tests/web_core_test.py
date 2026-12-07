import html as htmllib, http.cookiejar, re, subprocess, sys, time, urllib.request, urllib.parse, os, shutil
# Website test for the core flows and for security: accounts, catalog, upload, admin, reader.
# Run from the project folder after building:  python tests/web_core_test.py [path-to-jolmerl_backend.exe]
# It starts its own server on port 8080 with a temporary data folder, so stop other servers first.
EXE = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build", "jolmerl_backend.exe")
DATA = os.path.join(os.environ["TEMP"], "jm-core-data")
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
import uuid
def where(h): return h.get("Location", "").replace(BASE, "")
def multipart(b, path, fields, files=None, csrf=True):
    boundary = "----jm" + uuid.uuid4().hex
    if csrf: fields = dict(fields, csrf_token=b.token())
    out = b""
    for k, v in fields.items():
        out += f'--{boundary}\r\nContent-Disposition: form-data; name="{k}"\r\n\r\n{v}\r\n'.encode()
    for k, (name, data) in (files or {}).items():
        out += f'--{boundary}\r\nContent-Disposition: form-data; name="{k}"; filename="{name}"\r\nContent-Type: application/octet-stream\r\n\r\n'.encode() + data + b"\r\n"
    out += f"--{boundary}--\r\n".encode()
    req = urllib.request.Request(BASE + path, data=out, headers={"Content-Type": "multipart/form-data; boundary=" + boundary})
    try:
        r = b.op.open(req); return r.status, htmllib.unescape(r.read().decode("utf-8", "replace")), r.headers
    except urllib.error.HTTPError as e: return e.code, htmllib.unescape(e.read().decode("utf-8", "replace")), e.headers
def rawget(b, path):
    try: return b.op.open(BASE + path).read().decode("utf-8", "replace")
    except urllib.error.HTTPError as e: return e.read().decode("utf-8", "replace")
def ids(page): return re.findall(r'href="/book/(\d+)"', page.split("<main")[1])
srv = start()
try:
    g = Browser()
    # Catalog
    s, html, _ = g.get("/")
    check(s == 200 and len(ids(html)) >= 10, "home shows books to a guest")
    s, html, _ = g.get("/?q=lighthouse")
    check("The Last Lighthouse" in html and "Quiet Wild" not in html, "search by title")
    check("The Last Lighthouse" in g.get("/?q=MARA")[1], "search by author is not case sensitive")
    s, html, _ = g.get("/?q=zzzzzz")
    check(s == 200 and not ids(html), "search with no result is safe")
    s, html, _ = g.get("/?category=Travel")
    check(ids(html) and "Map of Small Things" in html and "Last Lighthouse" not in html, "category filter")
    s, html, _ = g.get("/?q=%3Cscript%3Ealert(1)%3C%2Fscript%3E")
    check("<script>alert(1)" not in rawget(g, "/?q=%3Cscript%3Ealert(1)%3C%2Fscript%3E"), "search text is escaped")
    check(g.get("/book/1")[0] == 200 and g.get("/book/9999")[0] == 404 and g.get("/book/abc")[0] == 404 and g.get("/book/-1")[0] == 404, "book page and bad ids")
    check(g.get("/nothing-here")[0] == 404, "unknown page gives 404")
    # Guest limits
    for path in ("/reader/1", "/playlist", "/history", "/write-book", "/custom-book", "/admin", "/admin/books/new", "/admin/books/1/edit"):
        s, _, h = g.get(path)
        check(s in (302, 303) and "/login" in where(h), f"guest is sent to sign in: {path}")
    s, _, _ = g.post("/admin/books/1/delete", {}, csrf=False)
    check(s in (302, 303, 400, 403), "guest cannot delete a book")
    check(g.get("/admin")[0] in (302, 303), "admin page is not open to a guest")
    # Registration
    r = Browser(); r.get("/register")
    check(r.post("/register", {"name": "A", "username": "ab", "password": "made-up-pass-1"})[0] == 400, "too short username refused")
    check(r.post("/register", {"name": "A", "username": "okname", "password": "short"})[0] == 400, "too short password refused")
    check(r.post("/register", {"name": "A", "username": "bad name!", "password": "made-up-pass-1"})[0] == 400, "username with bad letters refused")
    check(r.post("/register", {"name": "A", "username": "okname", "password": "made-up-pass-1"}, csrf=False)[0] == 400, "register without token refused")
    check(r.post("/register", {"name": "Test User", "username": "TestUser", "password": "made-up-pass-1"})[0] == 303, "register works (upper case name)")
    r2 = Browser(); r2.get("/register")
    check(r2.post("/register", {"name": "X", "username": "testuser", "password": "made-up-pass-1"})[0] == 409, "same username in lower case is refused")
    # Login
    l = Browser(); l.get("/login")
    s, html, _ = l.post("/login", {"username": "testuser", "password": "wrong-password"})
    check(s in (400, 401) and "Sign in" in html, "wrong password refused")
    s1, h1, _ = l.post("/login", {"username": "nobody", "password": "wrong-password"})
    check(s1 == s and h1.count("Invalid") == html.count("Invalid"), "unknown user gets the same answer")
    check(l.post("/login", {"username": "testuser", "password": "made-up-pass-1"}, csrf=False)[0] == 400, "login without token refused")
    l.get("/login?next=//evil.example")
    s, _, h = l.post("/login", {"username": "testuser", "password": "made-up-pass-1"})
    check(s == 303 and "evil" not in where(h) and "evil" not in h.get("Location", ""), "login does not redirect to another site")
    check(l.get("/admin")[0] in (302, 303, 403), "normal user cannot open admin")
    check(l.post("/admin/books/1/delete", {})[0] in (302, 303, 403), "normal user cannot delete")
    check(g.get("/book/1")[0] == 200 and l.get("/book/1")[0] == 200, "book page opens when signed in")
    # Reader
    s, html, _ = l.get("/reader/1")
    check(s == 200 and "Page 1" in html or "1 / 3" in html or "page" in html.lower(), "reader opens")
    for q in ("page=0", "page=99999", "page=abc", "page=-3", "page="):
        check(l.get("/reader/1?" + q)[0] == 200, f"reader survives {q}")
    check(l.get("/reader/9999")[0] == 404 and l.get("/reader/abc")[0] == 404, "reader: missing book gives 404")
    check(l.get("/reader/1/pdf")[0] in (404, 400), "pdf route for a TXT book is refused")
    check(l.get("/reader/4/pdf")[0] in (200, 404), "pdf route does not crash")
    check(l.get("/static/../users.txt")[0] in (400, 403, 404) and "pbkdf2" not in rawget(l, "/static/../users.txt"), "static folder does not leak files")
    check("pbkdf2" not in rawget(l, "/static/%2e%2e/data/users.txt"), "encoded path does not leak files")
    # Profile picture (a cute animal drawn from the username) and the profile page
    s, svg, h = g.get("/avatar/testuser")
    check(s == 200 and "svg" in h.get("Content-Type", "") and svg.startswith("<svg"), "avatar is an SVG picture")
    check(g.get("/avatar/testuser")[1] == svg, "the same name always gets the same picture")
    check(g.get("/avatar/someone-else")[1] != svg or g.get("/avatar/another_name")[1] != svg, "different names can get different pictures")
    check("<script" not in rawget(g, "/avatar/%3Cscript%3Ealert(1)%3C%2Fscript%3E"), "avatar never echoes the name")
    check(g.get("/avatar/" + "x" * 500)[0] == 200, "a very long name is safe")
    s, _, h = g.get("/profile")
    check(s in (302, 303) and "/login" in where(h), "guest is sent to sign in: /profile")
    l.get("/login")
    check(l.post("/login", {"username": "testuser", "password": "made-up-pass-1"})[0] == 303, "sign in again")
    s, html, _ = l.get("/profile")
    check(s == 200 and "testuser" in html and "/avatar/testuser" in html and "Posted books" in html, "profile shows the name, picture and numbers")
    check('src="/avatar/testuser"' in l.get("/")[1], "the picture is in the menu on every page")
    # Registration needs only a username and a password
    n = Browser(); n.get("/register")
    check(n.post("/register", {"username": "onlyname", "password": "made-up-pass-1"})[0] == 303, "register with only a username and a password")
    # Upload
    check(multipart(l, "/custom-book", {"title": "T", "author": "A", "category": "C"}, {"file": ("a.txt", b"hello")}, csrf=False)[0] == 400, "upload without token refused")
    check(multipart(l, "/custom-book", {"title": "T", "author": "A", "category": "C"}, {"file": ("a.exe", b"hello")})[0] == 400, "upload of .exe refused")
    check(multipart(l, "/custom-book", {"title": "T", "author": "A", "category": "C"}, {"file": ("a.pdf", b"not a pdf")})[0] == 400, "fake pdf refused")
    check(multipart(l, "/custom-book", {"title": "T", "author": "A", "category": "C"}, {"file": ("a.txt", b"")})[0] == 400, "empty file refused")
    check(multipart(l, "/custom-book", {"title": "T", "author": "A", "category": "C"}, {})[0] == 400, "upload without a file refused")
    check(multipart(l, "/custom-book", {"title": "", "author": "A", "category": "C"}, {"file": ("a.txt", b"hello")})[0] == 400, "upload without title refused")
    check(multipart(l, "/custom-book", {"title": "T", "author": "A", "category": "C"}, {"file": ("a.txt", b"x" * (5 * 1024 * 1024 + 10))})[0] in (400, 413), "file over 5 MB refused")
    s, html, h = multipart(l, "/custom-book", {"title": "Up <i>one</i>", "author": "Me", "category": "Test"}, {"file": ("a.txt", b"hello upload\f page two")})
    up = where(h).split("/")[-1]
    check(s == 303 and up.isdigit(), "upload of a TXT file works")
    check("page two" in l.get(f"/reader/{up}?page=2")[1], "uploaded TXT has 2 pages")
    check("<i>one</i>" not in rawget(l, "/"), "uploaded title is escaped in the catalog")
    s, _, h = multipart(l, "/custom-book", {"title": "PDF one", "author": "Me", "category": "Test", "pages": "4"}, {"file": ("a.pdf", b"%PDF-1.4 fake")})
    pid = where(h).split("/")[-1]
    check(s == 303 and l.get(f"/reader/{pid}")[0] == 200, "upload of a PDF file works")
    s, _, h = multipart(l, "/custom-book", {"title": "PDF two", "author": "Me", "category": "Test"}, {"file": ("a.pdf", b"%PDF-1.4 fake")})
    check(s == 400, "PDF with no page count and nothing to count refused")
    real = open("../jolmerl_frontend/mockups/demo-sample.pdf", "rb").read()
    s, _, h = multipart(l, "/custom-book", {"title": "Real PDF", "author": "Me", "category": "Test"}, {"file": ("r.pdf", real)})
    rid = where(h).split("/")[-1]
    check(s == 303 and "3 pages" in l.get(f"/book/{rid}")[1], "PDF pages are counted automatically")
    check("2 views" in l.get(f"/book/{rid}")[1], "book page counts views")
    # Admin
    adm = Browser(); adm.get("/login")
    s, _, _ = adm.post("/login", {"username": "admin", "password": "jolmerl-demo"})
    if s != 303:
        print("SKIP admin checks: the demo admin account is missing")
    else:
        check(adm.get("/admin")[0] == 200, "admin opens the dashboard")
        check(adm.get("/admin/books/new")[0] == 200 and adm.get(f"/admin/books/{up}/edit")[0] == 200, "admin opens the forms")
        check(adm.get("/admin/books/9999/edit")[0] == 404 and adm.get("/admin/books/abc/edit")[0] == 404, "admin edit of a missing book gives 404")
        s, _, h = multipart(adm, "/admin/books/new", {"title": "Admin B", "author": "Ad", "category": "News", "year": "2020", "description": "d"}, {"file": ("b.txt", b"admin text")})
        check(s == 303, "admin adds a book")
        check(multipart(adm, "/admin/books/new", {"title": "Bad year", "author": "Ad", "category": "News", "year": "99999"}, {"file": ("b.txt", b"x")})[0] == 400, "year over 9999 refused")
        check(multipart(adm, "/admin/books/new", {"title": "x" * 121, "author": "Ad", "category": "News"}, {"file": ("b.txt", b"x")})[0] == 400, "title over 120 refused")
        s, _, h = multipart(adm, f"/admin/books/{up}/edit", {"title": "Renamed", "author": "Me", "category": "Test"}, {})
        check(s == 303 and "Renamed" in adm.get("/")[1], "admin edits a book without a new file")
        l.get(f"/reader/{up}?page=2"); l.post("/playlist/add", {"book_id": up})
        check(adm.post(f"/admin/books/{up}/delete", {}, csrf=False)[0] == 400, "delete without token refused")
        check(adm.post(f"/admin/books/{up}/delete", {})[0] == 303, "admin deletes the book")
        check(adm.get(f"/book/{up}")[0] == 404 and l.get(f"/reader/{up}")[0] == 404, "deleted book is gone")
        check(up not in ids(l.get("/history")[1]) and up not in ids(l.get("/playlist")[1]), "deleted book leaves history and playlist")
    # Logout and sessions
    s, _, h = l.post("/logout", {}, csrf=False)
    check(s == 400 and l.get("/playlist")[0] == 200, "logout without token refused")
    check(l.post("/logout", {})[0] == 303 and l.get("/playlist")[0] in (302, 303), "logout ends the session")
    srv.terminate(); srv.wait(); srv = start()
    check(Browser().get("/")[0] == 200, "server restarts with the saved data")
    l2 = Browser(); l2.get("/login")
    check(l2.post("/login", {"username": "testuser", "password": "made-up-pass-1"})[0] == 303, "account survives a restart")
    check("PDF one" in l2.get("/")[1], "uploaded books survive a restart")
finally:
    srv.terminate()
print("FAILED:", failed)
sys.exit(1 if failed else 0)

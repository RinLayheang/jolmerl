"""Loopback-only JolMerl frontend preview. Start with python mockups/demo_server.py."""
import argparse
from collections import defaultdict
from hmac import compare_digest
from io import BytesIO
from pathlib import Path
import re
from secrets import token_hex
from uuid import uuid4

from flask import Flask, abort, flash, get_flashed_messages, redirect, request, send_file, session
from pystache import Renderer
from pypdf import PdfReader
from pypdf.errors import PdfReadError
from werkzeug.security import check_password_hash, generate_password_hash

from demo_data import seed_books

FRONTEND = Path(__file__).resolve().parent.parent
app = Flask(__name__, static_folder=str(FRONTEND / "static"))
app.config.update(SECRET_KEY=token_hex(32), MAX_CONTENT_LENGTH=5 * 1024 * 1024)
books = seed_books()
accounts = {
    name: dict(name=name.title(), password=generate_password_hash("jolmerl-demo"), admin=name == "admin")
    for name in ("reader", "admin")
}
playlists = defaultdict(list, {"reader": ["2", "4"]})
histories = defaultdict(dict, {"reader": {"1": 2}})
drafts = {}
history_orders = {}
NAVIGATION = [
    ("Discover", "/", "discover"),
    ("Playlist", "/playlist", "playlist"),
    ("Reading History", "/history", "history"),
    ("Write a Book", "/write-book", "write"),
    ("Admin", "/admin", "admin"),
]


def username():
    return session.get("username")


def sign_in_to(path):
    session["after_login"] = path
    return redirect("/login", code=303 if request.method == "POST" else 302)


def render(template, active="/", status=200, **context):
    account = accounts.get(username())
    is_admin = bool(account and account["admin"])
    token = session.setdefault("csrf_token", token_hex(24))
    messages = get_flashed_messages()
    navigation = [
        dict(label=label, url=url, icon=icon, active=url == active)
        for label, url, icon in NAVIGATION if url != "/admin" or is_admin
    ]
    model = dict(csrf_token=token, navigation=navigation, user=account, is_admin=is_admin, is_demo=True)
    if messages:
        model["message"] = messages[-1]
    model.update(context)
    output = Renderer(search_dirs=[str(FRONTEND / "templates")], file_extension="").render_name(template + ".html", model)
    return output, status


@app.before_request
def validate_request():
    if request.method == "POST":
        token = session.get("csrf_token", "")
        submitted = request.form.get("csrf_token", "")
        if not token or not compare_digest(token, submitted):
            abort(400)
    if request.path == "/admin" or request.path.startswith("/admin/"):
        if not username():
            return sign_in_to("/admin")
        if not accounts[username()]["admin"]:
            abort(403)


@app.errorhandler(400)
@app.errorhandler(403)
@app.errorhandler(404)
@app.errorhandler(413)
def show_error(error):
    return render("error", status=error.code, heading=error.name, detail=error.description)


def redirect_after_post(path):
    return redirect(path, code=303)


def lookup(book_id):
    book = books.get(book_id)
    if book is None:
        abort(404)
    return book


def book_view(book, source=""):
    book_id = book["id"]
    saved = histories[username()].get(book_id)
    suffix = f"&source={source}" if source else ""
    return dict(book, detail_url=f"/book/{book_id}", saved_page=saved,
                read_url=f"/reader/{book_id}?page={saved or 1}{suffix}",
                total_pages=len(book["pages"]), in_playlist=book_id in playlists[username()])


@app.get("/")
def discover():
    query = request.args.get("q", "").strip()
    category = request.args.get("category", "")
    visible = list(reversed(books.values()))
    categories = sorted({book["category"] for book in visible})
    matches = [
        book_view(book) for book in visible
        if (not category or book["category"] == category)
        and query.casefold() in f'{book["title"]} {book["author"]}'.casefold()
    ]
    filtered = bool(query or category)
    return render("home", query=query, shelf_title="Search results" if filtered else "Recently Added",
                  categories=[dict(name=name, selected=name == category) for name in categories],
                  books=matches if filtered else matches[:7],
                  more_books=matches[7:] if not filtered else [], has_more=not filtered and len(matches) > 7)


@app.get("/book/<book_id>")
def details(book_id):
    return render("book", book=book_view(lookup(book_id)))


@app.route("/login", methods=["GET", "POST"])
def login():
    if request.method == "GET":
        return render("login")
    name = request.form.get("username", "").strip().lower()
    account = accounts.get(name)
    if not account or not check_password_hash(account["password"], request.form.get("password", "")):
        return render("login", status=400, username=name, error="Check your username and password.")
    destination = session.get("after_login") or ("/admin" if account["admin"] else "/")
    session.clear()
    session["username"] = name
    return redirect_after_post(destination)


@app.route("/register", methods=["GET", "POST"])
def register():
    if request.method == "GET":
        return render("register")
    name = request.form.get("name", "").strip()
    handle = request.form.get("username", "").strip().lower()
    password = request.form.get("password", "")
    if not 1 <= len(name) <= 80 or not re.fullmatch(r"[a-z0-9_]{3,24}", handle) or not 8 <= len(password) <= 128:
        return render("register", status=400, name=name, username=handle, error="Check your name, username, and password length.")
    if handle in accounts:
        return render("register", status=409, name=name, username=handle, error="That username is already taken.")
    accounts[handle] = dict(name=name, password=generate_password_hash(password), admin=False)
    destination = session.get("after_login") or "/"
    session.clear()
    session["username"] = handle
    return redirect_after_post(destination)


@app.post("/logout")
def logout():
    session.clear()
    return redirect_after_post("/")


@app.get("/playlist")
def playlist():
    user = username()
    if not user:
        return sign_in_to("/playlist")
    return render("playlist", active="/playlist", playlist=[book_view(books[key], "playlist") for key in playlists[user]])


@app.post("/playlist/<action>")
def change_playlist(action):
    book_id = lookup(request.form.get("book_id"))["id"]
    user = username()
    if not user:
        return sign_in_to(f"/book/{book_id}")
    items = playlists[user]
    if action == "add":
        if book_id not in items:
            items.append(book_id)
        flash("Book saved to your playlist.")
        return redirect_after_post(f"/book/{book_id}")
    if action == "remove":
        if book_id in items:
            items.remove(book_id)
        flash("Book removed from your playlist.")
        return redirect_after_post("/playlist")
    abort(404)


@app.get("/history")
def history():
    user = username()
    if not user:
        return sign_in_to("/history")
    keys = list(reversed(histories[user]))
    history_orders[user] = keys
    return render("history", active="/history", history=[book_view(books[key], "history") for key in keys], has_history=bool(keys))


@app.post("/history/<action>")
def change_history(action):
    user = username()
    if not user:
        return redirect_after_post("/login")
    if action == "clear":
        histories[user].clear()
    elif action == "remove":
        histories[user].pop(request.form.get("book_id"), None)
    else:
        abort(404)
    history_orders.pop(user, None)
    return redirect_after_post("/history")


@app.get("/reader/<book_id>")
def reader(book_id):
    book = lookup(book_id)
    user = username()
    if not user:
        return sign_in_to(f"/reader/{book['id']}")
    history = histories[user]
    page = request.args.get("page", history.get(book_id, 1), type=int)
    total = len(book["pages"])
    page = min(max(1, page), total)
    history.pop(book_id, None)
    history[book_id] = page
    source = request.args.get("source")
    order = []
    active = "/"
    if source == "playlist":
        order, active = playlists[user], "/playlist"
    elif source == "history":
        order, active = history_orders.get(user, []), "/history"
    suffix = f"&source={source}" if order else ""
    previous_book = next_book = None
    if book_id in order:
        index = order.index(book_id)
        if index:
            previous_book = book_view(books[order[index - 1]], source)["read_url"]
        if index + 1 < len(order):
            next_book = book_view(books[order[index + 1]], source)["read_url"]
    base = f"/reader/{book_id}?page="
    return render("reader_pdf" if book["pdf"] else "reader", active=active, book=book_view(book),
                  content=book["pages"][page - 1], pdf_url=f"/reader/{book_id}/pdf",
                  page=page, total_pages=total,
                  prev_page_url=f"{base}{page - 1}{suffix}" if page > 1 else None,
                  next_page_url=f"{base}{page + 1}{suffix}" if page < total else None,
                  prev_book_url=previous_book, next_book_url=next_book,
                  has_book_navigation=bool(previous_book or next_book))


@app.get("/reader/<book_id>/pdf")
def pdf_file(book_id):
    if not username():
        abort(403)
    content = lookup(book_id)["pdf"]
    if content is None:
        abort(404)
    return send_file(BytesIO(content), mimetype="application/pdf")


def form_fields(names):
    return {name: request.form.get(name, "").strip() for name in names}


def text_pages(content):
    if not content.strip() or len(content) > 100_000:
        raise ValueError("Enter text between 1 and 100,000 characters.")
    return [content[index:index + 1600] for index in range(0, len(content), 1600)]


def read_upload(existing):
    upload = request.files.get("file")
    if not upload or not upload.filename:
        if existing:
            return {key: existing[key] for key in ("file_type", "pdf", "pages")}
        raise ValueError("Choose a TXT or PDF file.")
    content = upload.read()
    extension = Path(upload.filename).suffix.lower()
    if extension == ".txt":
        try:
            return dict(file_type="TXT", pdf=None, pages=text_pages(content.decode("utf-8-sig")))
        except UnicodeError:
            raise ValueError("Save the TXT file using UTF-8 encoding.") from None
    if extension == ".pdf":
        try:
            count = len(PdfReader(BytesIO(content)).pages)
            if count == 0:
                raise ValueError
        except (PdfReadError, ValueError, NotImplementedError, KeyError, IndexError):
            raise ValueError("Choose a readable, unencrypted PDF.") from None
        return dict(file_type="PDF", pdf=content, pages=[""] * count)
    raise ValueError("Choose a TXT or PDF file.")


def clean_metadata():
    meta = form_fields(("title", "author", "category", "year", "description"))
    limits = dict(title=120, author=80, category=50)
    if any(not 1 <= len(meta[key]) <= limit for key, limit in limits.items()):
        raise ValueError("Enter a title, author, and category within the field limits.")
    if meta["year"] and not (re.fullmatch(r"[0-9]{1,4}", meta["year"]) and int(meta["year"]) > 0):
        raise ValueError("Enter a year between 1 and 9999.")
    if len(meta["description"]) > 1500:
        raise ValueError("Keep the description under 1,500 characters.")
    return meta


def save_book(metadata, content, existing=None, story=False):
    book = dict(existing) if existing else dict(id=uuid4().hex, cover_url="", story=story)
    book.update(metadata, **content)
    books[book["id"]] = book
    for entries in histories.values():
        if book["id"] in entries:
            entries[book["id"]] = min(entries[book["id"]], len(book["pages"]))
    return book


@app.route("/write-book", methods=["GET", "POST"])
def write_book():
    user = username()
    if not user:
        return sign_in_to("/write-book")
    story = drafts.get(user, dict(title="", category="", content=""))
    if request.method == "GET":
        return render("write_book", active="/write-book", story=[story])
    story = form_fields(("title", "category", "content"))
    try:
        if not 1 <= len(story["title"]) <= 120 or not 1 <= len(story["category"]) <= 50:
            raise ValueError("Enter a title and category within the field limits.")
        pages = text_pages(story["content"])
    except ValueError as error:
        return render("write_book", active="/write-book", status=400, story=[story], error=str(error))
    if request.form.get("intent") == "draft":
        drafts[user] = story
        flash("Draft saved.")
        return redirect_after_post("/write-book")
    if request.form.get("intent") != "publish":
        abort(400)
    book = save_book(dict(title=story["title"], category=story["category"], author=accounts[user]["name"],
                          year="", description=story["content"][:160]),
                     dict(file_type="TXT", pdf=None, pages=pages), story=True)
    drafts.pop(user, None)
    flash("Your book is now in the catalog.")
    return redirect_after_post(f'/book/{book["id"]}')


@app.route("/custom-book", methods=["GET", "POST"])
def custom_book():
    if not username():
        return sign_in_to("/custom-book")
    if request.method == "GET":
        return render("custom_book", active="/write-book")
    try:
        book = save_book(clean_metadata(), read_upload(None))
    except ValueError as error:
        return render("custom_book", active="/write-book", status=400, error=str(error), **form_fields(("title", "author", "category")))
    flash("Book imported.")
    return redirect_after_post(f'/book/{book["id"]}')


@app.get("/admin")
def admin():
    return render("admin/dashboard", active="/admin", books=[book_view(book) for book in reversed(books.values())])


@app.get("/admin/stories")
def stories():
    return render("admin/stories", active="/admin", stories=[book_view(book) for book in books.values() if book.get("story")])


@app.route("/admin/books/new", methods=["GET", "POST"])
@app.route("/admin/books/<book_id>/edit", methods=["GET", "POST"])
def admin_edit(book_id=None):
    existing = lookup(book_id) if book_id else None
    context = dict(active="/admin", form_action=request.path, require_file=not existing,
                   heading="Edit book" if existing else "Add book",
                   file_label="Replace file (optional)" if existing else "Book file")
    data = dict(existing or {})
    if request.method == "POST":
        try:
            save_book(clean_metadata(), read_upload(existing), existing)
        except ValueError as error:
            data.update(form_fields(("title", "author", "category", "year", "description")))
            return render("admin/book_form", status=400, error=str(error), book=[data], **context)
        flash("Book saved.")
        return redirect_after_post("/admin")
    return render("admin/book_form", book=[data], **context)


@app.post("/admin/books/<book_id>/delete")
def admin_delete(book_id):
    lookup(book_id)
    del books[book_id]
    for items in playlists.values():
        if book_id in items:
            items.remove(book_id)
    for entries in histories.values():
        entries.pop(book_id, None)
    history_orders.clear()
    flash("Book deleted.")
    return redirect_after_post("/admin")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8765)
    args = parser.parse_args()
    app.run(host="127.0.0.1", port=args.port, debug=False, threaded=False)

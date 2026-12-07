// Admin dashboard, and adding, editing and deleting books.
// Every /admin route checks the admin role first. /custom-book lets any signed-in
// user add a book (not edit or delete). Every POST also checks the CSRF token.
#include "AdminRoutes.h"
#include "BookView.h"
#include "Multipart.h"
#include "WebUtils.h"

#include <optional>
#include <string>
#include <utility>

using namespace std;

namespace
{
using jolmerl::Book;

const size_t maxRequestBytes = 5 * 1024 * 1024 + 64 * 1024; // 5 MB file + form fields

// What was typed, so the form can be shown again after a mistake.
struct BookFields {
    string title, author, category, year, description, pages;
};

// Returns true if this is an admin. Otherwise fills response.
bool requireAdmin(const crow::request& request, crow::response& response)
{
    // Check on the server. Hiding the menu link is not enough.
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        response = web::signInFirst("/admin");
    else if (!user->isAdmin())
        response = web::errorPage(request, 403, "Not allowed", "Only an admin can open this page.");
    else
        return true;
    return false;
}

// Show the error page for a wrong CSRF token.
crow::response badToken(const crow::request& request)
{
    return web::errorPage(request, 400, "Bad request",
                          "The form has expired. Go back, reload the page and try again.");
}

// Show the error page when the book does not exist.
crow::response missingBook(const crow::request& request)
{
    return web::errorPage(request, 404, "Book not found", "This book is not in the catalog.");
}

// Admin page: the list of all books.
crow::response dashboard(const crow::request& request)
{
    const auto all = jolmerl::getAllBooks();
    crow::json::wvalue::list books;
    for (auto book = all.rbegin(); book != all.rend(); ++book)
        books.push_back(bookView(*book));

    web::Page page = web::makePage(request, "/admin");
    page.context["books"] = std::move(books);
    web::takeMessage(request, page);
    return web::render("admin/dashboard.html", page);
}

// bookId is -1 for a new book.
crow::response showForm(const crow::request& request, int bookId, const BookFields& fields,
                        int status, const string& error)
{
    const bool adding = bookId < 0;
    web::Page page = web::makePage(request, "/admin");
    page.context["heading"] = adding ? "Add book" : "Edit book";
    page.context["form_action"] =
        adding ? string("/admin/books/new") : "/admin/books/" + to_string(bookId) + "/edit";
    page.context["file_label"] = adding ? "Book file (TXT or PDF, up to 5 MB)"
                                        : "Replace file (optional)";
    page.context["require_file"] = adding;
    page.context["ask_pdf_pages"] = true;
    page.context["pages"] = fields.pages;

    crow::json::wvalue book;
    book["title"] = fields.title;
    book["author"] = fields.author;
    book["category"] = fields.category;
    book["year"] = fields.year;
    book["description"] = fields.description;
    page.context["book"] = std::move(book);
    if (!error.empty())
        page.context["error"] = error;
    return web::render("admin/book_form.html", page, status);
}

// The upload page for any signed-in user. It can only add a new book.
crow::response showUploadForm(const crow::request& request, const BookFields& fields,
                              int status, const string& error)
{
    web::Page page = web::makePage(request, "/write-book");
    page.context["ask_pdf_pages"] = true;
    page.context["title"] = fields.title;
    page.context["author"] = fields.author;
    page.context["category"] = fields.category;
    page.context["description"] = fields.description;
    page.context["pages"] = fields.pages;
    if (!error.empty())
        page.context["error"] = error;
    return web::render("custom_book.html", page, status);
}

// Remove spaces from the start and the end.
string trim(const string& value)
{
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return "";
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

// Browsers send line breaks as CR LF.
string cleanLines(const string& value)
{
    string out;
    for (char ch : value)
        if (ch != '\r')
            out += ch;
    return out;
}

// Count the pages of a PDF without a PDF library.
// Look for page objects ("/Type /Page", but not "/Type /Pages").
// If the file hides them (compressed), use the biggest "/Count N" instead.
// Returns 0 when the pages cannot be counted.
int countPdfPages(const string& data)
{
    int pageObjects = 0;
    int biggestCount = 0;
    for (size_t at = data.find("/Type"); at != string::npos; at = data.find("/Type", at + 5)) {
        size_t next = at + 5;
        while (next < data.size() && isspace(static_cast<unsigned char>(data[next])))
            next++;
        if (data.compare(next, 5, "/Page") == 0 && data.compare(next, 6, "/Pages") != 0)
            pageObjects++;
    }
    for (size_t at = data.find("/Count"); at != string::npos; at = data.find("/Count", at + 6)) {
        size_t next = at + 6;
        while (next < data.size() && isspace(static_cast<unsigned char>(data[next])))
            next++;
        int number = 0;
        while (next < data.size() && isdigit(static_cast<unsigned char>(data[next])) && number < 100000)
            number = number * 10 + (data[next++] - '0');
        biggestCount = max(biggestCount, number);
    }
    return pageObjects > 0 ? pageObjects : biggestCount;
}

// Check the book form. Returns an error message, or "" if all is fine.
string checkFields(const BookFields& fields)
{
    if (fields.title.empty() || fields.title.size() > 120 ||
        fields.author.empty() || fields.author.size() > 80 ||
        fields.category.empty() || fields.category.size() > 50)
        return "Enter a title, author, and category within the field limits.";
    if (!fields.year.empty() && (fields.year.size() > 4 || web::parseId(fields.year) < 1))
        return "Enter a year between 1 and 9999.";
    if (fields.description.size() > 1500)
        return "Keep the description under 1,500 characters.";
    return "";
}

// Save a new book (bookId -1) or the changes to a book.
// userUpload is true for /custom-book. The caller must check the user first.
// If any step fails, the earlier steps are undone, so no half-made book is left.
crow::response saveBook(const crow::request& request, int bookId, bool userUpload = false)
{
    if (request.body.size() > maxRequestBytes)
        return web::errorPage(request, 413, "File too large", "Upload a file of 5 MB or less.");

    web::UploadForm form;
    if (!web::parseUpload(request, form))
        return web::errorPage(request, 400, "Bad request", "The form could not be read.");
    // formData() reads normal forms only, so compare the token here.
    const string token = web::cookie(request, web::csrfCookie);
    if (token.size() != 32 || web::value(form, "csrf_token") != token)
        return badToken(request);

    const bool adding = bookId < 0;
    const Book* found = adding ? nullptr : jolmerl::findBook(bookId);
    if (!adding && !found)
        return missingBook(request);

    BookFields fields;
    fields.title = trim(web::value(form, "title"));
    fields.author = trim(web::value(form, "author"));
    fields.category = trim(web::value(form, "category"));
    fields.year = trim(web::value(form, "year"));
    fields.description = cleanLines(trim(web::value(form, "description")));
    fields.pages = trim(web::value(form, "pages"));

    // After a mistake, show the same form that was sent.
    const auto again = [&](int status, const string& message) {
        return userUpload ? showUploadForm(request, fields, status, message)
                          : showForm(request, bookId, fields, status, message);
    };

    string error = checkFields(fields);
    if (!error.empty())
        return again(400, error);

    // The old book and file, kept so a failed save can be undone.
    // optional: empty for a new book. (Book refuses a "blank" value.)
    optional<Book> previous;
    string previousContent;
    if (!adding) {
        previous = *found;
        jolmerl::readBookFile(*previous, previousContent);
    }

    string fileType = adding ? "" : previous->getFiletype();
    string filePath = adding ? "" : previous->getFilepath();
    int totalPages = adding ? 0 : previous->getTotalpage();

    const auto upload = form.find("file");
    const bool hasFile = upload != form.end() && !upload->second.fileName.empty();
    if (adding && !hasFile)
        return again(400, "Choose a TXT or PDF file.");

    if (hasFile) {
        fileType = jolmerl::checkUpload(upload->second.fileName, upload->second.data, error);
        if (fileType.empty())
            return again(400, error);
    }

    // Count pages. A typed number wins. If it is empty, count the PDF pages automatically.
    const bool typedPages = !fields.pages.empty();
    int pdfPages = web::parseId(fields.pages);
    if (fileType == "pdf" && hasFile && !typedPages)
        pdfPages = countPdfPages(upload->second.data);
    if (fileType == "pdf" && (hasFile || typedPages)) {
        if (pdfPages < 1 || pdfPages > 5000)
            return again(400, typedPages ? "Enter the number of pages of the PDF (1 to 5000)."
                                         : "We could not count the pages of this PDF. Please type the number of pages.");
        totalPages = pdfPages;
    }
    if (fileType == "txt" && hasFile)
        totalPages = static_cast<int>(
            jolmerl::splitPages(cleanLines(upload->second.data)).size());

    const int id = adding ? jolmerl::nextBookId() : bookId;
    if (hasFile) {
        const string data = fileType == "txt" ? cleanLines(upload->second.data)
                                              : upload->second.data;
        if (!jolmerl::saveBookFile(id, fileType, data, filePath))
            return again(500, "The file could not be saved.");
    }

    const jolmerl::User* poster = web::currentUser(request);
    const int postedBy = adding ? (poster ? poster->id() : 0) : previous->getPostedby();
    const Book book(id, fields.title, fields.author, fields.category, filePath, fileType,
                    totalPages, postedBy,
                    fields.year.empty() ? 0 : web::parseId(fields.year), fields.description);

    const bool changed = adding ? jolmerl::addBook(book) : jolmerl::updateBook(book);
    const bool saved = changed && jolmerl::saveBooks();
    if (!saved) {
        string oldPath;
        if (adding) {
            if (changed)
                jolmerl::deleteBook(id);
            jolmerl::removeBookFile(book);
        } else {
            if (changed)
                jolmerl::updateBook(*previous);
            if (hasFile)
                jolmerl::saveBookFile(id, previous->getFiletype(), previousContent, oldPath);
        }
        return again(500, "The book could not be saved. Try again.");
    }
    const string next = userUpload ? "/book/" + to_string(id) : string("/admin");
    return web::redirectWithMessage(next, "saved");
}

// Delete a book, its file, and its history and playlist records.
crow::response removeBook(const crow::request& request, int bookId)
{
    if (!web::validCsrf(request, web::formData(request)))
        return badToken(request);
    const Book* found = jolmerl::findBook(bookId);
    if (!found)
        return missingBook(request);
    const Book book = *found;

    jolmerl::deleteBook(bookId);
    if (!jolmerl::saveBooks()) {
        jolmerl::addBook(book); // undo
        return web::errorPage(request, 500, "Not deleted", "The change could not be saved.");
    }
    jolmerl::removeBookFile(book);
    jolmerl::removeFromAllHistories(bookId);
    jolmerl::removeFromAllPlaylists(bookId);
    return web::redirectWithMessage("/admin", "deleted");
}

// Admin page: add a new book.
crow::response newBook(const crow::request& request)
{
    crow::response denied;
    if (!requireAdmin(request, denied))
        return denied;
    if (request.method == crow::HTTPMethod::Post)
        return saveBook(request, -1);
    return showForm(request, -1, BookFields{}, 200, "");
}

// Page where a signed-in user uploads a book.
crow::response uploadBook(const crow::request& request)
{
    if (!web::currentUser(request))
        return web::signInFirst("/custom-book");
    if (request.method == crow::HTTPMethod::Post)
        return saveBook(request, -1, true);
    return showUploadForm(request, BookFields{}, 200, "");
}

// Admin page: change a book.
crow::response editBook(const crow::request& request, const string& id)
{
    crow::response denied;
    if (!requireAdmin(request, denied))
        return denied;
    const int number = web::parseId(id);
    if (number < 0)
        return missingBook(request);
    if (request.method == crow::HTTPMethod::Post)
        return saveBook(request, number);

    const Book* book = jolmerl::findBook(number);
    if (!book)
        return missingBook(request);
    BookFields fields;
    fields.title = book->getTitle();
    fields.author = book->getAuthor();
    fields.category = book->getCategory();
    fields.year = book->getYear() == 0 ? "" : to_string(book->getYear());
    fields.description = book->getDescrip();
    if (book->getFiletype() == "pdf")
        fields.pages = to_string(book->getTotalpage());
    return showForm(request, number, fields, 200, "");
}
}

// Connect the admin URLs to the functions above.
void registerAdminRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/admin")([](const crow::request& request) {
        crow::response denied;
        if (!requireAdmin(request, denied))
            return denied;
        return dashboard(request);
    });

    // Stories are an extra (Final checkpoint).
    CROW_ROUTE(app, "/admin/stories")([](const crow::request& request) {
        return web::notReady(request, web::Access::Admin, "/admin", "/admin");
    });

    // Any signed-in user can add a book.
    CROW_ROUTE(app, "/custom-book").methods(crow::HTTPMethod::Get, crow::HTTPMethod::Post)
    ([](const crow::request& request) { return uploadBook(request); });

    CROW_ROUTE(app, "/admin/books/new").methods(crow::HTTPMethod::Get, crow::HTTPMethod::Post)
    ([](const crow::request& request) { return newBook(request); });

    CROW_ROUTE(app, "/admin/books/<string>/edit")
        .methods(crow::HTTPMethod::Get, crow::HTTPMethod::Post)
    ([](const crow::request& request, const string& id) { return editBook(request, id); });

    CROW_ROUTE(app, "/admin/books/<string>/delete").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request, const string& id) {
        crow::response denied;
        if (!requireAdmin(request, denied))
            return denied;
        const int number = web::parseId(id);
        return number < 0 ? missingBook(request) : removeBook(request, number);
    });
}

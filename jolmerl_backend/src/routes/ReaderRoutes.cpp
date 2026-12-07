// Read a TXT or PDF book.
// Check the user -> find the book -> choose the page -> save it -> show the page.
#include "ReaderRoutes.h"
#include "BookView.h"
#include "WebUtils.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

namespace
{
using jolmerl::Book;

// Find the book from the ID in the URL. Returns nullptr if there is none.
const Book* bookFromAddress(const string& id)
{
    const int number = web::parseId(id);
    return number < 0 ? nullptr : jolmerl::findBook(number);
}

// Show the error page when the book does not exist.
crow::response missingBook(const crow::request& request)
{
    return web::errorPage(request, 404, "Book not found",
                          "This book is unavailable. Return to Discover to browse the catalog.");
}

// Show the error page when the book file is missing.
crow::response missingFile(const crow::request& request)
{
    return web::errorPage(request, 404, "File not found",
                          "The file of this book could not be opened.");
}

// The page to show: ?page= first, then the saved page, then 1. Always 1..total.
int choosePage(const crow::request& request, int saved, int total)
{
    int page = saved > 0 ? saved : 1;
    if (const char* asked = request.url_params.get("page")) {
        const int number = web::parseId(asked);
        if (number >= 0)
            page = number;
    }
    return max(1, min(page, total));
}

// Reader page: show one page of a book and save the page in the history.
crow::response read(const crow::request& request, const string& id)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user) {
        const int number = web::parseId(id);
        return web::signInFirst(number < 0 ? "/" : "/reader/" + to_string(number));
    }
    const Book* found = bookFromAddress(id);
    if (!found)
        return missingBook(request);
    const Book book = *found; // keep our own copy

    const bool pdf = book.getFiletype() == "pdf";
    string content;
    if (!jolmerl::readBookFile(book, content))
        return missingFile(request);

    vector<string> pages;
    if (!pdf)
        pages = jolmerl::splitPages(content);
    const int total = pdf ? max(1, book.getTotalpage()) : static_cast<int>(pages.size());
    const int page = choosePage(request, jolmerl::getSavedPage(user->id(), book.getID()), total);

    jolmerl::addToHistory(user->id(), book.getID(), page);
    const bool saved = jolmerl::saveHistory(user->id());

    const string base = "/reader/" + to_string(book.getID());
    web::Page view = web::makePage(request, "/");
    view.context["book"] = bookView(book);
    view.context["page"] = page;
    view.context["total_pages"] = total;
    view.context["percent"] = page * 100 / total; // for the progress bar
    if (page > 1)
        view.context["prev_page_url"] = base + "?page=" + to_string(page - 1);
    if (page < total)
        view.context["next_page_url"] = base + "?page=" + to_string(page + 1);
    if (!saved)
        view.context["error"] = "Your reading position could not be saved.";
    // Previous and next BOOK, when the reader is opened from the History page
    // (source=history: the book read before and after) or from the Playlist page
    // (source=playlist: the book before and after in the playlist).
    const char* source = request.url_params.get("source");
    const string from = source != nullptr ? string(source) : string();
    if (from == "history" || from == "playlist") {
        const bool history = from == "history";
        const string back = "?source=" + from;
        int other = 0;
        bool any = false;
        const bool hasPrevious = history ? jolmerl::historyNeighbour(user->id(), book.getID(), true, other)
                                         : jolmerl::playlistNeighbour(user->id(), book.getID(), true, other);
        if (hasPrevious && jolmerl::findBook(other)) {
            view.context["prev_book_url"] = "/reader/" + to_string(other) + back;
            any = true;
        }
        const bool hasNext = history ? jolmerl::historyNeighbour(user->id(), book.getID(), false, other)
                                     : jolmerl::playlistNeighbour(user->id(), book.getID(), false, other);
        if (hasNext && jolmerl::findBook(other)) {
            view.context["next_book_url"] = "/reader/" + to_string(other) + back;
            any = true;
        }
        if (any)
            view.context["has_book_navigation"] = true;
    }

    if (pdf) {
        view.context["pdf_url"] = base + "/pdf";
        return web::render("reader_pdf.html", view);
    }
    view.context["content"] = pages[static_cast<size_t>(page - 1)];
    return web::render("reader.html", view);
}

// The PDF file itself. It is never in static/, so only this route can send it.
crow::response pdfFile(const crow::request& request, const string& id)
{
    if (!web::currentUser(request)) {
        const int number = web::parseId(id);
        return web::signInFirst(number < 0 ? "/" : "/reader/" + to_string(number));
    }
    const Book* found = bookFromAddress(id);
    if (!found || found->getFiletype() != "pdf")
        return missingBook(request);

    string content;
    if (!jolmerl::readBookFile(*found, content))
        return missingFile(request);

    crow::response response(200, content);
    response.set_header("Content-Type", "application/pdf");
    response.set_header("Content-Disposition", "inline");
    response.set_header("X-Content-Type-Options", "nosniff");
    response.set_header("Cache-Control", "private, no-store");
    return response;
}
}

// Connect the reader URLs to the functions above.
void registerReaderRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/reader/<string>")([](const crow::request& request, const string& id) {
        return read(request, id);
    });

    CROW_ROUTE(app, "/reader/<string>/pdf")([](const crow::request& request, const string& id) {
        return pdfFile(request, id);
    });
}

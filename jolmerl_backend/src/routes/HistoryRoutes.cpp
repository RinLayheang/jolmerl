// The reading history page: a list with Resume, Remove and Clear.
// Check the user -> use TeamApi -> save -> show the page or redirect.
#include "HistoryRoutes.h"
#include "BookView.h"
#include "WebUtils.h"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

namespace
{
// Show the error page for a wrong CSRF token.
crow::response badToken(const crow::request& request)
{
    return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");
}

// History page: the books the user read, newest first.
crow::response showHistory(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/history");

    crow::json::wvalue::list rows;
    for (const jolmerl::HistoryEntry& entry : jolmerl::getHistory(user->id())) {
        const jolmerl::Book* book = jolmerl::findBook(entry.bookId);
        if (!book)
            continue; // the book was deleted
        crow::json::wvalue row = bookView(*book);
        const int total = max(1, book->getTotalpage());
        row["saved_page"] = max(1, min(entry.lastPage, total));
        row["total_pages"] = total;
        row["read_url"] = "/reader/" + to_string(book->getID()) + "?source=history";
        rows.push_back(move(row));
    }

    web::Page page = web::makePage(request, "/history");
    web::takeMessage(request, page);
    page.context["has_history"] = !rows.empty();
    page.context["history"] = move(rows);
    return web::render("history.html", page);
}

// Remove one book from the history.
crow::response removeBook(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/history");
    const crow::query_string form = web::formData(request);
    if (!web::validCsrf(request, form))
        return badToken(request);

    const int bookId = web::parseId(web::field(form, "book_id"));
    if (bookId >= 0 && jolmerl::removeFromHistory(user->id(), bookId) &&
        !jolmerl::saveHistory(user->id()))
        return web::errorPage(request, 500, "Not removed", "The change could not be saved.");
    return web::redirectWithMessage("/history", "removed");
}

// Remove every book from the history.
crow::response clearAll(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/history");
    if (!web::validCsrf(request, web::formData(request)))
        return badToken(request);

    jolmerl::clearHistory(user->id());
    if (!jolmerl::saveHistory(user->id()))
        return web::errorPage(request, 500, "Not cleared", "The change could not be saved.");
    return web::redirectWithMessage("/history", "cleared");
}
}

// Connect the history URLs to the functions above.
void registerHistoryRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/history")
    ([](const crow::request& request) { return showHistory(request); });

    CROW_ROUTE(app, "/history/remove").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return removeBook(request); });

    CROW_ROUTE(app, "/history/clear").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return clearAll(request); });
}

// Discover (home and search), book details, and the write/import pages.
#include "BookRoutes.h"
#include "BookView.h"
#include "WebUtils.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

namespace
{
using jolmerl::Book;

const size_t shelfSize = 7; // books on the "Recently Added" shelf

// Make the text lower case, for searching.
string lower(string value)
{
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return value;
}

// Read one value from the URL (for example ?q=story).
string parameter(const crow::request& request, const char* name)
{
    const char* value = request.url_params.get(name);
    return value ? value : "";
}

// Discover page: the list of books with search and filter.
crow::response discover(const crow::request& request)
{
    const string query = parameter(request, "q");
    const string category = parameter(request, "category");
    const string wanted = lower(query);
    const bool filtered = !query.empty() || !category.empty();

    const vector<Book> all = jolmerl::getAllBooks();
    set<string> categoryNames;
    crow::json::wvalue::list books;
    crow::json::wvalue::list moreBooks;
    // Walk backwards so the newest book comes first.
    for (auto book = all.rbegin(); book != all.rend(); ++book)
    {
        categoryNames.insert(book->getCategory());
        const string searchable = lower(book->getTitle() + " " + book->getAuthor());
        if ((!category.empty() && category != book->getCategory()) ||
            searchable.find(wanted) == string::npos)
            continue;

        if (filtered || books.size() < shelfSize)
            books.push_back(bookView(*book));
        else
            moreBooks.push_back(bookView(*book));
    }

    crow::json::wvalue::list categories;
    for (const auto& name : categoryNames)
        categories.emplace_back(crow::json::wvalue{{"name", name}, {"selected", name == category}});

    web::Page page = web::makePage(request, "/");
    // A "Continue reading" card for a signed-in user: the book read last.
    if (!filtered) {
        if (const jolmerl::User* user = web::currentUser(request)) {
            for (const auto& entry : jolmerl::getHistory(user->id())) {
                const Book* last = jolmerl::findBook(entry.bookId);
                if (!last)
                    continue; // the book was deleted
                crow::json::wvalue resume = bookView(*last);
                resume["saved_page"] = entry.lastPage;
                resume["total_pages"] = last->getTotalpage();
                resume["percent"] = last->getTotalpage() > 0
                                        ? min(100, entry.lastPage * 100 / last->getTotalpage()) : 0;
                page.context["resume"] = std::move(resume);
                break;
            }
        }
    }
    page.context["query"] = query;
    page.context["shelf_title"] = filtered ? "Search results" : "Recently Added";
    page.context["categories"] = std::move(categories);
    page.context["has_more"] = !moreBooks.empty();
    page.context["books"] = std::move(books);
    page.context["more_books"] = std::move(moreBooks);
    return web::render("home.html", page);
}

// Book details page.
crow::response details(const crow::request& request, const string& id)
{
    const int number = web::parseId(id);
    const Book* book = number < 0 ? nullptr : jolmerl::findBook(number);
    if (!book)
        return web::errorPage(request, 404, "Book not found",
                              "This book is unavailable. Return to Discover to browse the catalog.");

    // Count this visit first, so the number on the page includes it.
    jolmerl::addBookView(book->getID());
    crow::json::wvalue view = bookView(*book);
    view["total_pages"] = book->getTotalpage();
    // "Continue reading" when this user has a saved page.
    if (const jolmerl::User* user = web::currentUser(request)) {
        const int saved = jolmerl::getSavedPage(user->id(), book->getID());
        if (saved > 0) {
            view["saved_page"] = saved;
            view["percent"] = book->getTotalpage() > 0 ? min(100, saved * 100 / book->getTotalpage()) : 0;
        }
        view["in_playlist"] = jolmerl::inPlaylist(user->id(), book->getID());
    }

    web::Page page = web::makePage(request, "/");
    page.context["book"] = std::move(view);
    web::takeMessage(request, page); // "Book saved." after an upload
    return web::render("book.html", page);
}
}

// Connect the book URLs to the functions above.
void registerBookRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/")([](const crow::request& request) {
        return discover(request);
    });

    CROW_ROUTE(app, "/book/<string>")([](const crow::request& request, const string& id) {
        return details(request, id);
    });
}

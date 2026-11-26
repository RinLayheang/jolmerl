#include "BookRoutes.h"
#include "models/Book.h"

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

// Sample books shared by Discover and Details until Library is wired in.
// Arguments: id, title, author, category, filePath, fileType, totalPages,
// postedBy, year, description. The file paths and page counts are placeholders.
const vector<Book>& previewBooks()
{
    static const vector<Book> books{
        {1, "The Last Lighthouse", "Mara Reyes", "Adventure", "data/books/1.txt", "txt", 3, 0,
         2026, "A storm isolates a young keeper on a remote island."},
        {2, "Letters from a Small Town", "Eli Navarro", "Literary", "data/books/2.txt", "txt", 3, 0,
         2026, "A stack of old letters brings two neighbors together."},
        {4, "A Map of Small Things", "Nora Bell", "Travel", "data/books/4.pdf", "pdf", 3, 0,
         2026, "An illustrated guide to the overlooked details of a city."},
    };
    return books;
}

string lower(string value)
{
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return value;
}

string upper(string value)
{
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    return value;
}

string parameter(const crow::request& request, const char* name)
{
    const char* value = request.url_params.get(name);
    return value ? value : "";
}

crow::mustache::context previewContext()
{
    crow::json::wvalue::list navigation;
    navigation.emplace_back(crow::json::wvalue{
        {"label", "Discover"}, {"url", "/"}, {"icon", "discover"}, {"active", true}});

    crow::mustache::context context;
    context["catalog_preview"] = true;
    context["navigation"] = std::move(navigation);
    return context;
}

crow::json::wvalue bookView(const Book& book)
{
    const string id = to_string(book.id());
    crow::json::wvalue row;
    row["id"] = id;
    row["title"] = book.title();
    row["author"] = book.author();
    row["category"] = book.category();
    if (book.year() != 0)
        row["year"] = book.year();
    row["file_type"] = upper(book.fileType());
    row["description"] = book.description();
    row["detail_url"] = "/book/" + id;
    row["cover_url"] = "/static/img/demo/" + id + ".jpg";
    return row;
}

crow::response renderPage(const char* name, const crow::mustache::context& context, int status = 200)
{
    crow::response response(status, crow::mustache::load(name).render(context));
    response.set_header("Content-Type", "text/html; charset=utf-8");
    return response;
}

crow::mustache::context discoverContext(const crow::request& request)
{
    const string query = parameter(request, "q");
    const string category = parameter(request, "category");
    const string normalizedQuery = lower(query);
    set<string> categoryNames;
    crow::json::wvalue::list books;
    for (const auto& book : previewBooks())
    {
        categoryNames.insert(book.category());
        const auto searchable = lower(book.title() + " " + book.author());
        if ((!category.empty() && category != book.category()) ||
            searchable.find(normalizedQuery) == string::npos)
            continue;

        books.push_back(bookView(book));
    }

    crow::json::wvalue::list categories;
    for (const auto& name : categoryNames)
    {
        categories.emplace_back(crow::json::wvalue{{"name", name}, {"selected", name == category}});
    }

    auto context = previewContext();
    context["query"] = query;
    context["shelf_title"] = query.empty() && category.empty() ? "Recently Added" : "Search results";
    context["books"] = std::move(books);
    context["categories"] = std::move(categories);
    return context;
}
}

void registerBookRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/")([](const crow::request& request) {
        return renderPage("home.html", discoverContext(request));
    });

    CROW_ROUTE(app, "/book/<string>")([](const string& id) {
        const auto& books = previewBooks();
        const auto book = find_if(books.begin(), books.end(),
                                  [&id](const Book& candidate) {
                                      return to_string(candidate.id()) == id;
                                  });
        auto context = previewContext();
        if (book == books.end())
        {
            context["heading"] = "Book not found";
            context["detail"] = "This book is unavailable. Return to Discover to browse the catalog.";
            return renderPage("error.html", context, 404);
        }
        context["book"] = bookView(*book);
        return renderPage("book.html", context);
    });
}

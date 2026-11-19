#include "BookRoutes.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <set>
#include <string>
#include <string_view>
#include <utility>

namespace
{
struct PreviewBook
{
    const char* id;
    const char* title;
    const char* author;
    const char* category;
    const char* fileType;
    const char* description;
};

// Catalog fixtures shared by Discover and Details until Library is wired in.
constexpr std::array<PreviewBook, 3> previewBooks{{
    {"1", "The Last Lighthouse", "Mara Reyes", "Adventure", "TXT",
     "A storm isolates a young keeper on a remote island."},
    {"2", "Letters from a Small Town", "Eli Navarro", "Literary", "TXT",
     "A stack of old letters brings two neighbors together."},
    {"4", "A Map of Small Things", "Nora Bell", "Travel", "PDF",
     "An illustrated guide to the overlooked details of a city."},
}};

std::string lower(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

std::string parameter(const crow::request& request, const char* name)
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

crow::json::wvalue bookView(const PreviewBook& book)
{
    crow::json::wvalue row;
    row["id"] = book.id;
    row["title"] = book.title;
    row["author"] = book.author;
    row["category"] = book.category;
    row["year"] = 2026;
    row["file_type"] = book.fileType;
    row["description"] = book.description;
    row["detail_url"] = std::string("/book/") + book.id;
    row["cover_url"] = std::string("/static/img/demo/") + book.id + ".jpg";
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
    const std::string query = parameter(request, "q");
    const std::string category = parameter(request, "category");
    const std::string normalizedQuery = lower(query);
    std::set<std::string> categoryNames;
    crow::json::wvalue::list books;
    for (const auto& book : previewBooks)
    {
        categoryNames.insert(book.category);
        const auto searchable = lower(std::string(book.title) + " " + book.author);
        if ((!category.empty() && category != book.category) ||
            searchable.find(normalizedQuery) == std::string::npos)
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

    CROW_ROUTE(app, "/book/<string>")([](const std::string& id) {
        const auto book = std::find_if(previewBooks.begin(), previewBooks.end(),
                                       [&id](const PreviewBook& candidate) {
                                           return std::string_view(candidate.id) == id;
                                       });
        auto context = previewContext();
        if (book == previewBooks.end())
        {
            context["heading"] = "Book not found";
            context["detail"] = "This book is unavailable. Return to Discover to browse the catalog.";
            return renderPage("error.html", context, 404);
        }
        context["book"] = bookView(*book);
        return renderPage("book.html", context);
    });
}

// Admin dashboard. Adding, editing and deleting books come in Check 2.
#include "AdminRoutes.h"
#include "BookView.h"
#include "WebUtils.h"

#include <string>
#include <utility>

using namespace std;

namespace
{
crow::response dashboard(const crow::request& request)
{
    // Check on the server. Hiding the menu link is not enough.
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/admin");
    if (!user->isAdmin())
        return web::errorPage(request, 403, "Not allowed", "Only an admin can open this page.");

    const auto all = jolmerl::getAllBooks();
    crow::json::wvalue::list books;
    for (auto book = all.rbegin(); book != all.rend(); ++book)
        books.push_back(bookView(*book));

    web::Page page = web::makePage(request, "/admin");
    page.context["books"] = std::move(books);
    return web::render("admin/dashboard.html", page);
}

crow::response later(const crow::request& request)
{
    if (request.method == crow::HTTPMethod::Post &&
        !web::validCsrf(request, web::formData(request)))
        return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");
    return web::notReady(request, web::Access::Admin, "/admin", "/admin");
}
}

void registerAdminRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/admin")([](const crow::request& request) { return dashboard(request); });

    CROW_ROUTE(app, "/admin/stories")
    ([](const crow::request& request) { return later(request); });

    CROW_ROUTE(app, "/admin/books/new").methods(crow::HTTPMethod::Get, crow::HTTPMethod::Post)
    ([](const crow::request& request) { return later(request); });

    CROW_ROUTE(app, "/admin/books/<string>/edit")
        .methods(crow::HTTPMethod::Get, crow::HTTPMethod::Post)
    ([](const crow::request& request, const string&) { return later(request); });

    CROW_ROUTE(app, "/admin/books/<string>/delete").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request, const string&) { return later(request); });
}

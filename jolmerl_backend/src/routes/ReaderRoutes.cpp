// Reader pages come in Check 2. For now they require sign-in and say "Coming soon".
#include "ReaderRoutes.h"
#include "WebUtils.h"

#include <string>

namespace
{
crow::response later(const crow::request& request)
{
    if (request.method == crow::HTTPMethod::Post &&
        !web::validCsrf(request, web::formData(request)))
        return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");
    return web::notReady(request, web::Access::SignedIn, "/", "/");
}
}

void registerReaderRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/reader/<string>")
    ([](const crow::request& request, const std::string&) { return later(request); });

    CROW_ROUTE(app, "/reader/<string>/pdf")
    ([](const crow::request& request, const std::string&) { return later(request); });
}

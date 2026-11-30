// History pages come in Check 3. For now they require sign-in and say "Coming soon".
#include "HistoryRoutes.h"
#include "WebUtils.h"

#include <string>

namespace
{
crow::response later(const crow::request& request)
{
    if (request.method == crow::HTTPMethod::Post &&
        !web::validCsrf(request, web::formData(request)))
        return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");
    return web::notReady(request, web::Access::SignedIn, "/history", "/history");
}
}

void registerHistoryRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/history")
    ([](const crow::request& request) { return later(request); });

    CROW_ROUTE(app, "/history/remove").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return later(request); });

    CROW_ROUTE(app, "/history/clear").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return later(request); });
}

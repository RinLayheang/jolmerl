// Playlist pages come in Check 3. For now they require sign-in and say "Coming soon".
#include "PlaylistRoutes.h"
#include "WebUtils.h"

#include <string>

namespace
{
crow::response later(const crow::request& request)
{
    if (request.method == crow::HTTPMethod::Post &&
        !web::validCsrf(request, web::formData(request)))
        return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");
    return web::notReady(request, web::Access::SignedIn, "/playlist", "/playlist");
}
}

void registerPlaylistRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/playlist")
    ([](const crow::request& request) { return later(request); });

    CROW_ROUTE(app, "/playlist/add").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return later(request); });

    CROW_ROUTE(app, "/playlist/remove").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return later(request); });
}

#include <crow.h>

#include <string>

#include "routes/AdminRoutes.h"
#include "routes/AuthRoutes.h"
#include "routes/BookRoutes.h"
#include "routes/HistoryRoutes.h"
#include "routes/PlaylistRoutes.h"
#include "routes/ReaderRoutes.h"
#include "routes/WebUtils.h"

int main()
{
    crow::mustache::set_global_base(JOLMERL_FRONTEND_DIR "/templates");

    // Load saved data here when Meas's loadBooks() and Liem's Library are ready:
    //     jolmerl::Library library;
    //     jolmerl::loadBooks("data/books.txt", library);
    // Until then, routes/TeamApiPreview.cpp supplies temporary sample data.

    // Static files are served from jolmerl_frontend/static at /static/.
    // Nothing in jolmerl_backend/data is public.
    crow::SimpleApp app;
    app.add_static_dir(); // register first, or the not-found route below hides these files
    registerBookRoutes(app);
    registerAuthRoutes(app);
    registerReaderRoutes(app);
    registerHistoryRoutes(app);
    registerPlaylistRoutes(app);
    registerAdminRoutes(app);

    // Styled "not found" page for any other address. A normal route is used because
    // Crow's CROW_CATCHALL_ROUTE runs before the cookies have been read.
    CROW_ROUTE(app, "/<path>")([](const crow::request& request, const std::string&) {
        return web::errorPage(request, 404, "Page not found",
                              "Return to Discover to browse the catalog.");
    });

    // Local only: the temporary accounts are not safe to share on a network.
    app.bindaddr("127.0.0.1").port(8080).run();
}

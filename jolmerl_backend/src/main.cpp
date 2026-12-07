#include <crow.h>

#include <iostream>
#include <string>

#include "routes/AdminRoutes.h"
#include "routes/AvatarRoutes.h"
#include "routes/AuthRoutes.h"
#include "routes/BookRoutes.h"
#include "routes/HistoryRoutes.h"
#include "routes/PlaylistRoutes.h"
#include "routes/ProfileRoutes.h"
#include "routes/ReaderRoutes.h"
#include "routes/TeamApi.h"
#include "routes/WebUtils.h"
#include "routes/WriteRoutes.h"

int main()
{
    crow::mustache::set_global_base(JOLMERL_FRONTEND_DIR "/templates");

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
    registerWriteRoutes(app);
    registerProfileRoutes(app);
    registerAvatarRoutes(app);

    // Styled "not found" page for any other address. A normal route is used because
    // Crow's CROW_CATCHALL_ROUTE runs before the cookies have been read.
    CROW_ROUTE(app, "/<path>")([](const crow::request& request, const std::string&) {
        return web::errorPage(request, 404, "Page not found",
                              "Return to Discover to browse the catalog.");
    });

    // Load the saved books and accounts. Stop if a file is damaged, so it is not overwritten.
    std::string error;
    if (!jolmerl::startData(error)) {
        std::cerr << "Cannot start: " << error << std::endl;
        return 1;
    }

    // Local only: this term project has no HTTPS and uses public demo accounts.
    app.bindaddr("127.0.0.1").port(8080).run();
}

#include <crow.h>

#include "routes/BookRoutes.h"

int main()
{
    crow::mustache::set_global_base(JOLMERL_FRONTEND_DIR "/templates");
    crow::SimpleApp app;
    registerBookRoutes(app);
    app.bindaddr("127.0.0.1").port(8080).run();
}

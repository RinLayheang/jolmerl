#pragma once

#include <crow.h>

// /admin pages. Every route checks the admin role.
void registerAdminRoutes(crow::SimpleApp& app);

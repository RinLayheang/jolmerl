#pragma once

#include <crow.h>

// /reader/<id> and /reader/<id>/pdf. Signed-in users only.
void registerReaderRoutes(crow::SimpleApp& app);

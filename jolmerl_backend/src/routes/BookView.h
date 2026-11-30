#pragma once

#include <crow.h>

#include "models/Book.h"

// One book, in the form the templates expect.
crow::json::wvalue bookView(const jolmerl::Book& book);

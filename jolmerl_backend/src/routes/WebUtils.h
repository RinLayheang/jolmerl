#pragma once

// Shared helpers for the Crow routes: cookies, forms, CSRF, sign-in checks
// and page rendering.

#include <crow.h>

#include <string>

#include "TeamApi.h"

namespace web {

// Cookie names.
extern const char* const sessionCookie;
extern const char* const csrfCookie;
extern const char* const nextCookie;

std::string cookie(const crow::request& request, const std::string& name); // "" if missing
void setCookie(crow::response& response, const std::string& name, const std::string& value);
void clearCookie(crow::response& response, const std::string& name);

// The signed-in user, or nullptr.
const jolmerl::User* currentUser(const crow::request& request);

// Read a POST form (application/x-www-form-urlencoded).
// Bodies larger than maxBytes are ignored (the form then looks empty).
crow::query_string formData(const crow::request& request, std::size_t maxBytes = 10000);
std::string field(const crow::query_string& form, const char* name); // "" if missing

// The data every page needs: navigation, user and csrf_token.
// Fill it, then pass it to render().
struct Page {
    crow::mustache::context context;
    std::string newCsrfToken; // set only when the browser has none yet
    bool clearMessage = false;
};
Page makePage(const crow::request& request, const std::string& activeUrl);

crow::response render(const char* templateName, Page& page, int status = 200);
crow::response errorPage(const crow::request& request, int status,
                         const std::string& heading, const std::string& detail);
crow::response redirect(const std::string& location); // HTTP 303

// A short message shown on the next page, for example after saving a book.
// code is "saved" or "deleted".
crow::response redirectWithMessage(const std::string& location, const std::string& code);
// Puts that message on the page (once).
void takeMessage(const crow::request& request, Page& page);

// A positive number from an address, or -1.
int parseId(const std::string& text);

// True if the POST form has this browser's CSRF token.
bool validCsrf(const crow::request& request, const crow::query_string& form);

// Send the visitor to /login and remember where to return.
crow::response signInFirst(const std::string& returnPath);

// A path on this site that is safe to redirect to.
bool isLocalPath(const std::string& path);

// For pages that belong to a later checkpoint.
enum class Access { SignedIn, Admin };
crow::response notReady(const crow::request& request, Access access,
                        const std::string& activeUrl, const std::string& returnPath);

}

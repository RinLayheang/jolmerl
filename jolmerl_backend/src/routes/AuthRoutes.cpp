// Sign in, create an account, sign out.
// Read the form -> check it -> call the account functions -> show a page or redirect.
#include "AuthRoutes.h"
#include "WebUtils.h"

#include <algorithm>
#include <cctype>
#include <string>

using namespace std;

namespace
{
// Remove spaces from the start and the end.
string trim(const string& value)
{
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return "";
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

// Trim the username and make it lower case.
string cleanUsername(const string& value)
{
    string name = trim(value);
    transform(name.begin(), name.end(), name.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return name;
}

// Check the username rules.
bool validUsername(const string& value)
{
    return value.size() >= 3 && value.size() <= 24 &&
           value.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") == string::npos;
}

// Show the form again. The password is never sent back.
crow::response showForm(const crow::request& request, const char* templateName, int status,
                        const string& error, const string& username, const string& name)
{
    web::Page page = web::makePage(request, "");
    page.context["is_demo"] = true; // temporary accounts are in use
    if (!error.empty())
        page.context["error"] = error;
    page.context["username"] = username;
    page.context["name"] = name;
    return web::render(templateName, page, status);
}

// Show the error page for a wrong CSRF token.
crow::response badToken(const crow::request& request)
{
    return web::errorPage(request, 400, "Bad request",
                          "The form has expired. Go back, reload the page and try again.");
}

// Start a new session, then go back to the page the visitor wanted.
crow::response signIn(const crow::request& request, const jolmerl::User& user)
{
    string destination = web::cookie(request, web::nextCookie);
    if (!web::isLocalPath(destination))
        destination = user.isAdmin() ? "/admin" : "/";

    jolmerl::destroySession(web::cookie(request, web::sessionCookie));
    crow::response response = web::redirect(destination);
    web::setCookie(response, web::sessionCookie, jolmerl::createSession(user.id()));
    web::clearCookie(response, web::nextCookie);
    return response;
}

// Handle the login form.
crow::response login(const crow::request& request)
{
    if (request.method == crow::HTTPMethod::Get)
        return showForm(request, "login.html", 200, "", "", "");

    const auto form = web::formData(request);
    if (!web::validCsrf(request, form))
        return badToken(request);

    const string username = cleanUsername(web::field(form, "username"));
    const jolmerl::User* user = jolmerl::verifyLogin(username, web::field(form, "password"));
    if (!user)
        return showForm(request, "login.html", 400, "Check your username and password.",
                        username, "");
    return signIn(request, *user);
}

// Handle the sign up form.
crow::response registration(const crow::request& request)
{
    if (request.method == crow::HTTPMethod::Get)
        return showForm(request, "register.html", 200, "", "", "");

    const auto form = web::formData(request);
    if (!web::validCsrf(request, form))
        return badToken(request);

    // Users only type a username and a password. An old form may still send "name": it is not saved.
    const string name = trim(web::field(form, "name"));
    const string username = cleanUsername(web::field(form, "username"));
    const string password = web::field(form, "password");
    if (name.size() > 80 || !validUsername(username) ||
        password.size() < 8 || password.size() > 128)
        return showForm(request, "register.html", 400,
                        "Check your username (3 to 24 letters, numbers or underscores) and your password (8 or more characters).", username, name);

    string error;
    if (!jolmerl::registerUser(username, password, error))
        return showForm(request, "register.html", 409, error, username, name);

    const jolmerl::User* user = jolmerl::verifyLogin(username, password);
    if (!user)
        return showForm(request, "login.html", 200, "Account created. Please sign in.",
                        username, "");
    return signIn(request, *user);
}

// Log the user out.
crow::response logout(const crow::request& request)
{
    if (!web::validCsrf(request, web::formData(request)))
        return badToken(request);
    jolmerl::destroySession(web::cookie(request, web::sessionCookie));
    crow::response response = web::redirect("/");
    web::clearCookie(response, web::sessionCookie);
    return response;
}
}

// Connect the login, sign up and logout URLs to the functions above.
void registerAuthRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/login").methods(crow::HTTPMethod::Get, crow::HTTPMethod::Post)
    ([](const crow::request& request) { return login(request); });

    CROW_ROUTE(app, "/register").methods(crow::HTTPMethod::Get, crow::HTTPMethod::Post)
    ([](const crow::request& request) { return registration(request); });

    CROW_ROUTE(app, "/logout").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return logout(request); });
}

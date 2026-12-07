#include "WebUtils.h"

#include <utility>

using namespace std;

namespace web {

const char* const sessionCookie = "jm_session";
const char* const csrfCookie = "jm_csrf";
const char* const nextCookie = "jm_next";
namespace { const char* const messageCookie = "jm_message"; }

// Read the value of one cookie from the request.
string cookie(const crow::request& request, const string& name)
{
    // The header looks like: first=1; second=2
    const string header = request.get_header_value("Cookie");
    size_t start = 0;
    while (start < header.size()) {
        size_t end = header.find(';', start);
        if (end == string::npos)
            end = header.size();
        while (start < end && header[start] == ' ')
            ++start;
        const string pair = header.substr(start, end - start);
        if (pair.compare(0, name.size() + 1, name + "=") == 0)
            return pair.substr(name.size() + 1);
        start = end + 1;
    }
    return "";
}

// Add a cookie to the response.
void setCookie(crow::response& response, const string& name, const string& value)
{
    // HttpOnly: page scripts cannot read it. SameSite: other sites cannot post it.
    // Add "; Secure" if the site ever uses HTTPS.
    response.add_header("Set-Cookie", name + "=" + value + "; Path=/; HttpOnly; SameSite=Lax");
}

// Delete a cookie by making it expire.
void clearCookie(crow::response& response, const string& name)
{
    response.add_header("Set-Cookie", name + "=; Path=/; HttpOnly; SameSite=Lax; Max-Age=0");
}

// The user who is logged in, or nullptr if nobody is.
const jolmerl::User* currentUser(const crow::request& request)
{
    const string token = cookie(request, sessionCookie);
    if (token.empty())
        return nullptr;
    const int id = jolmerl::findUserId(token);
    return id < 0 ? nullptr : jolmerl::findUserById(id);
}

// Read the fields of a submitted form.
crow::query_string formData(const crow::request& request, size_t maxBytes)
{
    // Most forms are small, so a larger body is ignored. The writing page asks for more.
    if (request.body.size() > maxBytes)
        return crow::query_string();
    return crow::query_string(request.body, false);
}

// Get one field from a form, or "" if it is missing.
string field(const crow::query_string& form, const char* name)
{
    const char* value = form.get(name);
    return value ? value : "";
}

// Make the values every page needs (user, menu, CSRF token).
Page makePage(const crow::request& request, const string& activeUrl)
{
    const jolmerl::User* user = currentUser(request);
    const bool admin = user && user->isAdmin();

    struct Item { const char* label; const char* url; const char* icon; };
    const Item items[] = {
        {"Discover", "/", "discover"},
        {"Playlist", "/playlist", "playlist"},
        {"Reading History", "/history", "history"},
        {"Write a Book", "/write-book", "write"},
        {"Admin", "/admin", "admin"},
    };

    crow::json::wvalue::list navigation;
    for (const auto& item : items) {
        // Hiding the link is not enough: the admin routes also check the role.
        if (string(item.url) == "/admin" && !admin)
            continue;
        navigation.emplace_back(crow::json::wvalue{
            {"label", item.label}, {"url", item.url}, {"icon", item.icon},
            {"active", activeUrl == item.url}});
    }

    Page page;
    page.context["navigation"] = std::move(navigation);
    if (user) {
        page.context["user"] = true;
        page.context["has_profile"] = true;
        page.context["profile_active"] = activeUrl == "/profile";
        // The profile picture is drawn from the username (see AvatarRoutes.cpp).
        page.context["username"] = user->username();
        page.context["avatar_url"] = "/avatar/" + user->username();
        page.context["role_label"] = admin ? "Admin" : "Reader";
    }

    string token = cookie(request, csrfCookie);
    if (token.size() != 32) {
        token = jolmerl::randomToken();
        page.newCsrfToken = token;
    }
    page.context["csrf_token"] = token;
    return page;
}

// Fill a template with the page values and send it.
crow::response render(const char* templateName, Page& page, int status)
{
    crow::response response(status, crow::mustache::load(templateName).render_string(page.context));
    response.set_header("Content-Type", "text/html; charset=utf-8");
    response.set_header("Cache-Control", "no-store");
    if (!page.newCsrfToken.empty())
        setCookie(response, csrfCookie, page.newCsrfToken);
    if (page.clearMessage)
        clearCookie(response, messageCookie);
    return response;
}

// Show an error page with a status code, a title and a message.
crow::response errorPage(const crow::request& request, int status,
                         const string& heading, const string& detail)
{
    Page page = makePage(request, "");
    page.context["heading"] = heading;
    page.context["detail"] = detail;
    return render("error.html", page, status);
}

// Send the browser to another page.
crow::response redirect(const string& location)
{
    crow::response response(303);
    response.set_header("Location", location);
    return response;
}

// Redirect and show a short message on the next page.
crow::response redirectWithMessage(const string& location, const string& code)
{
    crow::response response = redirect(location);
    setCookie(response, messageCookie, code);
    return response;
}

// Read the message cookie, show it on the page, and clear it.
void takeMessage(const crow::request& request, Page& page)
{
    // Only known codes are used, so the cookie cannot put its own text on a page.
    const string code = cookie(request, messageCookie);
    if (code == "saved")
        page.context["message"] = "Book saved.";
    else if (code == "published")
        page.context["message"] = "Your book is published.";
    else if (code == "draftsaved")
        page.context["message"] = "Draft saved.";
    else if (code == "draftdeleted")
        page.context["message"] = "Draft deleted.";
    else if (code == "deleted")
        page.context["message"] = "Book deleted.";
    else if (code == "removed")
        page.context["message"] = "Removed from your history.";
    else if (code == "cleared")
        page.context["message"] = "Your history is cleared.";
    else if (code == "added")
        page.context["message"] = "Added to your playlist.";
    else if (code == "already")
        page.context["message"] = "This book is already in your playlist.";
    else if (code == "dropped")
        page.context["message"] = "Removed from your playlist.";
    page.clearMessage = !code.empty();
}

// Turn text into an ID. Returns -1 if it is not a number.
int parseId(const string& text)
{
    if (text.empty() || text.size() > 9 || text.find_first_not_of("0123456789") != string::npos)
        return -1;
    return stoi(text);
}

// Check that the form token is the same as the cookie token.
bool validCsrf(const crow::request& request, const crow::query_string& form)
{
    const string token = cookie(request, csrfCookie);
    return token.size() == 32 && field(form, "csrf_token") == token;
}

// True if the path stays on this website (stops redirects to other sites).
bool isLocalPath(const string& path)
{
    if (path.empty() || path[0] != '/' || path.compare(0, 2, "//") == 0)
        return false;
    return path.find_first_not_of("abcdefghijklmnopqrstuvwxyz"
                                  "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/_-") == string::npos;
}

// Send a visitor to the login page, then back to 'returnPath'.
crow::response signInFirst(const string& returnPath)
{
    crow::response response = redirect("/login");
    if (isLocalPath(returnPath))
        setCookie(response, nextCookie, returnPath);
    return response;
}

// Placeholder page for a feature that is not built yet. Checks the sign in and the admin role first.
crow::response notReady(const crow::request& request, Access access,
                        const string& activeUrl, const string& returnPath)
{
    const jolmerl::User* user = currentUser(request);
    if (!user)
        return signInFirst(returnPath);
    if (access == Access::Admin && !user->isAdmin())
        return errorPage(request, 403, "Not allowed", "Only an admin can open this page.");
    Page page = makePage(request, activeUrl);
    page.context["heading"] = "Coming soon";
    page.context["detail"] = "This page is part of a later progress check.";
    return render("error.html", page, 501);
}

}

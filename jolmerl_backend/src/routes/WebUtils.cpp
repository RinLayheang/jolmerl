#include "WebUtils.h"

#include <utility>

using namespace std;

namespace web {

const char* const sessionCookie = "jm_session";
const char* const csrfCookie = "jm_csrf";
const char* const nextCookie = "jm_next";
namespace { const char* const messageCookie = "jm_message"; }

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

void setCookie(crow::response& response, const string& name, const string& value)
{
    // HttpOnly: page scripts cannot read it. SameSite: other sites cannot post it.
    // Add "; Secure" if the site ever uses HTTPS.
    response.add_header("Set-Cookie", name + "=" + value + "; Path=/; HttpOnly; SameSite=Lax");
}

void clearCookie(crow::response& response, const string& name)
{
    response.add_header("Set-Cookie", name + "=; Path=/; HttpOnly; SameSite=Lax; Max-Age=0");
}

const jolmerl::User* currentUser(const crow::request& request)
{
    const string token = cookie(request, sessionCookie);
    if (token.empty())
        return nullptr;
    const int id = jolmerl::findUserId(token);
    return id < 0 ? nullptr : jolmerl::findUserById(id);
}

crow::query_string formData(const crow::request& request)
{
    // Our forms are small. Ignore anything unusually large.
    if (request.body.size() > 10000)
        return crow::query_string();
    return crow::query_string(request.body, false);
}

string field(const crow::query_string& form, const char* name)
{
    const char* value = form.get(name);
    return value ? value : "";
}

Page makePage(const crow::request& request, const string& activeUrl)
{
    const jolmerl::User* user = currentUser(request);
    const bool admin = user && user->isAdmin();

    struct Item { const char* label; const char* url; const char* icon; };
    const Item items[] = {
        {"Discover", "/", "discover"},
        {"Playlist", "/playlist", "playlist"},
        {"Reading History", "/history", "history"},
        {"Upload a Book", "/custom-book", "write"},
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
    if (user)
        page.context["user"] = true;

    string token = cookie(request, csrfCookie);
    if (token.size() != 32) {
        token = jolmerl::randomToken();
        page.newCsrfToken = token;
    }
    page.context["csrf_token"] = token;
    return page;
}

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

crow::response errorPage(const crow::request& request, int status,
                         const string& heading, const string& detail)
{
    Page page = makePage(request, "");
    page.context["heading"] = heading;
    page.context["detail"] = detail;
    return render("error.html", page, status);
}

crow::response redirect(const string& location)
{
    crow::response response(303);
    response.set_header("Location", location);
    return response;
}

crow::response redirectWithMessage(const string& location, const string& code)
{
    crow::response response = redirect(location);
    setCookie(response, messageCookie, code);
    return response;
}

void takeMessage(const crow::request& request, Page& page)
{
    // Only known codes are used, so the cookie cannot put its own text on a page.
    const string code = cookie(request, messageCookie);
    if (code == "saved")
        page.context["message"] = "Book saved.";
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

int parseId(const string& text)
{
    if (text.empty() || text.size() > 9 || text.find_first_not_of("0123456789") != string::npos)
        return -1;
    return stoi(text);
}

bool validCsrf(const crow::request& request, const crow::query_string& form)
{
    const string token = cookie(request, csrfCookie);
    return token.size() == 32 && field(form, "csrf_token") == token;
}

bool isLocalPath(const string& path)
{
    if (path.empty() || path[0] != '/' || path.compare(0, 2, "//") == 0)
        return false;
    return path.find_first_not_of("abcdefghijklmnopqrstuvwxyz"
                                  "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/_-") == string::npos;
}

crow::response signInFirst(const string& returnPath)
{
    crow::response response = redirect("/login");
    if (isLocalPath(returnPath))
        setCookie(response, nextCookie, returnPath);
    return response;
}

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

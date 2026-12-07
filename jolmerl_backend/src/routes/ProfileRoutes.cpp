// The profile page: the user's cute picture, a few numbers, and the books they posted.
#include "ProfileRoutes.h"
#include "BookView.h"
#include "WebUtils.h"

#include <cctype>
#include <string>
#include <vector>

using namespace std;

namespace
{
// Show the profile of the signed-in user.
crow::response showProfile(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/profile");

    crow::json::wvalue::list mine;
    vector<jolmerl::Book> all = jolmerl::getAllBooks();
    for (auto book = all.rbegin(); book != all.rend(); ++book) { // newest first
        if (book->getPostedby() != user->id())
            continue;
        mine.push_back(bookView(*book));
    }

    crow::json::wvalue profile;
    profile["username"] = user->username();
    profile["role"] = user->isAdmin() ? "Admin" : "Reader";
    profile["avatar_url"] = "/avatar/" + user->username();
    profile["reading_count"] = static_cast<int>(jolmerl::getHistory(user->id()).size());
    profile["playlist_count"] = static_cast<int>(jolmerl::getPlaylist(user->id()).size());
    profile["draft_count"] = static_cast<int>(jolmerl::getDrafts(user->id()).size());
    profile["book_count"] = static_cast<int>(mine.size());

    web::Page page = web::makePage(request, "/profile");
    web::takeMessage(request, page);
    page.context["profile"] = move(profile);
    page.context["has_books"] = !mine.empty();
    page.context["my_books"] = move(mine);
    return web::render("profile.html", page);
}
}

// Connect /profile to the function above.
void registerProfileRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/profile")
    ([](const crow::request& request) { return showProfile(request); });
}

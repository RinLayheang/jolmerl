// The playlist page: a list with Read and Remove, and the "Add to playlist" action.
// Check the user -> use TeamApi -> save -> show the page or redirect.
#include "PlaylistRoutes.h"
#include "BookView.h"
#include "WebUtils.h"

#include <string>
#include <vector>

using namespace std;

namespace
{
// Show the error page for a wrong CSRF token.
crow::response badToken(const crow::request& request)
{
    return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");
}

// Playlist page: the books the user saved, in order.
crow::response showPlaylist(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/playlist");

    crow::json::wvalue::list rows;
    for (int bookId : jolmerl::getPlaylist(user->id())) {
        const jolmerl::Book* book = jolmerl::findBook(bookId);
        if (!book)
            continue; // the book was deleted
        crow::json::wvalue row = bookView(*book);
        row["read_url"] = "/reader/" + to_string(book->getID()) + "?source=playlist";
        rows.push_back(move(row));
    }

    web::Page page = web::makePage(request, "/playlist");
    web::takeMessage(request, page);
    page.context["playlist"] = move(rows);
    return web::render("playlist.html", page);
}

// Add a book to the playlist.
crow::response addBook(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/playlist");
    const crow::query_string form = web::formData(request);
    if (!web::validCsrf(request, form))
        return badToken(request);

    const int bookId = web::parseId(web::field(form, "book_id"));
    if (bookId < 0 || !jolmerl::findBook(bookId))
        return web::errorPage(request, 404, "Book not found",
                              "This book is unavailable. Return to Discover to browse the catalog.");
    if (!jolmerl::addToPlaylist(user->id(), bookId))
        return web::redirectWithMessage("/playlist", "already");
    if (!jolmerl::savePlaylist(user->id())) {
        jolmerl::removeFromPlaylist(user->id(), bookId); // undo
        return web::errorPage(request, 500, "Not added", "The change could not be saved.");
    }
    return web::redirectWithMessage("/playlist", "added");
}

// Remove one book from the playlist.
crow::response removeBook(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/playlist");
    const crow::query_string form = web::formData(request);
    if (!web::validCsrf(request, form))
        return badToken(request);

    const int bookId = web::parseId(web::field(form, "book_id"));
    if (bookId >= 0 && jolmerl::removeFromPlaylist(user->id(), bookId) &&
        !jolmerl::savePlaylist(user->id()))
        return web::errorPage(request, 500, "Not removed", "The change could not be saved.");
    return web::redirectWithMessage("/playlist", "dropped");
}
}

// Connect the playlist URLs to the functions above.
void registerPlaylistRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/playlist")
    ([](const crow::request& request) { return showPlaylist(request); });

    CROW_ROUTE(app, "/playlist/add").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return addBook(request); });

    CROW_ROUTE(app, "/playlist/remove").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return removeBook(request); });
}

// Write a book on the website. Every signed-in user can do this, admin or not.
// The writer saves drafts (only the owner can see them) and then publishes the
// book. A published book is a normal TXT book in the library, like an upload.
#include "WriteRoutes.h"
#include "BookView.h"
#include "WebUtils.h"

#include <algorithm>
#include <ctime>
#include <string>
#include <vector>

using namespace std;

namespace
{
using jolmerl::Book;

const size_t maxTitle = 120;
const size_t maxCategory = 50;
const size_t maxContent = 100000; // bytes. A Khmer letter uses 3 bytes.
// A story of 100000 bytes is about 900000 bytes in the form (each byte may become %XX).
const size_t maxFormBytes = 1000000;

// What the writer typed.
struct Story {
    int draftId = 0; // 0 = not saved yet
    string title, category, content;
};

// Remove spaces from the start and the end.
string trim(const string& value)
{
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return "";
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}

// Browsers send line breaks as CR LF. We keep LF only.
string removeCarriageReturns(const string& value)
{
    string out;
    for (char ch : value)
        if (ch != '\r')
            out += ch;
    return out;
}

// Count the words in a text.
int countWords(const string& text)
{
    int words = 0;
    bool inWord = false;
    for (char ch : text) {
        const bool space = ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r';
        if (!space && !inWord)
            words++;
        inWord = !space;
    }
    return words;
}

// Turn seconds since 1970 into text such as "06 Dec 2026 14:30".
string timeText(long long seconds, const char* format)
{
    const time_t moment = static_cast<time_t>(seconds);
    char text[40] = "";
    const tm* local = localtime(&moment);
    if (local)
        strftime(text, sizeof(text), format, local);
    return text;
}

// A short description for the catalog: the first words of the story on one line.
string makeDescription(const string& content)
{
    string text;
    for (char ch : content) {
        const bool space = ch == '\n' || ch == '\t';
        if (space && (text.empty() || text.back() == ' '))
            continue;
        text += space ? ' ' : ch;
        if (text.size() >= 160)
            break;
    }
    // Do not stop inside one letter: Khmer letters use 3 bytes in UTF-8.
    while (text.size() > 1 && content.size() > text.size() &&
           (static_cast<unsigned char>(content[text.size()]) & 0xC0) == 0x80)
        text.pop_back();
    return trim(text);
}

// Read the writing form (title, category, text and draft ID).
Story readStory(const crow::query_string& form)
{
    Story story;
    story.draftId = web::parseId(web::field(form, "draft_id"));
    if (story.draftId < 0)
        story.draftId = 0;
    story.title = trim(web::field(form, "title"));
    story.category = trim(web::field(form, "category"));
    story.content = removeCarriageReturns(web::field(form, "content"));
    return story;
}

// Check the story. Returns a message, or "" if all is fine.
// A draft needs a title or some text. A book needs all three.
string checkStory(const Story& story, bool publishing)
{
    if (story.title.size() > maxTitle || story.category.size() > maxCategory)
        return "The title or the category is too long.";
    if (story.content.size() > maxContent)
        return "The story is too long. The limit is 100,000 bytes (a Khmer letter uses 3 bytes).";
    if (publishing && (story.title.empty() || story.category.empty() || trim(story.content).empty()))
        return "Enter a title, a category and the story before you publish.";
    if (!publishing && story.title.empty() && trim(story.content).empty())
        return "Write a title or some text first.";
    return "";
}

// The writing page. After a mistake it shows what was typed, with a message.
crow::response showEditor(const crow::request& request, const Story& story, int status,
                          const string& error)
{
    web::Page page = web::makePage(request, "/write-book");
    web::takeMessage(request, page);
    crow::json::wvalue view;
    view["draft_id"] = story.draftId > 0 ? to_string(story.draftId) : "";
    view["title"] = story.title;
    view["category"] = story.category;
    view["content"] = story.content;
    page.context["story"] = move(view);
    if (!error.empty())
        page.context["error"] = error;
    return web::render("write_book.html", page, status);
}

// The "Write a Book" page: my drafts and my posted books.
crow::response showHub(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/write-book");

    crow::json::wvalue::list drafts;
    for (const auto& draft : jolmerl::getDrafts(user->id())) {
        crow::json::wvalue row;
        row["id"] = to_string(draft.id);
        row["title"] = draft.title.empty() ? "Untitled" : draft.title;
        const int words = countWords(draft.content);
        row["words"] = to_string(words) + (words == 1 ? " word" : " words");
        row["updated"] = timeText(draft.updated, "%d %b %Y %H:%M");
        drafts.push_back(move(row));
    }

    // Newest books first.
    crow::json::wvalue::list mine;
    vector<Book> all = jolmerl::getAllBooks();
    for (auto book = all.rbegin(); book != all.rend(); ++book) {
        if (book->getPostedby() != user->id())
            continue;
        crow::json::wvalue row = bookView(*book);
        row["views_label"] = book->getCategory();
        mine.push_back(move(row));
    }

    web::Page page = web::makePage(request, "/write-book");
    web::takeMessage(request, page);
    page.context["has_drafts"] = !drafts.empty();
    page.context["drafts"] = move(drafts);
    page.context["has_books"] = !mine.empty();
    page.context["my_books"] = move(mine);
    return web::render("write_hub.html", page);
}

// An empty writing page for a new book.
crow::response newDraft(const crow::request& request)
{
    if (!web::currentUser(request))
        return web::signInFirst("/write-book/new");
    return showEditor(request, Story{}, 200, "");
}

// Open one of my drafts. Another user's draft looks like a missing one.
crow::response openDraft(const crow::request& request, const string& id)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/write-book");
    jolmerl::Draft draft;
    if (!jolmerl::getDraft(user->id(), web::parseId(id), draft))
        return web::errorPage(request, 404, "Draft not found",
                              "This draft does not exist. Go back to Write a Book.");
    return showEditor(request, Story{draft.id, draft.title, draft.category, draft.content}, 200, "");
}

// Publish the story as a new book. If a step fails, the earlier steps are undone.
crow::response publish(const crow::request& request, const jolmerl::User& user, Story& story)
{
    const string content = story.content;
    const int pages = static_cast<int>(jolmerl::splitPages(content).size());
    const int id = jolmerl::nextBookId();

    string path;
    if (!jolmerl::saveBookFile(id, "txt", content, path))
        return showEditor(request, story, 500, "The book could not be saved. Try again.");

    bool added = false;
    try {
        const Book book(id, story.title, user.username(), story.category, path, "txt", pages,
                        user.id(), 0, makeDescription(content));
        added = jolmerl::addBook(book);
        if (added && jolmerl::saveBooks()) {
            if (story.draftId > 0)
                jolmerl::deleteDraft(user.id(), story.draftId);
            return web::redirectWithMessage("/book/" + to_string(id), "published");
        }
        if (added)
            jolmerl::deleteBook(id);
        jolmerl::removeBookFile(book);
    } catch (const exception&) {
        jolmerl::removeBookFile(Book(id, "x", "x", "x", path, "txt", 1, 0));
    }
    return showEditor(request, story, 500, "The book could not be saved. Try again.");
}

// Save the form as a draft, or publish it as a book.
crow::response saveStory(const crow::request& request)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/write-book");
    const crow::query_string form = web::formData(request, maxFormBytes);
    if (!web::validCsrf(request, form))
        return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");

    Story story = readStory(form);
    const bool publishing = web::field(form, "intent") == "publish";
    const string error = checkStory(story, publishing);
    if (!error.empty())
        return showEditor(request, story, 400, error);

    if (publishing)
        return publish(request, *user, story);

    const int id = jolmerl::saveDraft(user->id(), story.draftId, story.title, story.category,
                                      story.content);
    if (id < 0)
        return showEditor(request, story, 500, "The draft could not be saved. Try again.");
    return web::redirectWithMessage("/write-book/" + to_string(id), "draftsaved");
}

// Called by the page every few seconds while the writer types. Answers with JSON.
crow::response autosave(const crow::request& request)
{
    const auto fail = [](int status, const string& message) {
        crow::json::wvalue body;
        body["error"] = message;
        return crow::response(status, body);
    };
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return fail(401, "Sign in again.");
    const crow::query_string form = web::formData(request, maxFormBytes);
    if (!web::validCsrf(request, form))
        return fail(400, "Reload the page and try again.");

    const Story story = readStory(form);
    const string error = checkStory(story, false);
    if (!error.empty())
        return fail(400, error);
    const int id = jolmerl::saveDraft(user->id(), story.draftId, story.title, story.category,
                                      story.content);
    if (id < 0)
        return fail(500, "The draft could not be saved.");

    crow::json::wvalue body;
    body["draft_id"] = to_string(id);
    body["saved_at"] = timeText(static_cast<long long>(time(nullptr)), "%H:%M");
    return crow::response(200, body);
}

// Delete one of my drafts.
crow::response removeDraft(const crow::request& request, const string& id)
{
    const jolmerl::User* user = web::currentUser(request);
    if (!user)
        return web::signInFirst("/write-book");
    if (!web::validCsrf(request, web::formData(request)))
        return web::errorPage(request, 400, "Bad request", "Reload the page and try again.");
    jolmerl::deleteDraft(user->id(), web::parseId(id));
    return web::redirectWithMessage("/write-book", "draftdeleted");
}
}

// Connect the writing URLs to the functions above.
void registerWriteRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/write-book")
    ([](const crow::request& request) { return showHub(request); });

    CROW_ROUTE(app, "/write-book").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return saveStory(request); });

    CROW_ROUTE(app, "/write-book/new")
    ([](const crow::request& request) { return newDraft(request); });

    CROW_ROUTE(app, "/write-book/autosave").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request) { return autosave(request); });

    CROW_ROUTE(app, "/write-book/<string>")
    ([](const crow::request& request, const string& id) { return openDraft(request, id); });

    CROW_ROUTE(app, "/write-book/<string>/delete").methods(crow::HTTPMethod::Post)
    ([](const crow::request& request, const string& id) { return removeDraft(request, id); });
}

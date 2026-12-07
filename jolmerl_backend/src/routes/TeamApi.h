#pragma once

// The functions the Crow routes call. The names and arguments are the ones
// agreed with the team (see jolmerl_frontend/TEMPLATE_VARIABLES.md).
//
// TeamApi.cpp connects them to the real code: Library, History, FileManager,
// AccountStore and SessionStore. Only sessions are lost when the server stops.

#include <string>
#include <vector>

#include "models/Book.h"
#include "models/User.h"

namespace jolmerl {

// Liem: books from the Library linked list.
// getAllBooks() returns the oldest book first.
std::vector<Book> getAllBooks();
const Book* findBook(int id); // nullptr if not found

// Meas: accounts (real). Usernames are already lowercase when these are called.
// Call startData() once before the server runs. It loads the books and accounts.
bool startData(std::string& error);
bool registerUser(const std::string& username, const std::string& password, std::string& error);
const User* verifyLogin(const std::string& username, const std::string& password); // nullptr = failed
const User* findUserById(int id);

// Meas: one session for each signed-in browser.
std::string createSession(int userId);
int findUserId(const std::string& token); // -1 = not signed in
void destroySession(const std::string& token);

// A long random text, used for session and CSRF tokens.
std::string randomToken();

// ----- Check 2 -----
// These names are SUGGESTIONS from the Check 2 guide. The team must agree them.

// Liem: the Library, and the upload checks.
int nextBookId();                    // an ID that no book has used
bool addBook(const Book& book);      // false if the ID exists
bool updateBook(const Book& book);   // replaces the book with the same ID
void deleteBook(int id);
// "txt" or "pdf" if the upload is allowed. Otherwise "" and a message in error.
std::string checkUpload(const std::string& fileName, const std::string& content, std::string& error);
std::vector<std::string> splitPages(const std::string& text, std::size_t pageSize = 1600);

// Meas: files. Each returns false if it fails.
bool saveBooks();                    // writes the Library to data/books.txt
bool saveBookFile(int bookId, const std::string& type, const std::string& content,
                  std::string& savedPath);
bool readBookFile(const Book& book, std::string& content);
bool removeBookFile(const Book& book);

// Views: how many times a book page was opened. Saved in data/views.txt.
int getBookViews(int bookId);
int addBookView(int bookId); // adds one, saves, gives the new total

// An (history list) and Meas (saving it).
void addToHistory(int userId, int bookId, int page); // adds, or updates the page
int getSavedPage(int userId, int bookId);            // 0 = not read yet
void removeFromAllHistories(int bookId);             // used when a book is deleted
bool saveHistory(int userId);

// Check 3: the History page and the reader's Previous/Next book.
struct HistoryEntry {
    int bookId;
    int lastPage;
};
std::vector<HistoryEntry> getHistory(int userId);        // newest first
bool removeFromHistory(int userId, int bookId);          // false if it was not there
void clearHistory(int userId);
// The book read before (older = true) or after (older = false) this one.
// Returns false at the end of the list, or if the book is not in the history.
bool historyNeighbour(int userId, int bookId, bool older, int& otherBookId);

// Check 3: the playlist. One Playlist list for each user, saved in data/playlist/<userId>.txt.
std::vector<int> getPlaylist(int userId);                // in the order they were added
bool inPlaylist(int userId, int bookId);
bool addToPlaylist(int userId, int bookId);              // false if it is already there
bool removeFromPlaylist(int userId, int bookId);         // false if it was not there
bool savePlaylist(int userId);
void removeFromAllPlaylists(int bookId);                 // used when a book is deleted
// The book before (previous = true) or after this one in the playlist. False at the ends.
bool playlistNeighbour(int userId, int bookId, bool previous, int& otherBookId);

// Writing a book: drafts. One file for each draft, data/drafts/<userId>_<draftId>.txt.
// Only the owner of a draft can read, change or delete it (the user ID is part of the name).
struct Draft {
    int id = 0;
    std::string title, category, content;
    long long updated = 0;   // seconds since 1970, set when the draft is saved
};
// Save a draft. draftId <= 0 makes a new one. Returns the draft ID, or -1 if it fails.
int saveDraft(int userId, int draftId, const std::string& title, const std::string& category,
              const std::string& content);
bool getDraft(int userId, int draftId, Draft& draft);     // false if it is not this user's draft
std::vector<Draft> getDrafts(int userId);                 // newest first
bool deleteDraft(int userId, int draftId);                // false if it was not there

}

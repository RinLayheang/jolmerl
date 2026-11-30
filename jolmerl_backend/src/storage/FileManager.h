#pragma once

// Saves and loads the text files in data/.
// Every function returns false and fills error when something is wrong.
//   - A missing file is not an error: it means "nothing saved yet".
//   - A damaged line stops the whole load, and the list is not changed,
//     so a bad file is never silently saved over.
//   - Saving writes a new copy first, then swaps it in.

#include <memory>
#include <string>
#include <vector>

#include "ds/Library.h"
#include "models/Book.h"
#include "models/User.h"

namespace jolmerl {

bool writeFileSafely(const string& path, const string& content);

// users.txt:  id|username|passwordHash|role
using UserList = vector<unique_ptr<User>>; // an admin is loaded as an Admin object
bool loadUsers(const string& path, UserList& users, string& error);
bool saveUsers(const string& path, const UserList& users, string& error);

// books.txt:  id|title|author|category|filePath|fileType|totalPages|postedBy|year|description
// Only information about a book is saved here, never the book's text.
bool loadBooks(const string& path, vector<Book>& books, string& error);
bool saveBooks(const string& path, const vector<Book>& books, string& error);

// Load straight into the linked list (the Library should be empty), or save it.
bool loadBooks(const string& path, Library& library, string& error);
bool saveBooks(const string& path, const Library& library, string& error);

// <folder>/<userId>.txt     history:  bookId|lastPage     playlist:  bookId
// The order of the lines is the order of the list.
// These use simple records, so they do not depend on the History or Playlist classes.
struct ReadingPosition {
    int bookId;
    int lastPage;
};
bool loadHistory(const string& folder, int userId, vector<ReadingPosition>& records, string& error);
bool saveHistory(const string& folder, int userId, const vector<ReadingPosition>& records,
                 string& error);
bool loadPlaylist(const string& folder, int userId, vector<int>& bookIds, string& error);
bool savePlaylist(const string& folder, int userId, const vector<int>& bookIds, string& error);

}

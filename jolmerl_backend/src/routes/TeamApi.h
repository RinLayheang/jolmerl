#pragma once

// The functions the Crow routes call. The names and arguments are the ones
// agreed with the team (see jolmerl_frontend/TEMPLATE_VARIABLES.md).
//
// TeamApiPreview.cpp is a TEMPORARY version of these functions.
// When a teammate's real function is ready, delete its temporary body there
// and call the real one. The routes do not need to change.

#include <string>
#include <vector>

#include "models/Book.h"
#include "models/User.h"

namespace jolmerl {

// Liem: later forwards to Library::getAllBooks() and Library::findBook().
// getAllBooks() returns the oldest book first.
std::vector<Book> getAllBooks();
const Book* findBook(int id); // nullptr if not found

// Meas: accounts. Usernames are already lowercase when these are called.
bool registerUser(const std::string& username, const std::string& password, std::string& error);
const User* verifyLogin(const std::string& username, const std::string& password); // nullptr = failed
const User* findUserById(int id);

// Meas: one session for each signed-in browser.
std::string createSession(int userId);
int findUserId(const std::string& token); // -1 = not signed in
void destroySession(const std::string& token);

// A long random text, used for session and CSRF tokens.
std::string randomToken();

}

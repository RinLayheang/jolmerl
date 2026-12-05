#include "AccountStore.h"

#include "models/Admin.h"
#include "utils/PasswordHash.h"

#include <algorithm>

using namespace std;

namespace jolmerl {
namespace {

// A username has 3 to 24 small letters, numbers or underscores.
bool validUsername(const string& name)
{
    return name.size() >= 3 && name.size() <= 24 &&
           name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") == string::npos;
}

}

// Load users.txt once, before anything else.
bool AccountStore::load(const string& path, string& error)
{
    const lock_guard<mutex> lock(mutex_);
    if (!loadUsers(path, users_, error))
        return false;
    path_ = path;
    return true;
}

// Find an account by username, or nullptr.
const User* AccountStore::findByName(const string& username) const
{
    for (const auto& user : users_)
        if (user->username() == username)
            return user.get();
    return nullptr;
}

// Make a normal account.
bool AccountStore::registerUser(const string& username, const string& password, string& error)
{
    return addAccount(username, password, "user", error); // registration never makes an admin
}

// Check the username and password, hash the password, give the account
// the next free ID, and save users.txt. If saving fails, the account is removed again.
bool AccountStore::addAccount(const string& username, const string& password, const string& role,
                              string& error)
{
    if (!validUsername(username)) {
        error = "Use 3 to 24 small letters, numbers, or underscores for the username.";
        return false;
    }
    if (password.size() < 8 || password.size() > 128) {
        error = "Use 8 to 128 characters for the password.";
        return false;
    }
    if (role != "user" && role != "admin") {
        error = "Unknown role.";
        return false;
    }
    const string hash = hashPassword(password); // slow, so done before locking

    const lock_guard<mutex> lock(mutex_);
    if (path_.empty()) {
        error = "Accounts are not loaded.";
        return false;
    }
    if (findByName(username)) {
        error = "That username is already taken.";
        return false;
    }
    int id = 1;
    for (const auto& user : users_)
        id = max(id, user->id() + 1);

    if (role == "admin")
        users_.push_back(make_unique<Admin>(id, username, hash));
    else
        users_.push_back(make_unique<User>(id, username, hash, role));

    string saveError;
    if (!saveUsers(path_, users_, saveError)) {
        users_.pop_back(); // not saved, so the account does not exist
        error = "The account could not be saved. Try again.";
        return false;
    }
    return true;
}

// Check a username and password. Returns the user, or nullptr if wrong.
const User* AccountStore::verifyLogin(const string& username, const string& password) const
{
    if (password.size() > 128)
        return nullptr;
    const User* user = nullptr;
    {
        const lock_guard<mutex> lock(mutex_);
        user = findByName(username);
    }
    if (!user) {
        // Do similar work for an unknown name, so timing does not show which names exist.
        static const string otherHash = hashPassword("no such account");
        verifyPassword(password, otherHash);
        return nullptr;
    }
    return verifyPassword(password, user->passwordHash()) ? user : nullptr;
}

// Find an account by ID, or nullptr.
const User* AccountStore::findUserById(int id) const
{
    const lock_guard<mutex> lock(mutex_);
    for (const auto& user : users_)
        if (user->id() == id)
            return user.get();
    return nullptr;
}

// True if there are no accounts yet.
bool AccountStore::empty() const
{
    const lock_guard<mutex> lock(mutex_);
    return users_.empty();
}

}

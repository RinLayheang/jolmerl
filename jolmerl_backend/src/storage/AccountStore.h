#pragma once

// All accounts: registration, login checking, and saving to users.txt.

#include <mutex>
#include <string>

#include "storage/FileManager.h"

namespace jolmerl {

class AccountStore {
public:
    // Load users.txt. Call this once, before the other functions.
    bool load(const string& path, string& error);

    // Make a normal account (or an admin, for setup code). The new account is
    // kept only if it was saved to the file.
    bool registerUser(const string& username, const string& password, string& error);
    bool addAccount(const string& username, const string& password, const string& role,
                    string& error);

    // The user, or nullptr for a wrong username or password.
    const User* verifyLogin(const string& username, const string& password) const;
    const User* findUserById(int id) const;
    bool empty() const;

private:
    const User* findByName(const string& username) const; // lock before calling

    // Accounts are never removed, so a returned User pointer stays valid.
    UserList users_;
    string path_;
    mutable mutex mutex_;
};

}

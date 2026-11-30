#pragma once

#include <string>

using namespace std;

namespace jolmerl {

// One account. The data is private and read through functions (encapsulation).
// It never holds the real password, only the password hash.
class User {
public:
    // Throws invalid_argument if a value is not valid.
    User(int id, string username, string passwordHash, string role = "user");
    virtual ~User() = default;

    int id() const { return id_; }
    const string& username() const { return username_; }
    const string& passwordHash() const { return passwordHash_; }
    const string& role() const { return role_; }

    // virtual: a User pointer that holds an Admin calls Admin's version.
    virtual bool isAdmin() const { return role_ == "admin"; }

private:
    int id_;
    string username_;
    string passwordHash_;
    string role_;
};

}

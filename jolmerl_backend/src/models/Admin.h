#pragma once

#include "User.h"

namespace jolmerl {

// Inheritance: an Admin is a User with the admin role.
// Adding, editing and deleting books (Check 2) are not part of this class yet.
class Admin : public User {
public:
    Admin(int id, string username, string passwordHash);
    bool isAdmin() const override { return true; }
};

// A clear answer for routes and core code before an admin action.
enum class Permission { Allowed, NotSignedIn, NotAdmin };

// user is nullptr when nobody is signed in.
Permission adminPermission(const User* user);

}

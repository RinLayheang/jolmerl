#include "Admin.h"

#include <utility>

using namespace std;

namespace jolmerl {

// An Admin is a User whose role is always "admin".
Admin::Admin(int id, string username, string passwordHash)
    : User(id, std::move(username), std::move(passwordHash), "admin")
{
}

// Say if this user may do an admin action: not signed in, not an admin, or allowed.
Permission adminPermission(const User* user)
{
    if (user == nullptr)
        return Permission::NotSignedIn;
    return user->isAdmin() ? Permission::Allowed : Permission::NotAdmin;
}

}

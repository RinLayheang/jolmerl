#include "Admin.h"

#include <utility>

using namespace std;

namespace jolmerl {

Admin::Admin(int id, string username, string passwordHash)
    : User(id, std::move(username), std::move(passwordHash), "admin")
{
}

Permission adminPermission(const User* user)
{
    if (user == nullptr)
        return Permission::NotSignedIn;
    return user->isAdmin() ? Permission::Allowed : Permission::NotAdmin;
}

}

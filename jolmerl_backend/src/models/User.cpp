#include "User.h"

#include <stdexcept>
#include <utility>

using namespace std;

namespace jolmerl {
namespace {

// Throw invalid_argument with this message if valid is false.
void require(bool valid, const char* message)
{
    if (!valid)
        throw invalid_argument(message);
}

// Not empty, and not only spaces, tabs or line breaks.
bool hasText(const string& value)
{
    return value.find_first_not_of(" \t\r\n") != string::npos;
}

}

// Make an account. Throws invalid_argument if a value is not valid.
User::User(int id, string username, string passwordHash, string role)
    : id_(id),
      username_(std::move(username)),
      passwordHash_(std::move(passwordHash)),
      role_(std::move(role))
{
    require(id_ >= 1, "User ID must be 1 or more");
    require(hasText(username_), "User username must not be empty");
    require(hasText(passwordHash_), "User password hash must not be empty");
    require(role_ == "user" || role_ == "admin", "User role must be user or admin");
}

}

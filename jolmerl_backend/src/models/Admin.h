#pragma once
#include "User.h"
namespace jolmerl {
class Admin : public User {
public:
    bool isAdmin() const noexcept override { return true; }
    // TODO: define librarian operations; routes must check permissions server-side.
};
}

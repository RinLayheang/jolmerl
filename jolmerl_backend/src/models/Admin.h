#pragma once
#include "User.h"
namespace jolmerl {
class Admin : public User {
public:
    Admin() = default;
    Admin(int id, string username, string password);
    
};
}

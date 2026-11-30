#include "Admin.h"
using namespace std;

namespace jolmerl{
    Admin::Admin(int id, string username, string password):
    User(id, username, password, "admin"){
        
    }
}

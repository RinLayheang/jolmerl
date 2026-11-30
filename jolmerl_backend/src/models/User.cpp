#include "User.h"
#include<stdexcept>
#include<utility>

using namespace std;

namespace jolmerl{
    void requireText(const string& value, const char* field){
        if(value.find_first_not_of("\t\r\t") == value.npos){
            throw invalid_argument(string("User ") + field + " must not be empty");
        }
    }
    void require(bool valid, string message){
        if(!valid){
            throw invalid_argument(message);
        }
    }

    User::User(int id, string username, string password, string role):
        id_(id),
        username_(std::move(username)),
        password_(std::move(password)),
        role_(std::move(role)){
            require(id_>=0, "User ID must be 0 or more");
            requireText(username_, "username");
            requireText(password_, "password");
            require(role_ == "user" || role_ == "admin", "User role must be user or admin");
        }
}

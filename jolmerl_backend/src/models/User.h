#pragma once
#include<string>
using namespace std;
namespace jolmerl{
class User{
public:
    User() = default;
    User(int id, string username, string password, string role ="user");

    virtual ~User() = default;

    int id() const{return id_;}
    const string& username() const{return username_;}
    const string& password() const{return password_;}
    const string& role() const{return role_;}

    bool isAdmin() const{return role_ == "admin";}

protected:
    int id_ = 0;
    string username_;
    string password_;
    string role_ = "user";

    };
}

#pragma once
#include <string>

using namespace std;

namespace jolmerl {
class User {
private:
    int id_{};
    string username_;
    string passwordHash_;
public:
    virtual ~User() = default;
    int id() const noexcept { return id_; }
    const string& username() const noexcept { return username_; }
    virtual bool isAdmin() const noexcept { return false; }
    // TODO: validated account creation and authentication; no plaintext passwords.
};
}

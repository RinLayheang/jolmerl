#pragma once
#include <string>
namespace jolmerl {
class User {
private:
    int id_{};
    std::string username_;
    std::string passwordHash_;
public:
    virtual ~User() = default;
    int id() const noexcept { return id_; }
    const std::string& username() const noexcept { return username_; }
    virtual bool isAdmin() const noexcept { return false; }
    // TODO: validated account creation and authentication; no plaintext passwords.
};
}

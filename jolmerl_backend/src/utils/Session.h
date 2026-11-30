#pragma once

// One session for each signed-in browser. The browser keeps only a random token;
// the server remembers which user it belongs to. There is no single
// "current user" shared by everyone.
// Sessions are kept in memory, so everyone signs in again after a restart.

#include <map>
#include <mutex>
#include <string>

#include "utils/PasswordHash.h"

namespace jolmerl {

class SessionStore {
public:
    // A new token with 256 random bits.
    std::string create(int userId)
    {
        const std::string token = randomHex(32);
        const std::lock_guard<std::mutex> lock(mutex_);
        sessions_[token] = userId;
        return token;
    }

    // The user ID, or -1 for a missing or ended session.
    int findUserId(const std::string& token) const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        const auto found = sessions_.find(token);
        return found == sessions_.end() ? -1 : found->second;
    }

    // Logout. An unknown token does nothing.
    void destroy(const std::string& token)
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        sessions_.erase(token);
    }

private:
    mutable std::mutex mutex_; // requests arrive on more than one thread
    std::map<std::string, int> sessions_;
};

}

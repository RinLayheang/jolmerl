#pragma once

// Passwords are never saved. We save a hash made with PBKDF2-HMAC-SHA256,
// using the cryptography library that is built into Windows (bcrypt).
// Saved form:   pbkdf2-sha256$<rounds>$<salt>$<hash>

#include <string>

namespace jolmerl {

// Random bytes from Windows, written as hexadecimal text.
// Throws runtime_error if Windows cannot supply them.
std::string randomHex(std::size_t bytes);

// A new random salt each time, so two equal passwords get different hashes.
std::string hashPassword(const std::string& password);

// true if the password matches the saved hash. false for a damaged hash.
bool verifyPassword(const std::string& password, const std::string& savedHash);

}

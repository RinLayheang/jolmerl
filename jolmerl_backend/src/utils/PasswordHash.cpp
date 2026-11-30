#include "PasswordHash.h"

#include <stdexcept>
#include <vector>

#ifndef _WIN32
#error "PasswordHash.cpp uses the Windows cryptography library."
#endif

#include <windows.h>
#include <bcrypt.h>

using namespace std;

namespace jolmerl {
namespace {

const unsigned long rounds = 600000; // slow on purpose, to slow down guessing
const size_t saltBytes = 16;
const size_t hashBytes = 32;

string toHex(const vector<unsigned char>& data)
{
    static const char digits[] = "0123456789abcdef";
    string text;
    for (unsigned char byte : data) {
        text += digits[byte >> 4];
        text += digits[byte & 15];
    }
    return text;
}

bool fromHex(const string& text, vector<unsigned char>& data)
{
    if (text.empty() || text.size() % 2 != 0 ||
        text.find_first_not_of("0123456789abcdef") != string::npos)
        return false;
    data.clear();
    for (size_t i = 0; i < text.size(); i += 2)
        data.push_back(static_cast<unsigned char>(stoi(text.substr(i, 2), nullptr, 16)));
    return true;
}

vector<unsigned char> randomBytes(size_t count)
{
    vector<unsigned char> data(count);
    if (BCryptGenRandom(nullptr, data.data(), static_cast<ULONG>(data.size()),
                        BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0)
        throw runtime_error("Windows could not create random bytes");
    return data;
}

vector<unsigned char> derive(const string& password, vector<unsigned char> salt,
                             unsigned long iterations)
{
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr,
                                    BCRYPT_ALG_HANDLE_HMAC_FLAG) != 0)
        throw runtime_error("Windows hashing is not available");

    vector<unsigned char> key(hashBytes);
    string copy = password; // the Windows function wants a non-const pointer
    const NTSTATUS status = BCryptDeriveKeyPBKDF2(
        algorithm, reinterpret_cast<PUCHAR>(&copy[0]), static_cast<ULONG>(copy.size()),
        salt.data(), static_cast<ULONG>(salt.size()), iterations,
        key.data(), static_cast<ULONG>(key.size()), 0);
    BCryptCloseAlgorithmProvider(algorithm, 0);
    if (status != 0)
        throw runtime_error("Password hashing failed");
    return key;
}

}

string randomHex(size_t bytes)
{
    return toHex(randomBytes(bytes));
}

string hashPassword(const string& password)
{
    const vector<unsigned char> salt = randomBytes(saltBytes);
    return "pbkdf2-sha256$" + to_string(rounds) + "$" + toHex(salt) + "$" +
           toHex(derive(password, salt, rounds));
}

bool verifyPassword(const string& password, const string& savedHash)
{
    // Cut the saved text at each $.
    vector<string> parts(1);
    for (char ch : savedHash) {
        if (ch == '$')
            parts.push_back("");
        else
            parts.back() += ch;
    }
    if (parts.size() != 4 || parts[0] != "pbkdf2-sha256" || parts[1].empty() ||
        parts[1].size() > 7 || parts[1].find_first_not_of("0123456789") != string::npos)
        return false;
    const unsigned long iterations = stoul(parts[1]);

    vector<unsigned char> salt, expected;
    if (iterations < 1 || !fromHex(parts[2], salt) || !fromHex(parts[3], expected) ||
        expected.size() != hashBytes)
        return false;

    const vector<unsigned char> actual = derive(password, salt, iterations);
    // Compare every byte, so the time does not show how many were right.
    unsigned char difference = 0;
    for (size_t i = 0; i < hashBytes; ++i)
        difference = static_cast<unsigned char>(difference | (actual[i] ^ expected[i]));
    return difference == 0;
}

}

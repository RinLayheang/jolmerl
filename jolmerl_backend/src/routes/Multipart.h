#pragma once

// Reads a form that can contain a file (multipart/form-data).
// Crow 1.2.1 has its own reader, but a badly made request can crash it,
// so every position is checked here.

#include <crow.h>

#include <map>
#include <string>

namespace web {

struct FormPart {
    std::string fileName; // "" for a normal field
    std::string data;
};

using UploadForm = std::map<std::string, FormPart>;

// false if the request is not a correct multipart form.
bool parseUpload(const crow::request& request, UploadForm& form);

// One field as text, or "" if missing.
std::string value(const UploadForm& form, const std::string& name);

}

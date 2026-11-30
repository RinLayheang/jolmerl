#pragma once

// Records are saved one per line, with fields separated by '|'.
// Inside a field:  \ is saved as \\   | as \p   new line as \n   return as \r

#include <string>
#include <vector>

namespace jolmerl {

// Make text safe to put in one field.
inline std::string escapeField(const std::string& text)
{
    std::string out;
    for (char ch : text) {
        if (ch == '\\') out += "\\\\";
        else if (ch == '|') out += "\\p";
        else if (ch == '\n') out += "\\n";
        else if (ch == '\r') out += "\\r";
        else out += ch;
    }
    return out;
}

// Build one line from fields.
inline std::string joinFields(const std::vector<std::string>& fields)
{
    std::string line;
    for (std::size_t i = 0; i < fields.size(); ++i) {
        if (i > 0)
            line += '|';
        line += escapeField(fields[i]);
    }
    return line;
}

// Cut a line back into fields. false if the line has a bad \ code.
// An empty field stays an empty field.
inline bool splitLine(const std::string& line, std::vector<std::string>& fields)
{
    fields.assign(1, "");
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '|') {
            fields.push_back("");
        } else if (line[i] != '\\') {
            fields.back() += line[i];
        } else {
            if (++i >= line.size())
                return false;
            if (line[i] == '\\') fields.back() += '\\';
            else if (line[i] == 'p') fields.back() += '|';
            else if (line[i] == 'n') fields.back() += '\n';
            else if (line[i] == 'r') fields.back() += '\r';
            else return false;
        }
    }
    return true;
}

}

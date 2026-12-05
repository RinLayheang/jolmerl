#include "Multipart.h"

using namespace std;

namespace web {
namespace {

// Finds  key="text"  in a header line such as:  form-data; name="file"; filename="a.txt"
string quoted(const string& line, const string& key)
{
    const string mark = "; " + key + "=\"";
    const size_t start = line.find(mark);
    if (start == string::npos)
        return "";
    const size_t from = start + mark.size();
    const size_t end = line.find('"', from);
    return end == string::npos ? "" : line.substr(from, end - from);
}

}

// Read the parts of an uploaded form (fields and the file).
bool parseUpload(const crow::request& request, UploadForm& form)
{
    const string type = request.get_header_value("Content-Type");
    if (type.compare(0, 19, "multipart/form-data") != 0)
        return false;

    const size_t found = type.find("boundary=");
    if (found == string::npos)
        return false;
    string boundary = type.substr(found + 9);
    boundary = boundary.substr(0, boundary.find(';'));
    if (boundary.size() >= 2 && boundary.front() == '"' && boundary.back() == '"')
        boundary = boundary.substr(1, boundary.size() - 2);
    if (boundary.empty() || boundary.size() > 200)
        return false;

    const string& body = request.body;
    const string delimiter = "--" + boundary;
    if (body.compare(0, delimiter.size(), delimiter) != 0)
        return false;

    size_t position = delimiter.size();
    for (int count = 0; count < 20; ++count) {
        if (body.compare(position, 2, "--") == 0)
            return true; // the last delimiter
        if (body.compare(position, 2, "\r\n") != 0)
            return false;
        position += 2;

        const size_t headerEnd = body.find("\r\n\r\n", position);
        if (headerEnd == string::npos || headerEnd - position > 2000)
            return false;
        const string headers = body.substr(position, headerEnd - position);
        const size_t dataStart = headerEnd + 4;
        const size_t dataEnd = body.find("\r\n" + delimiter, dataStart);
        if (dataEnd == string::npos)
            return false;

        const string name = quoted(headers, "name");
        if (name.empty() || form.count(name))
            return false;
        form[name] = FormPart{quoted(headers, "filename"), body.substr(dataStart, dataEnd - dataStart)};
        position = dataEnd + 2 + delimiter.size();
    }
    return false; // too many parts
}

// Get the value of one text field of the upload form.
string value(const UploadForm& form, const string& name)
{
    const auto found = form.find(name);
    return found == form.end() ? "" : found->second.data;
}

}

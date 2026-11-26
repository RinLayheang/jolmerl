#include "Book.h"

#include <stdexcept>
#include <utility>

using namespace std;

namespace jolmerl {
namespace {

void requireText(const string& value, const char* field)
{
    if (value.find_first_not_of(" \t\r\n") == string::npos)
        throw invalid_argument(string("Book ") + field + " must not be empty");
}

void require(bool valid, const char* message)
{
    if (!valid)
        throw invalid_argument(message);
}

}

Book::Book(int id, string title, string author, string category,
           string filePath, string fileType, int totalPages, int postedBy,
           int year, string description)
    : id_(id),
      title_(move(title)),
      author_(move(author)),
      category_(move(category)),
      filePath_(move(filePath)),
      fileType_(move(fileType)),
      totalPages_(totalPages),
      postedBy_(postedBy),
      year_(year),
      description_(move(description))
{
    require(id_ >= 1, "Book id must be 1 or more");
    requireText(title_, "title");
    requireText(author_, "author");
    requireText(category_, "category");
    requireText(filePath_, "filePath");
    require(fileType_ == "txt" || fileType_ == "pdf", "Book fileType must be txt or pdf");
    require(totalPages_ >= 1, "Book totalPages must be 1 or more");
    require(postedBy_ >= 0, "Book postedBy must not be negative");
    require(year_ >= 0 && year_ <= 9999, "Book year must be 0 to 9999");
}

}

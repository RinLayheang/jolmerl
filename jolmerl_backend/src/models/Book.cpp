#include "Book.h"

#include <stdexcept>
#include <utility>

namespace jolmerl {
namespace {

void requireText(const std::string& value, const char* field)
{
    if (value.find_first_not_of(" \t\r\n") == std::string::npos)
        throw std::invalid_argument(std::string("Book ") + field + " must not be empty");
}

void require(bool valid, const char* message)
{
    if (!valid)
        throw std::invalid_argument(message);
}

}

Book::Book(int id, std::string title, std::string author, std::string category,
           std::string filePath, std::string fileType, int totalPages, int postedBy,
           int year, std::string description)
    : id_(id),
      title_(std::move(title)),
      author_(std::move(author)),
      category_(std::move(category)),
      filePath_(std::move(filePath)),
      fileType_(std::move(fileType)),
      totalPages_(totalPages),
      postedBy_(postedBy),
      year_(year),
      description_(std::move(description))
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

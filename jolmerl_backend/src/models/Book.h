#pragma once
#include <string>

using namespace std;

namespace jolmerl {

class Book {
private:
    int id_;
    string title_;
    string author_;
    string category_;
    string filePath_;
    string fileType_;
    int totalPages_;
    int postedBy_;
    int year_;
    string description_;

public:
    // Throws invalid_argument if a value is not valid:
    //   id          1 or more
    //   title, author, category, filePath   not empty or only spaces
    //   fileType    "txt" or "pdf"
    //   totalPages  1 or more
    //   postedBy    user id, or 0 for a built-in book
    //   year        1 to 9999, or 0 if unknown
    //   description may be empty
    Book(int id, string title, string author, string category,
         string filePath, string fileType, int totalPages, int postedBy,
         int year = 0, string description = "");

    int id() const noexcept { return id_; }
    const string& title() const noexcept { return title_; }
    const string& author() const noexcept { return author_; }
    const string& category() const noexcept { return category_; }
    const string& filePath() const noexcept { return filePath_; }
    const string& fileType() const noexcept { return fileType_; }
    int totalPages() const noexcept { return totalPages_; }
    int postedBy() const noexcept { return postedBy_; }
    int year() const noexcept { return year_; }
    const string& description() const noexcept { return description_; }

    // TODO: editing methods for Library::updateBook().
};

}

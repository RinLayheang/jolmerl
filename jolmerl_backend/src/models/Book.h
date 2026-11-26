#pragma once
#include <string>

namespace jolmerl {

class Book {
private:
    int id_;
    std::string title_;
    std::string author_;
    std::string category_;
    std::string filePath_;
    std::string fileType_;
    int totalPages_;
    int postedBy_;
    int year_;
    std::string description_;

public:
    // Throws std::invalid_argument if a value is not valid:
    //   id          1 or more
    //   title, author, category, filePath   not empty or only spaces
    //   fileType    "txt" or "pdf"
    //   totalPages  1 or more
    //   postedBy    user id, or 0 for a built-in book
    //   year        1 to 9999, or 0 if unknown
    //   description may be empty
    Book(int id, std::string title, std::string author, std::string category,
         std::string filePath, std::string fileType, int totalPages, int postedBy,
         int year = 0, std::string description = "");

    int id() const noexcept { return id_; }
    const std::string& title() const noexcept { return title_; }
    const std::string& author() const noexcept { return author_; }
    const std::string& category() const noexcept { return category_; }
    const std::string& filePath() const noexcept { return filePath_; }
    const std::string& fileType() const noexcept { return fileType_; }
    int totalPages() const noexcept { return totalPages_; }
    int postedBy() const noexcept { return postedBy_; }
    int year() const noexcept { return year_; }
    const std::string& description() const noexcept { return description_; }

    // TODO: editing methods for Library::updateBook().
};

}

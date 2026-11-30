#include "Book.h"

#include <stdexcept>

using namespace std;

namespace jolmerl {

    // Constructor
    Book::Book(int id, string title, string author, string category,
               string filePath, string fileType, int totalPages,
               int postedBy, int year, string description)
    {
        this->id = id;
        this->title = title;
        this->author = author;
        this->category = category;
        this->filePath = filePath;
        this->fileType = fileType;
        this->totalPages = totalPages;
        this->postedBy = postedBy;
        this->year = year;
        this->description = description;

        // Basic validation
        if(id <= 0) {
            throw invalid_argument("Invalid Book ID");
        }

        if(title.empty() || author.empty() || category.empty() || filePath.empty()) {
            throw invalid_argument("Book information cannot be empty");
        }

        if(fileType != "txt" && fileType != "pdf"){
            throw invalid_argument("Only TXT and PDF files are allowed");
        }

        if(totalPages <= 0 || postedBy < 0 || year < 0 || year > 9999){
            throw invalid_argument("Invalid Book information");
        }
    }


    // Update existing Book information
    void Book::updateData(
        const string& title,
        const string& author,
        const string& category,
        const string& filePath,
        const string& fileType,
        int totalPages,
        int postedBy,
        int year,
        const string& description)
    {
        // Basic validation
        if (title.empty() || author.empty() ||
            category.empty() || filePath.empty()) {
            throw invalid_argument("Book information cannot be empty");
        }

        if (fileType != "txt" && fileType != "pdf") {
            throw invalid_argument("Only TXT and PDF files are allowed");
        }

        if (totalPages <= 0 || postedBy < 0 ||
            year < 0 || year > 9999) {
            throw invalid_argument("Invalid Book information");
        }

        // Update the Book information
        this->title = title;
        this->author = author;
        this->category = category;
        this->filePath = filePath;
        this->fileType = fileType;
        this->totalPages = totalPages;
        this->postedBy = postedBy;
        this->year = year;
        this->description = description;
    }

}
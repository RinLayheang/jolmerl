#include "Book.h"

using namespace std;

namespace jolmerl {

    Book::Book(int id, string title, string author, string category,
                string filePath, string fileType, int totalPages, int postedBy,
                int year, string description){
                    this->id=id;
                    this->title=title;
                    this->author=author;
                    this->category=category;
                    this->filePath=filePath;
                    this->fileType=fileType;
                    this->totalPages=totalPages;
                    this->postedBy=postedBy;
                    this->year=year;
                    this->description=description;
    }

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

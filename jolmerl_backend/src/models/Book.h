#pragma once
#include <string>

using namespace std;

namespace jolmerl {

    // One book. The data is private, so other code reads it with the get functions.
    class Book {
        private:

            int id;
            string title;
            string author;
            string category;
            string filePath;
            string fileType;
            int totalPages;
            int postedBy;
            int year;
            string description;

        public:

        // Make a book. Throws invalid_argument if the data is not valid.
        Book(int id, string title, string author, string category,
            string filePath, string fileType, int totalPages, int postedBy,
            int year = 0, string description = "");

        // Get functions: they return one piece of the book's data.
        int getID() const{ return id;}
        string getTitle() const{return title;}
        string getAuthor() const{return author;}
        string getCategory() const{return category;}
        string getFilepath() const{return filePath;}
        string getFiletype() const{return fileType;}
        int getTotalpage() const{return totalPages;}
        int getPostedby() const{return postedBy;}
        int getYear() const{return year;}
        string getDescrip() const{return description;}

        // Change the book's data (not its ID). Throws invalid_argument if not valid.
        void updateData(
            const string& title,
            const string& author,
            const string& category,
            const string& filePath,
            const string& fileType,
            int totalPages,
            int postedBy,
            int year,
            const string& description
    );


    };

}

#pragma once

#include <vector>

#include "models/Book.h"

namespace jolmerl {

    class Library {
    private:
        struct Node {
            Book book;
            Node* prev;
            Node* next;

            Node(const Book& book, Node* previous, Node* following)
                : book(book), prev(previous), next(following) {
            }
        };

        Node* head;
        Node* tail;
        int size;

    public:
        Library() {
            head = nullptr;
            tail = nullptr;
            size = 0;
        }

        ~Library();
        
        // Prevent unsafe copying and moving
        Library(const Library&) = delete;
        Library& operator=(const Library&) = delete;
        Library(Library&&) = delete;
        Library& operator=(Library&&) = delete;        

        bool addBook(const Book& book);
        const Book* findBook(int id) const;
        bool updateBook(
            int id,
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
        void deleteBook(int id);
        std::vector<Book> getAllBooks() const; // oldest first
        int getSize() const { return size; }
    };

}

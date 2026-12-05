#pragma once

#include <vector>

#include "models/Book.h"

namespace jolmerl {

    // A doubly linked list of books. Each node points to the book before it
    // and to the book after it.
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

        // head = the first book, tail = the last book, size = how many books.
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

        // Add a book at the end. Returns false if a book with the same ID exists.
        bool addBook(const Book& book);
        // Find a book by ID. Returns nullptr if there is no such book.
        const Book* findBook(int id) const;
        // Change the information of the book with this ID. Returns false if not found.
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
        // Delete the book with this ID. Does nothing if it is not found.
        void deleteBook(int id);
        std::vector<Book> getAllBooks() const; // oldest first
        // How many books are in the list.
        int getSize() const { return size; }
    };

}

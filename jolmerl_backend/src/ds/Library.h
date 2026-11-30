#pragma once
<<<<<<< HEAD
// Doubly linked list of books; add/find/edit/remove.
// TODO: implement owned nodes with previous/next pointers, head/tail, cleanup,
// and safe empty/single-node operations. Do not substitute std::list.
namespace jolmerl { class Library; }
=======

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
    };

}
>>>>>>> 71d6189 (book_library_sievthing)

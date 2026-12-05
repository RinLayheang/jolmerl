#include "Library.h"

using namespace std;

namespace jolmerl {

    // Destructor: delete all nodes
    Library::~Library(){
        Node* current = head;

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;

            delete temp;
        }

        head = nullptr;
        tail = nullptr;
    }


    // Add a book to the end of the list
    bool Library::addBook(const Book& book) {

        // Step 1: Check for duplicate Book ID
        Node* current = head;

        while (current != nullptr) {
            if (current->book.getID() == book.getID()) {
                return false;
            }
            current = current->next;
        }

        // Step 2: Create a new node
        Node* newNode = new Node(book, tail, nullptr);

        // Step 3: Check if the list is empty
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            // Step 4: Connect the old tail to the new node
            tail->next = newNode;
            // Step 5: Update the tail
            tail = newNode;
        }
        size++;
        return true;
    }

    // Look for a book by its ID.
    // Returns a pointer to the book, or nullptr if there is no such book.
    const Book* Library::findBook(int id) const{
        Node* current=head;
        if(head==nullptr){
            return nullptr;
        }
        while(current!=nullptr){
            if(current->book.getID()!=id){
                current=current->next;
            }else{
                return &current->book;
            }
        }return nullptr;
    }

    // Find the book with this ID and change its information.
    // Returns false if there is no such book.
    bool Library::updateBook(
        int id,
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
        Node* current = head;

        if(head==nullptr){
            return false;
        }

        while (current != nullptr) {
            if (current->book.getID() == id) {
                current->book.updateData(
                    title, author, category,
                    filePath, fileType, totalPages,
                    postedBy, year, description
                );
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Delete the book with this ID, and join the book before it to the book after it.
    void Library::deleteBook(int id){
        // Step 1: search until we find the ID
        Node* current = head;
        while (current != nullptr && current->book.getID() != id) {
            current = current->next;
        }
        if (current == nullptr) {
            return; // empty list, or no book with this ID
        }

        // Step 2: connect the node before to the node after
        if (current->prev != nullptr) {
            current->prev->next = current->next;
        } else {
            head = current->next; // we delete the first node
        }

        // Step 3: connect the node after to the node before
        if (current->next != nullptr) {
            current->next->prev = current->prev;
        } else {
            tail = current->prev; // we delete the last node
        }

        // Step 4: free the memory
        delete current;
        size--;
    }

    // Copy all books into a vector, from the first book (head) to the last (tail).
    std::vector<Book> Library::getAllBooks() const {
        std::vector<Book> books;
        for (Node* current = head; current != nullptr; current = current->next) {
            books.push_back(current->book);
        }
        return books;
    }

}

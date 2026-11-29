#include "Library.h"
<<<<<<< HEAD
// Custom doubly linked list implementation placeholder.
=======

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
        return true;
    }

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

    void Library::deleteBook(int id){
        Node* current=head;

        if(size==1 && current->book.getID()==id){
            head=nullptr;
            tail=nullptr;
            size--;
            return;
        }
        if(head==nullptr){
            return;
        }

        if(current->book.getID()==id){
            head=head->next;
            head->prev=nullptr;
            delete current;
            size--;
            return;
        }
        while(current!=tail){
            if(current->book.getID()!=id){
                current->prev->next = current->next;
                current->next->prev = current->prev;
                delete current;
                size--;
                return;
            }
        }
        if(current->book.getID()==id){
            tail=tail->prev;
            tail->next=nullptr;
            delete current;
            size--;
            return;
        }
        return;
    }

}
>>>>>>> 71d6189 (book_library_sievthing)

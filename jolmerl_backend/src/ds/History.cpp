#include "History.h"
// Custom doubly linked list implementation placeholder.
using namespace std;
namespace jolmerl {
Node::Node(string BID, int Lpage)
    :bookID(BID), lastPage(Lpage), prev(nullptr), next(nullptr) {}

History::History(int value)
    :size(value), head(nullptr), tail(nullptr), current(nullptr) {}

History::~History()
{
    clearNodes();
}

void History::clearNodes() //clear all node when we call destructor
{
    Node* node =head;

    while (node != nullptr) {
        node=node->next;
        delete head;
        head=node;
    }

    head = nullptr;
    tail = nullptr;
    current = nullptr;
}

bool History::addOrUpdate(string BID, int Lpage){

    // Look at every node, including the last one.
    for (Node* c = head; c != nullptr; c = c->next) {
        if (c->getbookid() == BID) {
            c->lastPage = Lpage;
            current = c;
            return true;
        }
    }

    Node* mybook = new Node(BID, Lpage);
    if (head == nullptr) {          // check the pointer, not size
        head = tail = current = mybook;
    } else {                        // put the new book at the front
        mybook->next = head;
        head->prev = mybook;
        head = current = mybook;
    }
    size++;
    return true;
}

string Node::getbookid(){ //due to book id is in private class, so we need a function to get it back
    return bookID;
}

bool History::updatePage(string BID, int Lpage){
    if (Lpage < 1) return false;          // pages start at 1
    for (Node* n = head; n != nullptr; n = n->next) {
        if (n->getbookid() == BID) {
            n->lastPage = Lpage;
            return true;
        }
    }
    return false;                         // this book is not in the history
}

bool History::removeBook(string BID){
    Node* cur = head;
    while (cur != nullptr && cur->getbookid() != BID) {
        cur = cur->next;
    }
    if (cur == nullptr) return false;     // empty list, or not found

    if (cur->prev != nullptr) cur->prev->next = cur->next;
    else head = cur->next;                // removing the first node

    if (cur->next != nullptr) cur->next->prev = cur->prev;
    else tail = cur->prev;                // removing the last node

    // "current" must never point to a deleted node.
    if (current == cur) current = cur->next != nullptr ? cur->next : cur->prev;

    delete cur;
    size--;
    return true;
}

// Delete every record. The list can be used again afterwards.
void History::clear(){
    clearNodes();   // frees the nodes and resets head, tail and current
    size = 0;
}

// The saved page of a book, or 0 if the user has not read it.
int History::getSavedPage(string BID) const{
    for (Node* n = head; n != nullptr; n = n->next) {
        if (n->getbookid() == BID) return n->lastPage;
    }
    return 0;
}

    bool History::search(string BID){
        for (Node* n = head; n != nullptr; n = n->next) {
            if (n->getbookid() == BID) return true;
        }
        return false;
    }
}


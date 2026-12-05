#include "History.h"
// Custom doubly linked list implementation placeholder.
using namespace std;
namespace jolmerl {
Node::Node(string BID, int Lpage)
    :bookID(BID), lastPage(Lpage), prev(nullptr), next(nullptr) {}

History::History()
    :size(0), head(nullptr), tail(nullptr), current(nullptr) {}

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

    //to check whether that book exist in this history or not
    Node *c=head;
    while(c!=nullptr){
        if(c->getbookid()!=BID){
            c=c->next;
        }else if(c->getbookid()==BID){
            c->lastPage=Lpage;
            current=c;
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
        Node* cur=head;
        while(cur!=nullptr && cur->getbookid()!=BID){
            cur=cur->next;
        }

        if(cur==nullptr){
            return false;
        }

        if(cur==head){                  // removing the first node
            head=cur->next;
            if(head!=nullptr) head->prev=nullptr;
            else tail=nullptr;          // list became empty
        }else if(cur==tail){            // removing the last node
            tail=cur->prev;
            tail->next=nullptr;
        }else{                          // removing a middle node
            cur->prev->next=cur->next;
            cur->next->prev=cur->prev;
        }

        if(current==cur){
            if(cur->next!=nullptr){
                current=cur->next;
            }else{
                current=cur->prev;
            }
        }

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

bool History::previousBook(string &BID, int &Lpage){
    if(current==nullptr || current->prev==nullptr){
        return false;
    }
    current=current->prev;
    BID=current->getbookid();
    Lpage=current->lastPage;
    return true;
}

bool History::nextBook(string &BID, int &Lpage){
    if(current==nullptr || current->next==nullptr){
        return false;
    }
    current=current->next;
    BID=current->getbookid();
    Lpage=current->lastPage;
    return true;
}
}

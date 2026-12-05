#include "Playlist.h"
// The playlist of one user (a doubly linked list of book IDs).
using namespace std;
namespace jolmerl {
// Make a record with no neighbours yet.
Book_playlist::Book_playlist(string BID)
    :bookID(BID), prev(nullptr), next(nullptr) {}

// Start with an empty list.
Playlist::Playlist()
    :sizeofplaylist(0), head(nullptr), tail(nullptr), current(nullptr) {}

// Free all the nodes when the Playlist is destroyed.
Playlist::~Playlist()
{
    clearNodes();
}

string Book_playlist::getbookid_P(){ //due to book id is in private class, so we need a function to get it back
    return bookID;
}

// Delete every node one by one, then reset head, tail and current.
void Playlist::clearNodes() //clear all node when we call destructor
{
    Book_playlist* node =head;

    while (node != nullptr) {
        node=node->next;
        delete head;
        head=node;
    }

    head = nullptr;
    tail = nullptr;
    current = nullptr;
    sizeofplaylist=0;
}

// If the book is already in the list, make it current and stop.
// Otherwise make a new node and join it after the tail.
bool Playlist::addBooktoplaylist(string BID){

    //to check whether that book exist in this history or not
    Book_playlist *c=head;
    while(c!=nullptr){
        if(c->getbookid_P()!=BID){
            c=c->next;
        }else if(c->getbookid_P()==BID){
            current=c;
            return true;
        }
    }

    Book_playlist* mybook= new Book_playlist(BID);

    if(sizeofplaylist==0){
        head=tail=current=mybook;
        sizeofplaylist++;
    }else if(sizeofplaylist>0){
        mybook->prev=tail;
        tail->next=mybook;
        tail=current=mybook;
        sizeofplaylist++;
    }
    return true;
}

// Find the book and delete its node. Join the neighbours first, and fix
// head, tail and current if they pointed to it.
bool Playlist::removeBookfromplaylist(string BID){
    Book_playlist* cur=head;
    while(cur!=nullptr && cur->getbookid_P()!=BID){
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
    sizeofplaylist--;
    return true;
}

// Move current to the book before it. Returns false at the head.
bool Playlist:: previousBook_P(string &BID, int &Lpage){
    if(current==nullptr || current->prev==nullptr){
        return false;
    }

    current=current->prev;
    BID=current->getbookid_P();
    return true;
}

// Move current to the book after it. Returns false at the tail.
bool Playlist:: nextBook_P(string &BID, int &Lpage){
    if(current==nullptr || current->next==nullptr){
        return false;
    }

    current=current->next;
    BID=current->getbookid_P();
    return true;
}

// True if the book is in the list.
bool Playlist:: containsBookinplaylist(string BID){
    Book_playlist *c=head;
    if(c==nullptr){
        return false;
    }

    while(c!=nullptr){
        if(c->getbookid_P()==BID){
            return true;
        }
        c=c->next;
    }
    return false;
}

// Make this book current. Returns false if it is not in the list.
bool Playlist::selectBookfromplaylist(string BID){
    Book_playlist *c=head;
    if(c==nullptr){
        return false;
    }

    while(c!=nullptr){
        if(c->getbookid_P()==BID){
            current=c;
            return true;
        }
        c=c->next;
    }
    return false;
}

// Copy all book IDs into a vector, from the head to the tail.
vector<string> Playlist::allBookIDs() const{
    vector<string> ids;
    for(Book_playlist* c=head; c!=nullptr; c=c->next){
        ids.push_back(c->bookID);
    }
    return ids;
}
}

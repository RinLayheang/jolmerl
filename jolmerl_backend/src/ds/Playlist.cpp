#include "Playlist.h"
// Custom doubly linked list implementation placeholder.
using namespace std;
namespace jolmerl {
Book_playlist::Book_playlist(string BID)
    :bookID(BID), prev(nullptr), next(nullptr) {}

Playlist::Playlist()
    :sizeofplaylist(0), head(nullptr), tail(nullptr), current(nullptr) {}

Playlist::~Playlist()
{
    clearNodes();
}

string Book_playlist::getbookid_P(){ //due to book id is in private class, so we need a function to get it back
    return bookID;
}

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

bool Playlist:: previousBook_P(string &BID, int &Lpage){
    if(current==nullptr || current->prev==nullptr){
        return false;
    }

    current=current->prev;
    BID=current->getbookid_P();
    return true;
}

bool Playlist:: nextBook_P(string &BID, int &Lpage){
    if(current==nullptr || current->next==nullptr){
        return false;
    }

    current=current->next;
    BID=current->getbookid_P();
    return true;
}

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

vector<string> Playlist::allBookIDs() const{
    vector<string> ids;
    for(Book_playlist* c=head; c!=nullptr; c=c->next){
        ids.push_back(c->bookID);
    }
    return ids;
}
}

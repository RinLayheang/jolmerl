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

string Node::getbookid(){ //due to book id is in private class, so we need a function to get it back
    return bookID;
}

int Node::getlastpage(){ //due to book id is in private class, so we need a function to get it back
    return lastPage;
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
    size=0;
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

    Node* mybook= new Node(BID,Lpage);
    if(size==0){
        head=tail=current=mybook;
        size++;
    }else if(size>0){
        mybook->next=head;
        head->prev=mybook;
        head=current=mybook;
        size++;
    }
    return true;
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

bool History::updatePage(string BID, int newpage){
        Node *c=head;
        if(c==nullptr){
            return false;
        }
        while(c!=nullptr){
            if(c->bookID==BID){
                c->lastPage=newpage;
                current=c;
                return true;
            }
            c=c->next;
        }
        return false;
    }
}


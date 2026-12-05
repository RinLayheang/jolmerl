#include "History.h"
// Custom doubly linked list implementation placeholder.
using namespace std;
namespace jolmerl {
Book_his::Book_his(string BID, int Lpage)
    :bookID(BID), lastPage(Lpage), prev(nullptr), next(nullptr) {}

History::History()
    :sizeofhistory(0), head(nullptr), tail(nullptr), current(nullptr) {}

History::~History()
{
    clearallbooks();
}

string Book_his::getbookid_H(){ //due to book id is in private class, so we need a function to get it back
    return bookID;
}

int Book_his::getlastpage_H(){ //due to book id is in private class, so we need a function to get it back
    return lastPage;
}

void History::clearallbooks() //clear all node when we call destructor
{
    Book_his* node =head;

    while (node != nullptr) {
        node=node->next;
        delete head;
        head=node;
    }

    head = nullptr;
    tail = nullptr;
    current = nullptr;
    sizeofhistory=0;
}

bool History::addOrUpdatetohistory(string BID, int Lpage){

    //to check whether that book exist in this history or not
    Book_his *c=head;
    while(c!=nullptr){
        if(c->getbookid_H()!=BID){
            c=c->next;
        }else if(c->getbookid_H()==BID){
            c->lastPage=Lpage;
            current=c;
            return true;
        }
    }

    Book_his* mybook= new Book_his(BID,Lpage);
    if(sizeofhistory==0){
        head=tail=current=mybook;
        sizeofhistory++;
    }else if(sizeofhistory>0){
        mybook->next=head;
        head->prev=mybook;
        head=current=mybook;
        sizeofhistory++;
    }
    return true;
}

bool History::removeBookfromhistory(string BID){
        Book_his* cur=head;
        while(cur!=nullptr && cur->getbookid_H()!=BID){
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
        sizeofhistory--;
        return true;
    }

bool History::updatePageinhistory(string BID, int newpage){
        Book_his *c=head;
        if(c==nullptr){
            return false;
        }
        while(c!=nullptr){
            if(c->getbookid_H()==BID){
                c->lastPage=newpage;
                current=c;
                return true;
            }
            c=c->next;
        }
        return false;
    }

bool History:: previousBook_H(string &BID, int &Lpage){
    if(current==nullptr || current->prev==nullptr){
        return false;
    }

    current=current->prev;
    BID=current->getbookid_H();
    Lpage=current->getlastpage_H();
    return true;
}

bool History:: nextBook_H(string &BID, int &Lpage){
    if(current==nullptr || current->next==nullptr){
        return false;
    }

    current=current->next;
    BID=current->getbookid_H();
    Lpage=current->getlastpage_H();
    return true;
}
}


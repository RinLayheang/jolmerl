#pragma once

// Per-user doubly linked list; back/forward, resume, delete one/clear all.
// TODO: implement owned nodes with previous/next pointers, head/tail, cleanup,
// and safe empty/single-node operations. Do not substitute std::list.
#include<string>
using namespace std;

namespace jolmerl {
class Book_his{
private:
    string bookID;
    int lastPage;
    Book_his *prev, *next;

    Book_his(string BID, int Lpage);

    friend class History;

public:
    //function to get book id and latpage since both are private
    string getbookid_H();
    int getlastpage_H();
};

class History{
private:
    int sizeofhistory;
    Book_his *head, *tail, *current;

    History(const History&) = delete;
    History& operator=(const History&) = delete;

public:

    //constructor use to initialize variable 
    History();

    //destructor
    ~History();
    //constructor

    void clearallbooks();

    bool addOrUpdatetohistory(string BID, int Lpage);
    bool updatePageinhistory(string BID, int newpage);
    bool removeBookfromhistory(string BID);
    bool previousBook_H(string &BID, int &Lpage );
    bool nextBook_H(string &BID, int &Lpage);
};
}

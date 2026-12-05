#pragma once

// Per-user doubly linked list; back/forward, resume, delete one/clear all.
// TODO: implement owned nodes with previous/next pointers, head/tail, cleanup,
// and safe empty/single-node operations. Do not substitute std::list.
#include<string>
using namespace std;

namespace jolmerl {
class Node{
private:
    string bookID;

public:

    int lastPage;
    Node *prev, *next;

    Node(string BID, int Lpage);

    //function to get book id and latpage since both are private
    string getbookid();
};

class History{
public:
    int size;
    Node *head, *tail, *current;

    //constructor use to initialize variable 
    History();

    //destructor
    ~History();
    //constructor

    void clearNodes();

    bool addOrUpdate(string BID, int Lpage);
    bool updatePage(string BID, int Lpage);
    bool removeBook(string BID);
    bool search(string BID);
    void clear();
    int getSavedPage(string BID) const;

    // Move `current` to the older/newer record. False at the end of the list.
    bool previousBook(string &BID, int &Lpage);
    bool nextBook(string &BID, int &Lpage);

    // A copy would delete the same nodes twice.
    History(const History&) = delete;
    History& operator=(const History&) = delete;
};
}

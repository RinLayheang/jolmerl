#pragma once

// The reading history of ONE user: a doubly linked list.
// Each node keeps a book ID and the last page read. head is the newest book.
#include<string>
using namespace std;

namespace jolmerl {
// One record in the history: a book ID and the last page read.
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

// The history list. head = newest book, tail = oldest book,
// current = the record that previousBook and nextBook move from.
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

    // Add a book at the head, or change its page if it is already there.
    bool addOrUpdate(string BID, int Lpage);
    // Change the page of a book that is already in the list.
    bool updatePage(string BID, int Lpage);
    // Delete one record. Returns false if the book is not in the list.
    bool removeBook(string BID);
    // True if the book is in the list.
    bool search(string BID);
    // Delete every record.
    void clear();
    // The saved page of a book, or 0 if it was not read.
    int getSavedPage(string BID) const;

    // Move `current` to the older/newer record. False at the end of the list.
    bool previousBook(string &BID, int &Lpage);
    bool nextBook(string &BID, int &Lpage);

    // A copy would delete the same nodes twice.
    History(const History&) = delete;
    History& operator=(const History&) = delete;
};
}

#pragma once
// The playlist of ONE user: a doubly linked list of book IDs.
// New books are added at the tail, so the order is the order they were added.
#include<string>
#include<vector>
using namespace std;
namespace jolmerl {

// One record in the playlist: a book ID.
class Book_playlist{
private:
    string bookID;
    Book_playlist *prev, *next;

    Book_playlist(string BID);

    friend class Playlist;

public:
    //function to get book id and latpage since both are private
    string getbookid_P();
};

// The playlist. head = first book, tail = last book,
// current = the book that previousBook_P and nextBook_P move from.
class Playlist{
private:
    int sizeofplaylist;
    Book_playlist *head, *tail, *current;

    Playlist(const Playlist&) = delete;
    Playlist& operator=(const Playlist&) = delete;

public:

    //constructor use to initialize variable 
    Playlist();

    //destructor
    ~Playlist();
    //constructor

    void clearNodes();

    // Add a book at the tail. If it is already there, it only becomes current.
    bool addBooktoplaylist(string BID);
    // Delete one book. Returns false if it is not in the list.
    bool removeBookfromplaylist(string BID);
    // Move current to the book before it. Returns false at the head.
    bool previousBook_P(string &BID, int &Lpage );
    // Move current to the book after it. Returns false at the tail.
    bool nextBook_P(string &BID, int &Lpage);
    // True if the book is in the list.
    bool containsBookinplaylist(string BID);
    // Make this book current. Returns false if it is not in the list.
    bool selectBookfromplaylist(string BID);

    // All book IDs from head to tail, for the playlist page and for saving.
    vector<string> allBookIDs() const;

};
}

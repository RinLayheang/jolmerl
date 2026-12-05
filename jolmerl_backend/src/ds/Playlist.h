#pragma once
// Per-user doubly linked list; saved books and next/previous.
// TODO: implement owned nodes with previous/next pointers, head/tail, cleanup,
// and safe empty/single-node operations. Do not substitute std::list.
#include<string>
#include<vector>
using namespace std;
namespace jolmerl {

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

    bool addBooktoplaylist(string BID);
    bool removeBookfromplaylist(string BID);
    bool previousBook_P(string &BID, int &Lpage );
    bool nextBook_P(string &BID, int &Lpage);
    bool containsBookinplaylist(string BID);
    bool selectBookfromplaylist(string BID);

    // All book IDs from head to tail, for the playlist page and for saving.
    vector<string> allBookIDs() const;

};
}

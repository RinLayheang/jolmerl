// Console test for the Playlist doubly linked list. It does not need Crow or the server.
// The list hides head and tail, so we read it with select, next and previous.
#include <iostream>
#include <string>
#include <vector>

#include "ds/Playlist.h"

using namespace std;
using namespace jolmerl;

int failed = 0;
void check(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) failed++;
}

// Walks forward from the first id and backward from the last id.
// A broken prev or next link makes one of the two walks different.
bool listIs(Playlist& list, const vector<string>& expected) {
    if (expected.empty()) return true;
    string id;
    int page = 0;
    if (!list.selectBookfromplaylist(expected.front())) return false;
    for (size_t i = 1; i < expected.size(); i++) {
        if (!list.nextBook_P(id, page) || id != expected[i]) return false;
    }
    if (list.nextBook_P(id, page)) return false;              // must stop at the tail
    if (!list.selectBookfromplaylist(expected.back())) return false;
    for (size_t i = expected.size() - 1; i-- > 0;) {
        if (!list.previousBook_P(id, page) || id != expected[i]) return false;
    }
    return !list.previousBook_P(id, page);                    // must stop at the head
}

int main() {
    string id;
    int page = 0;

    // Empty list.
    Playlist empty;
    check(!empty.containsBookinplaylist("1"), "empty: contains is false");
    check(!empty.selectBookfromplaylist("1"), "empty: select fails");
    check(!empty.removeBookfromplaylist("1"), "empty: remove fails");
    check(!empty.nextBook_P(id, page) && !empty.previousBook_P(id, page), "empty: next and previous fail");
    empty.clearNodes();
    check(!empty.containsBookinplaylist("1"), "empty: clear is safe");

    // One book.
    Playlist one;
    check(one.addBooktoplaylist("1") && one.containsBookinplaylist("1"), "one: add and contains");
    check(!one.nextBook_P(id, page) && !one.previousBook_P(id, page), "one: no next or previous");
    check(one.removeBookfromplaylist("1") && !one.containsBookinplaylist("1"), "one: remove the only book");
    check(!one.nextBook_P(id, page), "one: list is empty again");
    check(one.addBooktoplaylist("2") && listIs(one, {"2"}), "one: add again after it was empty");

    // Many books are added at the tail, in order.
    Playlist list;
    for (const string b : {"1", "2", "3", "4", "5"}) list.addBooktoplaylist(b);
    check(listIs(list, {"1", "2", "3", "4", "5"}), "many: added at the tail in order");

    // A book that is already in the list is not added twice.
    list.addBooktoplaylist("3");
    check(listIs(list, {"1", "2", "3", "4", "5"}), "duplicate: not added twice");
    list.addBooktoplaylist("2");
    check(list.nextBook_P(id, page) && id == "3", "duplicate: it becomes the current book");

    // Select, next and previous.
    check(list.selectBookfromplaylist("4"), "select: finds a book");
    check(list.previousBook_P(id, page) && id == "3", "previous from 4 is 3");
    check(list.nextBook_P(id, page) && id == "4", "next from 3 is 4");
    check(!list.selectBookfromplaylist("99") && list.nextBook_P(id, page) && id == "5",
          "select: a missing book changes nothing");

    // Delete the middle, the first and the last book.
    check(list.removeBookfromplaylist("3") && listIs(list, {"1", "2", "4", "5"}), "delete middle");
    check(list.removeBookfromplaylist("1") && listIs(list, {"2", "4", "5"}), "delete first (head moves)");
    check(list.removeBookfromplaylist("5") && listIs(list, {"2", "4"}), "delete last (tail moves)");
    check(!list.removeBookfromplaylist("99") && listIs(list, {"2", "4"}), "delete a missing book");
    check(!list.containsBookinplaylist("3") && list.containsBookinplaylist("4"), "contains after deletes");

    // Deleting the current book moves current to a neighbour.
    Playlist cur;
    for (const string b : {"a", "b", "c"}) cur.addBooktoplaylist(b);
    cur.selectBookfromplaylist("b");
    cur.removeBookfromplaylist("b");
    check(cur.nextBook_P(id, page) || cur.previousBook_P(id, page), "delete current: current is still valid");
    check(listIs(cur, {"a", "c"}), "delete current: links are correct");
    cur.selectBookfromplaylist("c");
    cur.removeBookfromplaylist("c");
    check(cur.previousBook_P(id, page) == false && listIs(cur, {"a"}), "delete current tail: one book is left");

    // Clear, then use the list again.
    list.clearNodes();
    check(!list.containsBookinplaylist("2") && !list.nextBook_P(id, page), "clear: list is empty");
    check(list.addBooktoplaylist("7") && list.addBooktoplaylist("8") && listIs(list, {"7", "8"}),
          "clear: the list works again");

    // allBookIDs gives the order head to tail (used by the playlist page and saving).
    Playlist all;
    check(all.allBookIDs().empty(), "allBookIDs: empty list");
    for (const string b : {"4", "5", "6"}) all.addBooktoplaylist(b);
    all.removeBookfromplaylist("5");
    check(all.allBookIDs() == vector<string>({"4", "6"}), "allBookIDs: head to tail after a delete");

    cout << (failed == 0 ? "ALL PLAYLIST TESTS PASSED" : "SOME PLAYLIST TESTS FAILED") << endl;
    return failed == 0 ? 0 : 1;
}

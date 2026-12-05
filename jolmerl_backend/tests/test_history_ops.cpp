#include <iostream>
#include <string>

#include "ds/History.h"

using namespace std;
using namespace jolmerl;

int failed = 0;
void check(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) failed++;
}

// Reads both ways, so a broken prev or next link is found.
bool listIs(History& history, const string& expected) {
    string forward, backward;
    int count = 0;
    for (Node* n = history.head; n != nullptr; n = n->next) { forward += n->getbookid(); count++; }
    for (Node* n = history.tail; n != nullptr; n = n->prev) backward = n->getbookid() + backward;
    return forward == expected && backward == expected && history.size == count;
}

int main() {
    History a;
    check(!a.removeBook("1") && a.getSavedPage("1") == 0, "empty history is safe");
    a.clear();
    check(listIs(a, ""), "clear an empty history");

    for (const string id : {"1", "2", "3", "4", "5"}) a.addOrUpdate(id, 1);
    check(listIs(a, "54321"), "newest first");
    check(a.updatePage("3", 9) && a.getSavedPage("3") == 9, "update page");
    check(!a.updatePage("3", 0) && a.getSavedPage("3") == 9, "page 0 refused");
    check(!a.updatePage("99", 2), "missing book not updated");

    check(a.removeBook("5") && listIs(a, "4321"), "remove first (it was current)");
    check(a.current != nullptr && a.current->getbookid() == "4", "current moved safely");
    check(a.removeBook("1") && listIs(a, "432"), "remove last");
    check(a.removeBook("3") && listIs(a, "42"), "remove middle");
    check(!a.removeBook("99") && listIs(a, "42"), "remove missing");
    a.removeBook("4");
    a.removeBook("2");
    check(listIs(a, "") && a.current == nullptr, "remove the only one");
    check(a.addOrUpdate("7", 2) && listIs(a, "7"), "add after removing all");

    History b;
    b.addOrUpdate("8", 3);
    a.clear();
    check(listIs(a, "") && listIs(b, "8"), "clear does not touch another user's history");
    check(a.addOrUpdate("1", 1) && listIs(a, "1"), "add after clear");

    // previousBook and nextBook move the current record along the list.
    // The list is 3, 2, 1 (newest first) and current is 3.
    History c;
    string id;
    int page = 0;
    check(!c.nextBook(id, page) && !c.previousBook(id, page), "empty: next and previous fail");
    c.addOrUpdate("1", 10);
    c.addOrUpdate("2", 20);
    c.addOrUpdate("3", 30);
    check(!c.previousBook(id, page), "newest record: previousBook fails");
    check(c.nextBook(id, page) && id == "2" && page == 20, "nextBook gives 2 and its page");
    check(c.nextBook(id, page) && id == "1" && page == 10, "nextBook gives 1 and its page");
    check(!c.nextBook(id, page) && id == "1", "oldest record: nextBook fails and changes nothing");
    check(c.previousBook(id, page) && id == "2" && page == 20, "previousBook gives 2 and its page");
    check(c.previousBook(id, page) && id == "3" && page == 30, "previousBook gives 3 and its page");
    c.addOrUpdate("1", 11); // reading a book again makes it current, but it keeps its place
    check(c.nextBook(id, page) == false && c.previousBook(id, page) && id == "2", "re-read book is current and keeps its place");
    return failed;
}

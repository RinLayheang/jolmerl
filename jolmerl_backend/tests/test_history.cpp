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

// Read forward from head, for example "3 2 1 "
string forwardIds(History& history) {
    string text;
    for (Node* n = history.head; n != nullptr; n = n->next) text += n->getbookid() + " ";
    return text;
}

// Read backward from tail. This proves the prev links are correct.
string backwardIds(History& history) {
    string text;
    for (Node* n = history.tail; n != nullptr; n = n->prev) text += n->getbookid() + " ";
    return text;
}

int main() {
    History history(0); // start with 0 books
    check(history.head == nullptr && history.tail == nullptr, "empty list");

    history.addOrUpdate("1", 1);
    check(history.head == history.tail && history.size == 1, "one record");

    history.addOrUpdate("2", 1);
    history.addOrUpdate("3", 1);
    check(forwardIds(history) == "3 2 1 " && backwardIds(history) == "1 2 3 ", "links both ways");

    history.addOrUpdate("1", 7); // "1" is the LAST node
    check(history.size == 3 && history.tail->lastPage == 7, "update last node, no duplicate");

    history.clearNodes();
    check(history.head == nullptr && history.tail == nullptr && history.current == nullptr, "cleanup");
    return failed;
}

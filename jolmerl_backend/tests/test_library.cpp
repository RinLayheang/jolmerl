#include <iostream>
#include <string>

#include "ds/Library.h"

using namespace std;
using namespace jolmerl;

int failed = 0;
void check(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) failed++;
}

Book make(int id, const string& title) {
    return Book(id, title, "Author", "Study", "data/books/x.txt", "txt", 3, 0);
}

// The IDs in order, for example "1 2 3 "
string ids(const Library& library) {
    string text;
    for (const auto& book : library.getAllBooks()) text += to_string(book.getID()) + " ";
    return text;
}

int main() {
    Library library;
    library.deleteBook(1);
    check(library.getSize() == 0 && library.findBook(1) == nullptr, "empty list is safe");

    check(library.addBook(make(1, "A")) && ids(library) == "1 ", "add one");
    library.deleteBook(1);
    check(ids(library) == "" && library.getSize() == 0, "delete the only book");

    for (int id = 1; id <= 5; id++) library.addBook(make(id, "Book"));
    check(!library.addBook(make(3, "Again")) && library.getSize() == 5, "duplicate ID refused");
    check(library.findBook(4) != nullptr && library.findBook(9) == nullptr, "find");
    check(library.updateBook(2, "New", "B", "C", "p", "txt", 1, 0, 2026, "d")
          && library.findBook(2)->getTitle() == "New", "update");
    library.deleteBook(1);
    check(ids(library) == "2 3 4 5 ", "delete first");
    library.deleteBook(4);
    check(ids(library) == "2 3 5 ", "delete middle");
    library.deleteBook(5);
    check(ids(library) == "2 3 ", "delete last");
    library.deleteBook(99);
    check(ids(library) == "2 3 " && library.getSize() == 2, "delete missing ID");
    check(library.addBook(make(6, "After")) && ids(library) == "2 3 6 ", "add after deleting");
    return failed;
}

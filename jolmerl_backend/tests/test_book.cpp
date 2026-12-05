// Console test for the Book class. It does not need Crow or the server.
#include <iostream>
#include <stdexcept>
#include <string>

#include "models/Book.h"

using namespace std;
using namespace jolmerl;

int failed = 0;

// Prints PASS or FAIL for one check.
void check(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) failed++;
}

// Returns true if making this book throws invalid_argument.
bool isRejected(int id, string title, string author, string category, string path,
                string type, int pages, int postedBy, int year = 0) {
    try {
        Book book(id, title, author, category, path, type, pages, postedBy, year);
    } catch (const invalid_argument&) {
        return true;
    }
    return false;
}

int main() {
    // A good book keeps all its data.
    Book book(1, "My Book", "Dara", "Study", "data/books/1.txt", "txt", 3, 7, 2020, "A short book");
    check(book.getID() == 1, "id");
    check(book.getTitle() == "My Book", "title");
    check(book.getAuthor() == "Dara", "author");
    check(book.getCategory() == "Study", "category");
    check(book.getFilepath() == "data/books/1.txt", "file path");
    check(book.getFiletype() == "txt", "file type");
    check(book.getTotalpage() == 3, "total pages");
    check(book.getPostedby() == 7, "posted by");
    check(book.getYear() == 2020, "year");
    check(book.getDescrip() == "A short book", "description");

    // The year and the description are optional.
    Book plain(2, "Plain", "Dara", "Study", "data/books/2.pdf", "pdf", 5, 0);
    check(plain.getYear() == 0 && plain.getDescrip() == "", "year and description default to empty");

    // Bad data is refused.
    check(isRejected(0, "T", "A", "C", "p", "txt", 3, 0), "id 0 is refused");
    check(isRejected(3, "", "A", "C", "p", "txt", 3, 0), "empty title is refused");
    check(isRejected(3, "T", "", "C", "p", "txt", 3, 0), "empty author is refused");
    check(isRejected(3, "T", "A", "", "p", "txt", 3, 0), "empty category is refused");
    check(isRejected(3, "T", "A", "C", "", "txt", 3, 0), "empty file path is refused");
    check(isRejected(3, "T", "A", "C", "p", "doc", 3, 0), "only txt and pdf are allowed");
    check(isRejected(3, "T", "A", "C", "p", "txt", 0, 0), "0 pages is refused");
    check(isRejected(3, "T", "A", "C", "p", "txt", 3, -1), "negative poster id is refused");
    check(isRejected(3, "T", "A", "C", "p", "txt", 3, 0, 10000), "year over 9999 is refused");

    // updateData changes the data, but never the id.
    book.updateData("New Title", "Sok", "Story", "data/books/1.pdf", "pdf", 9, 7, 2021, "New text");
    check(book.getID() == 1, "update: the id stays the same");
    check(book.getTitle() == "New Title" && book.getAuthor() == "Sok", "update: title and author");
    check(book.getFiletype() == "pdf" && book.getTotalpage() == 9, "update: file type and pages");

    // A bad update throws and keeps the old data.
    bool threw = false;
    try {
        book.updateData("", "Sok", "Story", "data/books/1.pdf", "pdf", 9, 7, 2021, "");
    } catch (const invalid_argument&) {
        threw = true;
    }
    check(threw && book.getTitle() == "New Title", "bad update is refused and the book is unchanged");

    cout << (failed == 0 ? "ALL BOOK TESTS PASSED" : "SOME BOOK TESTS FAILED") << endl;
    return failed == 0 ? 0 : 1;
}

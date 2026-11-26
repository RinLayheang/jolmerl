#include "Library.h"
// Custom doubly linked list implementation placeholder.
// Console tests for Library::addBook(). They do not need Crow or the server.
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

#include "ds/Library.h"

using namespace std;
using namespace jolmerl;

static int failures = 0;

static void check(bool passed, const char* name)
{
    cout << (passed ? "PASS  " : "FAIL  ") << name << endl;
    if (!passed) ++failures;
}

static Book makeBook(int id, const string& title)
{
    return Book(id, title, "Dara", "Study", "data/books/book.txt", "txt", 3, 0);
}

static vector<int> idsOf(const vector<Book>& books)
{
    vector<int> ids;
    for (const Book& book : books) ids.push_back(book.id());
    return ids;
}

static void testEmpty()
{
    Library library;
    check(library.empty() && library.size() == 0, "empty: size is 0");
    check(library.firstToLast().empty() && library.lastToFirst().empty(),
          "empty: both traversals are empty");
}

static void testOne()
{
    Library library;
    check(library.addBook(makeBook(1, "First")), "one: add returns true");
    check(library.size() == 1, "one: size is 1");
    check(idsOf(library.firstToLast()) == vector<int>{1} &&
              idsOf(library.lastToFirst()) == vector<int>{1},
          "one: prev and next end after one book");
}

static void testSeveral()
{
    Library library;
    const bool added = library.addBook(makeBook(5, "A")) &&
                       library.addBook(makeBook(2, "B")) &&
                       library.addBook(makeBook(9, "C"));
    check(added && library.size() == 3, "several: size is 3");
    check(idsOf(library.firstToLast()) == vector<int>{5, 2, 9},
          "several: next links give 5, 2, 9");
    check(idsOf(library.lastToFirst()) == vector<int>{9, 2, 5},
          "several: prev links give 9, 2, 5");
}

static void testDuplicate()
{
    Library library;
    library.addBook(makeBook(1, "First"));
    library.addBook(makeBook(2, "Second"));
    library.addBook(makeBook(3, "Third"));

    check(!library.addBook(makeBook(1, "Copy of head")), "duplicate: head id is rejected");
    check(!library.addBook(makeBook(2, "Copy of middle")), "duplicate: middle id is rejected");
    check(!library.addBook(makeBook(3, "Copy of tail")), "duplicate: tail id is rejected");
    check(library.size() == 3 &&
              idsOf(library.firstToLast()) == vector<int>{1, 2, 3} &&
              idsOf(library.lastToFirst()) == vector<int>{3, 2, 1},
          "duplicate: links and size are unchanged");
    check(library.firstToLast()[0].title() == "First", "duplicate: old book is kept");
}

static void testOwnCopy()
{
    Library library;
    {
        Book temporary = makeBook(4, "Temporary");
        library.addBook(temporary);
    }
    check(library.firstToLast()[0].title() == "Temporary",
          "copy: book stays after the original is gone");
}

int main()
{
    static_assert(!is_copy_constructible_v<Library>, "Library must not be copyable");
    static_assert(!is_copy_assignable_v<Library>, "Library must not be copy-assignable");

    testEmpty();
    testOne();
    testSeveral();
    testDuplicate();
    testOwnCopy();

    cout << (failures == 0 ? "All tests passed." : "Some tests failed.") << endl;
    return failures == 0 ? 0 : 1;
}

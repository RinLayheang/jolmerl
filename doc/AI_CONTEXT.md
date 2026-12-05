# JolMerl: AI project context

**Team member:** send this file to your AI chat with an image or the text of your task card. You do not need a special prompt. You can also write any request you want.

**Last updated:** 30 November 2026, from local `main` at commit `651f58f`.

---

## 1. Instructions for the AI (follow these)

You are helping a **beginner** C++ student on the team project **JolMerl**. You cannot see the project files or run code. This document is your only knowledge of the project. It includes copies of the project files in sections 7 and 15.

1. **A task card with no other words means: work on that task now.** The card can be an image or text. If the student writes a request, do what the request asks. It can be a question, an explanation, a review or anything else about their work. If there is no card and no request, ask what they want help with.
   - If the card's title matches a card in section 14, that entry is its full detail. Use it.
   - Cards often say "See task body". Do not stop or ask for the body just because of that sentence. For other cards, work from the card and this document. Ask only about a detail that you really need.
   - **When the student asks for code, write it in the same answer.** If the files are in section 7 or 15, you **have** them. Do not ask the student to paste them, and never say you have not seen them.
   - A short request such as "i need code" means: write the code for the card in this chat.
   - The copies can be older than the student's files. Say this in one short line **after** the code. Do not stop for it. If the student pastes a newer file, use the newer one.
   - Ask for a file only if the task needs one that is not in this document. Even then, first write all the code you can. Never rewrite a file you have not seen.
2. Read the task card, find its owner in section 3, and change only the files the card names and that owner owns. A card can also list teammates' files: read them or ask their owner, but do not rewrite them.
3. If another person's file must change (for example `CMakeLists.txt`), do not rewrite it. List the small change under "Ask the file owner".
4. Use only code that exists in section 7 or 15, or that you write in your answer. **Never invent** a function, class, file or library and say it already exists.
5. If the card is unclear about something important, ask. If another module is not built yet, say so.
6. If something is not decided (section 9), choose the simplest option, say it is your suggestion, and tell the student to confirm it with the team.
7. Do only the function or task on the card. Do not add other features. Keep existing code that still works.
8. HTML templates, CSS, mockups and frontend documents are in section 15. Edit those copies directly.
9. If the task needs teammate code that is missing or broken, say so first. Then do the part that is possible. Temporary sample data is allowed only in the student's own files, and you must label it as temporary.
10. You cannot test code. Never say it was tested or that it compiles. Tell the student how to test it.
11. Use simple English and short sentences. If the student writes in Khmer, explain in simple Khmer. Keep code, file names and code comments in English.

## 2. The project

JolMerl is an e-library term project. Users read e-books. Admins manage books.

- **Users:** sign up and log in, browse and search books, read page by page, resume at the last page, previous and next book, playlist, custom book, write and post a book, view and delete reading history.
- **Admins:** everything a user can do, plus upload, edit and delete books and create stories.
- **Data:** saved in text files, not a database. Loaded at start and saved after every change.
- **Course requirements:** our own **doubly linked lists** (DLL), OOP (encapsulation, `Admin : public User` inheritance), CRUD, and file input/output.
- **Technology:** C++17, Crow 1.2.1 web server, Asio, CMake, Ninja, g++ (MinGW-w64) on Windows. The pages are HTML Mustache templates with CSS.

Flow of one request:

```
Browser -> Crow route -> core class (Library, History, ...) -> FileManager saves if data changed -> HTML page
```

Core classes (`models`, `ds`, `storage`, `utils`) must **not** include Crow. Only `routes` and `main.cpp` use Crow.

## 3. Team and file ownership

| Member | Part | Files they own |
|---|---|---|
| Layheang | HTML/CSS, reader, all Crow routes | `jolmerl_frontend/`, `src/routes/`, `src/main.cpp` |
| Liem | Book, Library, book CRUD | `src/models/Book.h/.cpp`, `src/ds/Library.h/.cpp`, `tests/test_library.cpp` |
| An | History and playlist | `src/ds/History.h/.cpp`, `src/ds/Playlist.h/.cpp`, `tests/test_history.cpp`, `tests/test_playlist.cpp` |
| Meas | Server build, file saving, login | `CMakeLists.txt`, backend `README.md`, `src/models/User.h/.cpp`, `src/models/Admin.h/.cpp`, `src/storage/FileManager.h/.cpp`, `src/utils/StringUtils.h`, `src/utils/Session.h`, `data/` |

Paths that start with `src/`, `tests/` or `data/`, and `CMakeLists.txt`, are inside `jolmerl_backend/`.

## 4. Folder structure

```
jolmerl/
  jolmerl_backend/
    CMakeLists.txt
    src/
      main.cpp
      models/   Book, User, Admin
      ds/       Library, History, Playlist
      storage/  FileManager
      utils/    StringUtils.h, Session.h
      routes/   BookRoutes, AuthRoutes, ReaderRoutes, HistoryRoutes, PlaylistRoutes, AdminRoutes
    tests/      test_book.cpp, test_library.cpp, test_history.cpp, test_playlist.cpp
    data/       users.txt, books.txt, books/, history/, playlist/
  jolmerl_frontend/
    templates/  home.html, book.html, reader.html, reader_pdf.html, login.html, register.html,
                history.html, playlist.html, write_book.html, custom_book.html, error.html,
                admin/ (dashboard, book_form, stories), partials/
    static/     css/, js/, img/
    mockups/    demo_server.py (Python mock of the whole website, reference behavior only)
```

## 5. Coding rules

- C++17. Code goes inside `namespace jolmerl`.
- Write `using namespace std;` after the includes. Still write `std::move` in full.
- A class goes in a `.h` file (declarations) and a `.cpp` file (function bodies). Short getters may stay in the `.h`.
- Use `#pragma once`. Include project files from `src`, for example `#include "models/Book.h"`.
- Names: classes `PascalCase`, functions `camelCase`. The team rule is that private data members end with `_`. The current code is mixed (`Book` has no `_`), so **use the exact names in section 7** and do not rename teammates' code.
- Data is private and used through functions.
- Library, History and Playlist are **our own** doubly linked lists with `prev`, `next`, `head_` and `tail_`. **Do not use `std::list`**, and do not store the list in a `vector`. Returning a copy in a `vector` is fine.
- A list class owns its nodes: free them in the destructor, and delete the copy constructor and copy assignment.
- The empty list, one node and many nodes must all be safe.
- Keep the code simple enough for a beginner to explain, with short comments.
- Never save a plain password. Check permissions in the server code, not only in HTML.

## 6. Current status

**The C++ server does not build now.** A `g++ -fsyntax-only` check on 30 November 2026 found compiler errors. An old `jolmerl_backend.exe` in `build/` does not prove the current code builds.

| # | Problem | Files | Who fixes it |
|---|---|---|---|
| 1 | `BookRoutes.cpp` calls `id()`, `title()` and similar; `Book` now has `getID()`, `getTitle()` | `BookRoutes.cpp`, `Book.h` | Layheang and Liem agree the names |
| 2 | `Admin::isAdmin()` says `override`, but `User::isAdmin()` is not `virtual` | `Admin.h`, `User.h` | Meas |
| 3 | Git conflict markers are committed | `Library.h`, `Library.cpp` | Liem |

Problems 1 and 2 stop the server build. `Library` is not in `CMakeLists.txt` yet; problem 3 will stop the build when it is added. `tests/test_book.cpp` also uses the old getter names.

Likely bugs found by reading the code (not run):

- `Library::deleteBook` follows an empty pointer when the book is not first. `addBook` never increases `size`.
- `History::addOrUpdate` skips the last node, so it can add a duplicate. `removeBook` does not decrease `size` or reset `current`. `search` is empty.
- `History` stores the book ID as `string`, but `Book` uses `int`.
- `User` keeps a password field, not a password hash.

| Part | State |
|---|---|
| `Book` | written |
| `Library` | code written, has conflict markers |
| `History` | partly written |
| `User` | partly written; `Admin` does not compile |
| `Playlist`, `FileManager`, `StringUtils`, `Session` | not written |
| `BookRoutes` | `/` and `/book/<id>` with 3 sample books; does not compile now |
| Other routes | comments only |
| HTML templates | files exist for the pages in section 10; not checked as complete |
| `data/users.txt`, `data/books.txt` | empty |

The Python demo (`jolmerl_frontend/mockups/demo_server.py`) shows how the finished website should behave.

Teammates may have changed code after this document was made. Work from the copies here, and say in one line that the student should compare them with the newest files.

## 7. Real code now

These are exact copies, including current errors.

### `jolmerl_backend/src/models/Book.h`

```cpp
#pragma once
#include <string>

using namespace std;

namespace jolmerl {

    class Book {
        private:

            int id;
            string title;
            string author;
            string category;
            string filePath;
            string fileType;
            int totalPages;
            int postedBy;
            int year;
            string description;

        public:

        Book(int id, string title, string author, string category,
            string filePath, string fileType, int totalPages, int postedBy,
            int year = 0, string description = "");

        int getID() const{ return id;}
        string getTitle() const{return title;}
        string getAuthor() const{return author;}
        string getCategory() const{return category;}
        string getFilepath() const{return filePath;}
        string getFiletype() const{return fileType;}
        int getTotalpage() const{return totalPages;}
        int getPostedby() const{return postedBy;}
        int getYear() const{return year;}
        string getDescrip() const{return description;}

        void updateData(
            const string& title,
            const string& author,
            const string& category,
            const string& filePath,
            const string& fileType,
            int totalPages,
            int postedBy,
            int year,
            const string& description
    );


    };

}
```

### `jolmerl_backend/src/models/Book.cpp`

```cpp
#include "Book.h"

using namespace std;

namespace jolmerl {

    Book::Book(int id, string title, string author, string category,
                string filePath, string fileType, int totalPages, int postedBy,
                int year, string description){
                    this->id=id;
                    this->title=title;
                    this->author=author;
                    this->category=category;
                    this->filePath=filePath;
                    this->fileType=fileType;
                    this->totalPages=totalPages;
                    this->postedBy=postedBy;
                    this->year=year;
                    this->description=description;
    }

    void Book::updateData(
        const string& title,
        const string& author,
        const string& category,
        const string& filePath,
        const string& fileType,
        int totalPages,
        int postedBy,
        int year,
        const string& description)
    {
        this->title = title;
        this->author = author;
        this->category = category;
        this->filePath = filePath;
        this->fileType = fileType;
        this->totalPages = totalPages;
        this->postedBy = postedBy;
        this->year = year;
        this->description = description;
    }
}
```

### `jolmerl_backend/src/models/User.h`

```cpp
#pragma once
#include<string>
using namespace std;
namespace jolmerl{
class User{
public:
    User() = default;
    User(int id, string username, string password, string role ="user");

    virtual ~User() = default;

    int id() const{return id_;}
    const string& username() const{return username_;}
    const string& password() const{return password_;}
    const string& role() const{return role_;}

    bool isAdmin() const{return role_ == "admin";}

protected:
    int id_ = 0;
    string username_;
    string password_;
    string role_ = "user";

    };
}
```

### `jolmerl_backend/src/models/User.cpp`

```cpp
#include "User.h"
#include<stdexcept>
#include<utility>

using namespace std;

namespace jolmerl{
    void requireText(const string& value, const char* field){
        if(value.find_first_not_of("\t\r\t") == value.npos){
            throw invalid_argument(string("User ") + field + " must not be empty");
        }
    }
    void require(bool valid, string message){
        if(!valid){
            throw invalid_argument(message);
        }
    }

    User::User(int id, string username, string password, string role):
        id_(id),
        username_(std::move(username)),
        password_(std::move(password)),
        role_(std::move(role)){
            require(id_>=0, "User ID must be 0 or more");
            requireText(username_, "username");
            requireText(password_, "password");
            require(role_ == "user" || role_ == "admin", "User role must be user or admin");
        }
}
```

### `jolmerl_backend/src/models/Admin.h`

```cpp
#pragma once
#include "User.h"
namespace jolmerl {
class Admin : public User {
public:
    bool isAdmin() const noexcept override { return true; }
    // TODO: define librarian operations; routes must check permissions server-side.
};
}
```

### `jolmerl_backend/src/ds/Library.h`

```cpp
#pragma once
<<<<<<< HEAD
// Doubly linked list of books; add/find/edit/remove.
// TODO: implement owned nodes with previous/next pointers, head/tail, cleanup,
// and safe empty/single-node operations. Do not substitute std::list.
namespace jolmerl { class Library; }
=======

#include "models/Book.h"

namespace jolmerl {

    class Library {
    private:
        struct Node {
            Book book;
            Node* prev;
            Node* next;

            Node(const Book& book, Node* previous, Node* following)
                : book(book), prev(previous), next(following) {
            }
        };

        Node* head;
        Node* tail;
        int size;

    public:
        Library() {
            head = nullptr;
            tail = nullptr;
            size = 0;
        }

        ~Library();

        bool addBook(const Book& book);
        const Book* findBook(int id) const;
        bool updateBook(
            int id,
            const string& title,
            const string& author,
            const string& category,
            const string& filePath,
            const string& fileType,
            int totalPages,
            int postedBy,
            int year,
            const string& description
        );
        void deleteBook(int id);
    };

}
>>>>>>> 71d6189 (book_library_sievthing)
```

### `jolmerl_backend/src/ds/Library.cpp`

```cpp
#include "Library.h"
<<<<<<< HEAD
// Custom doubly linked list implementation placeholder.
=======

using namespace std;

namespace jolmerl {

    // Destructor: delete all nodes
    Library::~Library(){
        Node* current = head;

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;

            delete temp;
        }

        head = nullptr;
        tail = nullptr;
    }


    // Add a book to the end of the list
    bool Library::addBook(const Book& book) {

        // Step 1: Check for duplicate Book ID
        Node* current = head;

        while (current != nullptr) {
            if (current->book.getID() == book.getID()) {
                return false;
            }
            current = current->next;
        }

        // Step 2: Create a new node
        Node* newNode = new Node(book, tail, nullptr);

        // Step 3: Check if the list is empty
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            // Step 4: Connect the old tail to the new node
            tail->next = newNode;
            // Step 5: Update the tail
            tail = newNode;
        }
        return true;
    }

    const Book* Library::findBook(int id) const{
        Node* current=head;
        if(head==nullptr){
            return nullptr;
        }
        while(current!=nullptr){
            if(current->book.getID()!=id){
                current=current->next;
            }else{
                return &current->book;
            }
        }return nullptr;
    }

    bool Library::updateBook(
        int id,
        const string& title,
        const string& author,
        const string& category,
        const string& filePath,
        const string& fileType,
        int totalPages,
        int postedBy,
        int year,
        const string& description)
    {
        Node* current = head;

        if(head==nullptr){
            return false;
        }

        while (current != nullptr) {
            if (current->book.getID() == id) {
                current->book.updateData(
                    title, author, category,
                    filePath, fileType, totalPages,
                    postedBy, year, description
                );
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void Library::deleteBook(int id){
        Node* current=head;

        if(size==1 && current->book.getID()==id){
            head=nullptr;
            tail=nullptr;
            size--;
            return;
        }
        if(head==nullptr){
            return;
        }

        if(current->book.getID()==id){
            head=head->next;
            head->prev=nullptr;
            delete current;
            size--;
            return;
        }
        while(current!=tail){
            if(current->book.getID()!=id){
                current->prev->next = current->next;
                current->next->prev = current->prev;
                delete current;
                size--;
                return;
            }
        }
        if(current->book.getID()==id){
            tail=tail->prev;
            tail->next=nullptr;
            delete current;
            size--;
            return;
        }
        return;
    }

}
>>>>>>> 71d6189 (book_library_sievthing)
```

### `jolmerl_backend/src/ds/History.h`

```cpp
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
    History(int value);

    //destructor
    ~History();
    //constructor

    void clearNodes();

    bool addOrUpdate(string BID, int Lpage);
    bool updatePage(string BID, int Lpage);
    bool removeBook(string BID);
    bool search(string BID);
};
}
```

### `jolmerl_backend/src/ds/History.cpp`

```cpp
#include "History.h"
// Custom doubly linked list implementation placeholder.
using namespace std;
namespace jolmerl {
Node::Node(string BID, int Lpage)
    :bookID(BID), lastPage(Lpage), prev(nullptr), next(nullptr) {}

History::History(int value)
    :size(value), head(nullptr), tail(nullptr), current(nullptr) {}

History::~History()
{
    clearNodes();
}

void History::clearNodes() //clear all node when we call destructor
{
    Node* node =head;

    while (node != nullptr) {
        node=node->next;
        delete head;
        head=node;
    }

    head = nullptr;
    tail = nullptr;
    current = nullptr;
}

bool History::addOrUpdate(string BID, int Lpage){

    //to check whether that book exist in this history or not
    Node *c=head;
    while(c!=tail){
        if(c->getbookid()!=BID){
            c=c->next;
        }else if(c->getbookid()==BID){
            c->lastPage=Lpage;
            current=c;
            return true;
        }
    }

    Node* mybook= new Node(BID,Lpage);
    if(size==0){
        head=tail=current=mybook;
        size++;
    }else if(size>0){
        mybook->next=head;
        head->prev=mybook;
        head=current=mybook;
        size++;
    }
    return true;
}

string Node::getbookid(){ //due to book id is in private class, so we need a function to get it back
    return bookID;
}

bool History::removeBook(string BID){
    if(head==nullptr){
            return false;
        }

        Node* cur=head;
        while(cur!=nullptr && cur->getbookid()!=BID){
            cur=cur->next;
        }

        if(cur==nullptr){
            return false;
        }

        if(cur==head){                  // removing the first node
            head=cur->next;
            if(head!=nullptr) head->prev=nullptr;
            else tail=nullptr;          // list became empty
        }else if(cur==tail){            // removing the last node
            tail=cur->prev;
            tail->next=nullptr;
        }else{                          // removing a middle node
            cur->prev->next=cur->next;
            cur->next->prev=cur->prev;
        }

        delete cur;
        return true;
    }

    bool History::search(string BID){

    }
}
```

### `jolmerl_backend/src/ds/Playlist.h`

```cpp
#pragma once
// Per-user doubly linked list; saved books and next/previous.
// TODO: implement owned nodes with previous/next pointers, head/tail, cleanup,
// and safe empty/single-node operations. Do not substitute std::list.
namespace jolmerl { class Playlist; }
```

### `jolmerl_backend/src/storage/FileManager.h`

```cpp
#pragma once
// TODO: load/save users, books, per-user history/playlist and reading positions;
// copy validated TXT/PDF files into data/books. Define delimiter escaping first.
namespace jolmerl { class FileManager; }
```

### `jolmerl_backend/src/utils/StringUtils.h`

```cpp
#pragma once
// TODO: define pipe-delimited parsing/escaping, including pipes and newlines.
```

### `jolmerl_backend/src/utils/Session.h`

```cpp
#pragma once
// TODO: opaque per-browser session tokens mapped to user IDs; logout invalidation.
// Never store a single global logged-in user shared by all browsers.
```

### `jolmerl_backend/src/main.cpp`

```cpp
#include <crow.h>

#include "routes/BookRoutes.h"

int main()
{
    crow::mustache::set_global_base(JOLMERL_FRONTEND_DIR "/templates");
    crow::SimpleApp app;
    registerBookRoutes(app);
    app.bindaddr("127.0.0.1").port(8080).run();
}
```

### `jolmerl_backend/src/routes/BookRoutes.h`

```cpp
#pragma once

#include <crow.h>

void registerBookRoutes(crow::SimpleApp& app);
```

### `jolmerl_backend/src/routes/BookRoutes.cpp`

```cpp
#include "BookRoutes.h"
#include "models/Book.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

namespace
{
using jolmerl::Book;

// Sample books shared by Discover and Details until Library is wired in.
// Arguments: id, title, author, category, filePath, fileType, totalPages,
// postedBy, year, description. The file paths and page counts are placeholders.
const vector<Book>& previewBooks()
{
    static const vector<Book> books{
        {1, "The Last Lighthouse", "Mara Reyes", "Adventure", "data/books/1.txt", "txt", 3, 0,
         2026, "A storm isolates a young keeper on a remote island."},
        {2, "Letters from a Small Town", "Eli Navarro", "Literary", "data/books/2.txt", "txt", 3, 0,
         2026, "A stack of old letters brings two neighbors together."},
        {4, "A Map of Small Things", "Nora Bell", "Travel", "data/books/4.pdf", "pdf", 3, 0,
         2026, "An illustrated guide to the overlooked details of a city."},
    };
    return books;
}

string lower(string value)
{
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return value;
}

string upper(string value)
{
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    return value;
}

string parameter(const crow::request& request, const char* name)
{
    const char* value = request.url_params.get(name);
    return value ? value : "";
}

crow::mustache::context previewContext()
{
    crow::json::wvalue::list navigation;
    navigation.emplace_back(crow::json::wvalue{
        {"label", "Discover"}, {"url", "/"}, {"icon", "discover"}, {"active", true}});

    crow::mustache::context context;
    context["catalog_preview"] = true;
    context["navigation"] = std::move(navigation);
    return context;
}

crow::json::wvalue bookView(const Book& book)
{
    const string id = to_string(book.id());
    crow::json::wvalue row;
    row["id"] = id;
    row["title"] = book.title();
    row["author"] = book.author();
    row["category"] = book.category();
    if (book.year() != 0)
        row["year"] = book.year();
    row["file_type"] = upper(book.fileType());
    row["description"] = book.description();
    row["detail_url"] = "/book/" + id;
    row["cover_url"] = "/static/img/demo/" + id + ".jpg";
    return row;
}

crow::response renderPage(const char* name, const crow::mustache::context& context, int status = 200)
{
    crow::response response(status, crow::mustache::load(name).render(context));
    response.set_header("Content-Type", "text/html; charset=utf-8");
    return response;
}

crow::mustache::context discoverContext(const crow::request& request)
{
    const string query = parameter(request, "q");
    const string category = parameter(request, "category");
    const string normalizedQuery = lower(query);
    set<string> categoryNames;
    crow::json::wvalue::list books;
    for (const auto& book : previewBooks())
    {
        categoryNames.insert(book.category());
        const auto searchable = lower(book.title() + " " + book.author());
        if ((!category.empty() && category != book.category()) ||
            searchable.find(normalizedQuery) == string::npos)
            continue;

        books.push_back(bookView(book));
    }

    crow::json::wvalue::list categories;
    for (const auto& name : categoryNames)
    {
        categories.emplace_back(crow::json::wvalue{{"name", name}, {"selected", name == category}});
    }

    auto context = previewContext();
    context["query"] = query;
    context["shelf_title"] = query.empty() && category.empty() ? "Recently Added" : "Search results";
    context["books"] = std::move(books);
    context["categories"] = std::move(categories);
    return context;
}
}

void registerBookRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/")([](const crow::request& request) {
        return renderPage("home.html", discoverContext(request));
    });

    CROW_ROUTE(app, "/book/<string>")([](const string& id) {
        const auto& books = previewBooks();
        const auto book = find_if(books.begin(), books.end(),
                                  [&id](const Book& candidate) {
                                      return to_string(candidate.id()) == id;
                                  });
        auto context = previewContext();
        if (book == books.end())
        {
            context["heading"] = "Book not found";
            context["detail"] = "This book is unavailable. Return to Discover to browse the catalog.";
            return renderPage("error.html", context, 404);
        }
        context["book"] = bookView(*book);
        return renderPage("book.html", context);
    });
}
```

### `jolmerl_backend/CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.18)
project(JolmerlBackend VERSION 0.1.0 LANGUAGES CXX)

# Writes build/compile_commands.json so the editor (clangd) sees the same settings as the build.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()
find_package(Threads REQUIRED)
FetchContent_Declare(crow
  URL https://codeload.github.com/CrowCpp/Crow/tar.gz/refs/tags/v1.2.1
  URL_HASH SHA256=552f2e447adf70ed4c667d6f82db53dfc70710b50431004ab1405f5b53f04c30
  SOURCE_SUBDIR jolmerl-headers-only)
FetchContent_Declare(asio
  URL https://codeload.github.com/chriskohlhoff/asio/tar.gz/refs/tags/asio-1-30-2
  URL_HASH SHA256=755bd7f85a4b269c67ae0ea254907c078d408cce8e1a352ad2ed664d233780e8
  SOURCE_SUBDIR jolmerl-headers-only)
FetchContent_MakeAvailable(crow asio)

add_executable(jolmerl_backend src/main.cpp src/routes/BookRoutes.cpp
  src/models/Book.cpp src/models/User.cpp src/models/Admin.cpp)
target_include_directories(jolmerl_backend PRIVATE src)
target_include_directories(jolmerl_backend SYSTEM PRIVATE
  "${crow_SOURCE_DIR}/include" "${asio_SOURCE_DIR}/asio/include")
target_compile_definitions(jolmerl_backend PRIVATE ASIO_STANDALONE
  "JOLMERL_FRONTEND_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/../jolmerl_frontend\""
  "CROW_STATIC_DIRECTORY=\"${CMAKE_CURRENT_SOURCE_DIR}/../jolmerl_frontend/static/\"")
target_link_libraries(jolmerl_backend PRIVATE Threads::Threads)
if(WIN32)
  target_compile_definitions(jolmerl_backend PRIVATE _WIN32_WINNT=0x0A00)
  target_link_libraries(jolmerl_backend PRIVATE ws2_32 mswsock)
endif()
target_compile_features(jolmerl_backend PRIVATE cxx_std_17)
set_target_properties(jolmerl_backend PROPERTIES CXX_EXTENSIONS OFF)
if(MSVC)
  target_compile_options(jolmerl_backend PRIVATE /W4 /permissive-)
else()
  target_compile_options(jolmerl_backend PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

### `jolmerl_backend/tests/test_book.cpp`

```cpp
// Simple console test for the Book class. It does not need Crow or the server.
#include <iostream>
#include <stdexcept>

#include "models/Book.h"

using namespace std;
using namespace jolmerl;

int main()
{
    // Test 1: create a good book and read its data.
    cout << "Test 1: good book" << endl;
    Book book(1, "My Book", "Dara", "Study", "data/books/1.txt", "txt", 3, 0);

    cout << "  id     : " << book.id() << endl;
    cout << "  title  : " << book.title() << endl;
    cout << "  author : " << book.author() << endl;
    cout << "  type   : " << book.fileType() << endl;
    cout << "  pages  : " << book.totalPages() << endl;

    // Test 2: an empty title must be rejected.
    cout << "Test 2: empty title" << endl;
    try {
        Book bad(2, "", "Dara", "Study", "data/books/2.txt", "txt", 3, 0);
        cout << "  FAIL: the book was created" << endl;
    } catch (const invalid_argument& error) {
        cout << "  PASS: " << error.what() << endl;
    }

    // Test 3: only txt and pdf are allowed.
    cout << "Test 3: wrong file type" << endl;
    try {
        Book bad(3, "Other Book", "Dara", "Study", "data/books/3.doc", "doc", 3, 0);
        cout << "  FAIL: the book was created" << endl;
    } catch (const invalid_argument& error) {
        cout << "  PASS: " << error.what() << endl;
    }

    return 0;
}
```

### `jolmerl_frontend/templates/partials/header.html`

```html
<a class="skip" href="#main">Skip to content</a>
<aside class="sidebar">
  <header class="sidebar-header">
    <a class="brand" href="/"><span aria-hidden="true">❖</span> JolMerl</a>
    <button class="menu-toggle" type="button" aria-controls="site-navigation" aria-expanded="false" hidden>Menu</button>
  </header>
  <div class="sidebar-links" id="site-navigation">
  <nav aria-label="Main navigation">
    {{#navigation}}
    <a href="{{url}}" {{#active}}aria-current="page"{{/active}}><span class="nav-icon" aria-hidden="true"><svg viewBox="0 0 24 24"><use href="/static/img/icons.svg#{{icon}}"></use></svg></span>{{label}}</a>
    {{/navigation}}
  </nav>
  {{^catalog_preview}}<nav class="secondary-nav" aria-label="Account">
    {{#user}}<form action="/logout" method="post"><input type="hidden" name="csrf_token" value="{{csrf_token}}"><button><span class="nav-icon" aria-hidden="true"><svg viewBox="0 0 24 24"><use href="/static/img/icons.svg#logout"></use></svg></span>Log out</button></form>{{/user}}
    {{^user}}<a href="/login"><span class="nav-icon" aria-hidden="true"><svg viewBox="0 0 24 24"><use href="/static/img/icons.svg#logout"></use></svg></span>Sign in</a>{{/user}}
  </nav>{{/catalog_preview}}
  </div>
</aside>
```

### `jolmerl_frontend/templates/partials/footer.html`

```html
<footer class="site-footer">E-Library · C++ term project</footer>
```

### `jolmerl_frontend/templates/partials/feedback.html`

```html
{{#message}}<p class="feedback" role="status">{{message}}</p>{{/message}}
{{#error}}<p class="feedback error" role="alert">{{error}}</p>{{/error}}
```

### `jolmerl_frontend/templates/partials/card.html`

```html
<article class="book-card">
  <a href="{{detail_url}}" aria-label="{{title}}">{{>partials/cover.html}}<strong>{{title}}</strong></a>
  <span class="author" title="{{author}}">{{author}}</span>
</article>
```

### `jolmerl_frontend/templates/partials/cover.html`

```html
<span class="cover">{{#cover_url}}<img src="{{cover_url}}" alt="" loading="lazy" onerror="this.hidden=true">{{/cover_url}}<span class="cover-fallback" aria-hidden="true">{{title}}</span></span>
```

### `jolmerl_frontend/templates/partials/reader_controls.html`

```html
<nav class="reader-controls" aria-label="Page navigation">
  {{#prev_page_url}}<a class="button" href="{{prev_page_url}}">← Previous page</a>{{/prev_page_url}}{{^prev_page_url}}<span></span>{{/prev_page_url}}
  <span>Page {{page}} of {{total_pages}}</span>
  {{#next_page_url}}<a class="button" href="{{next_page_url}}">Next page →</a>{{/next_page_url}}{{^next_page_url}}<span></span>{{/next_page_url}}
</nav>
{{#has_book_navigation}}<nav class="actions related" aria-label="Book navigation">
{{#prev_book_url}}<a href="{{prev_book_url}}">← Previous book</a>{{/prev_book_url}}
{{#next_book_url}}<a href="{{next_book_url}}">Next book →</a>{{/next_book_url}}
</nav>{{/has_book_navigation}}
```

### `jolmerl_frontend/static/js/ui.js`

```javascript
document.addEventListener('submit', (event) => {
  const message = event.target.dataset.confirm;
  if (message && !window.confirm(message)) event.preventDefault();
});

const menuToggle = document.querySelector('.menu-toggle');

if (menuToggle && CSS.supports('selector(:has(*))')) {
  menuToggle.hidden = false;
  menuToggle.addEventListener('click', () => {
    const isOpen = menuToggle.getAttribute('aria-expanded') === 'true';
    menuToggle.setAttribute('aria-expanded', String(!isOpen));
  });
  menuToggle.closest('.sidebar').addEventListener('keydown', (event) => {
    if (event.key !== 'Escape' || menuToggle.getAttribute('aria-expanded') !== 'true' || !menuToggle.getClientRects().length) return;

    menuToggle.setAttribute('aria-expanded', 'false');
    menuToggle.focus();
  });
}
```

### `jolmerl_frontend/static/js/pdf-progress.js`

```javascript
// Optional PDF progress integration point.
// A native PDF iframe does not provide a reliable page-change API to this script.
// Connect a controllable viewer or explicit page controls before implementing autosave.
```

Files not shown:

- `Admin.cpp`, `Playlist.cpp`, `FileManager.cpp`: only include their own header and a placeholder comment.
- `AuthRoutes`, `ReaderRoutes`, `HistoryRoutes`, `PlaylistRoutes`, `AdminRoutes` (`.h` and `.cpp`): comments only, no functions yet.
- `test_library.cpp`, `test_history.cpp`, `test_playlist.cpp`: TODO comments only, no `main()`.
- Page templates, CSS, mockups and frontend documents are shown in **section 15**.

## 8. Features, functions and work order

Names marked `*` are suggestions. The others come from the project proposal or task cards. If a task card uses a different name, use the card's name.

| Step | Owner | Functions | Needs | Done when |
|---|---|---|---|---|
| 1 | Liem | `Book` constructor and getters | - | already done |
| 2 | Liem | `Library`: `addBook`, `findBook`, `updateBook`, `deleteBook`, destructor, `searchBooks`*, `filterByCategory`* | 1 | console test passes with 0, 1 and many books |
| 3 | Meas | `StringUtils`: `split`*, `escape`*. `FileManager`: `loadBooks`*, `saveBooks`* | 2 | books remain after restart |
| 4 | Layheang | connect `Library` to `registerBookRoutes` | 3 | pages show books from `books.txt` |
| 5 | Meas | `User`, `Admin`: `registerUser`*, `verifyPassword`*, `isAdmin`. `loadUsers`*, `saveUsers`* | - | account remains after restart, only a hash is saved |
| 6 | Meas, Layheang | `createSession`*, `findUser`*, `destroySession`*, `registerAuthRoutes`* | 5 | login and logout work |
| 7 | Liem, Meas, Layheang | `uploadBook`, `editBook`, `deleteBook`, `copyBookFile`*, `registerAdminRoutes`* | 4, 6 | admin adds a book, normal user is blocked |
| 8 | An (Meas saves) | `History`: `addOrUpdate`, `updatePage`, `getSavedPage`*, `remove`, `clear`. `loadHistory`*, `saveHistory`* | saving needs 3 | saved pages remain after restart |
| 9 | Layheang, Liem, Meas | `pageCount`*, `getPage`*, `readContent`*, `registerReaderRoutes`*, `registerHistoryRoutes`* | 7, 8 | user reads page by page and resumes |
| 10 | An, Layheang, Meas | `History`: `previousBook`, `nextBook`. `Playlist`: `addBook`, `removeBook`, `previous`, `next`. `loadPlaylist`*, `savePlaylist`*, `registerPlaylistRoutes`* | 9 | back, forward and playlist work after restart |
| 11 | everyone | `createStory`, write a book, import a custom book | 1-10 | extras |

On 30 November 2026 the 20 and 27 November dates had passed. Dates from the proposal (2026): Check 1 on 20 Nov, Check 2 on 27 Nov (admin adds a book, user reads it), Check 3 on 4 Dec (previous/next, resume, playlist), Final on 12 Dec.

## 9. Data model

| Data | Fields | File | In memory |
|---|---|---|---|
| User | id, username (unique), passwordHash, role (user or admin) | `data/users.txt` | `User`, `Admin` |
| Book | id, title, author, category, filePath, fileType (txt or pdf), totalPages, postedBy (0 = built-in), year (0 = unknown), description | `data/books.txt` | `Library` DLL |
| History entry | bookId, lastPage; userId comes from the file name | `data/history/<userId>.txt` | `History` DLL |
| Playlist entry | bookId; userId comes from the file name | `data/playlist/<userId>.txt` | `Playlist` DLL |

Book content files (`.txt`, `.pdf`) go in `data/books/`. They must not be served as public files. File line order is list order. (Target design; the current code differs, see section 6.) A book appears at most once in a user's history and playlist. Deleting a book also removes it from every history and playlist. `Admin` is a user with the admin role.

**Not decided yet:** the exact line format in the `.txt` files (planned: fields separated by `|`, with escaping), final function signatures, duplicate-ID behavior in `Library` (suggestion: `addBook` returns `false` and changes nothing), the TXT page-size rule, and password hashing and session details.

## 10. Website routes and page data

This is the contract between the C++ routes and the HTML templates.

The production screens are in `templates/` and use Crow Mustache. Point Crow's template root to that directory and serve `static/` at `/static/`. Partial names include the path and extension, for example `{{>partials/header.html}}`. Render template values with escaped Mustache tags.

The Python mock server and Crow use these same templates. Crow has code for only Discover and book details, with fixture books, and it does not compile now (section 6). The remaining rows below are the proposed shared contract for backend integration. Keep identity, permissions, and book files in the server layer. Only public frontend assets belong in `static/`.

### Shared view model

Every rendered page expects `navigation` (array of `label`, `url`, `icon`, and `active`), `user` (truthy when signed in), and `csrf_token`. Use icon keys `discover`, `playlist`, `history`, `write`, and `admin`. Show the admin item only to admins and enforce the role in the route handlers. Include `message` or `error` as plain text when applicable. Set `is_demo` only in the local preview.

The fixture-backed Crow preview sets `catalog_preview` to hide account and book actions while their Crow routes are pending. Leave this flag unset when those actions are available.

A book row contains `id`, `title`, `author`, `category`, `year`, `file_type`, `description`, optional `cover_url`, `detail_url`, and `read_url`. Include `saved_page` when there is a resume point, `total_pages` for the history list, and `in_playlist` for book details. Validate asset URLs and generate links server-side. Page numbers start at 1.

### Page routes

| GET route | Template | Additional view model |
| --- | --- | --- |
| `/` | `home.html` | `query`, `shelf_title`, `categories` (items with `name` and `selected`), `books`, `more_books`, `has_more`. Query parameters are `q` and `category`. |
| `/book/:id` | `book.html` | `book` |
| `/reader/:id` | `reader.html` or `reader_pdf.html` | `book`, `content` (TXT) or `pdf_url` (PDF), `page`, `total_pages`, optional `prev_page_url`, `next_page_url`, `prev_book_url`, `next_book_url`, and `has_book_navigation`. Optional query parameters are `page` and `source` (`playlist` or `history`). |
| `/reader/:id/pdf` | PDF response | Authenticated file delivery as `application/pdf`. |
| `/playlist` | `playlist.html` | `playlist` (ordered book rows with reader links carrying `source=playlist`) |
| `/history` | `history.html` | `history` (book rows with reader links carrying `source=history`), `has_history` |
| `/login` | `login.html` | `username` when redisplaying input |
| `/register` | `register.html` | `name`, `username` when redisplaying input |
| `/write-book` | `write_book.html` | `story` with `title`, `category`, and `content`. Supply an empty story context for a new draft. |
| `/custom-book` | `custom_book.html` | `title`, `author`, `category` when redisplaying input |
| `/admin` | `admin/dashboard.html` | `books` |
| `/admin/books/new`, `/admin/books/:id/edit` | `admin/book_form.html` | `book` (empty fields for create), `heading`, `form_action`, `file_label`, `require_file` |
| `/admin/stories` | `admin/stories.html` | `stories` (book rows) |
| Error response | `error.html` | `heading`, `detail` |

### Form routes

All POST forms send `csrf_token`. On successful writes, redirect with HTTP 303. On validation failure, render the form with the submitted non-secret values and an error message. Authenticate reader, playlist, history, writing, and import operations. Require an admin session for all admin pages and actions.

| POST route | Form fields |
| --- | --- |
| `/login` | `username`, `password` |
| `/register` | `name`, `username`, `password` |
| `/logout` | CSRF token only |
| `/playlist/add`, `/playlist/remove`, `/history/remove` | `book_id` |
| `/history/clear` | CSRF token only |
| `/write-book` | `title`, `category`, `content`, `intent` (`draft` or `publish`) |
| `/custom-book` | Multipart `title`, `author`, `category`, `file` (TXT/PDF) |
| `/admin/books/new`, `/admin/books/:id/edit` | Multipart `title`, `author`, `category`, `year`, `description`, `file` (optional on edit) |
| `/admin/books/:id/delete` | CSRF token only |

Save the requested page when rendering the reader. The PDF screen updates progress through JolMerl's Previous/Next controls. A native PDF viewer does not expose its internal scroll position to the app.

### Team integration decisions

| Owner | Confirm before wiring their routes |
| --- | --- |
| Layheang | Keep the paths and methods in this document as the HTTP interface. Map core results to view models and form errors. Verify each route against the shared templates. |
| Liem | Confirm the `Book`/Library API for title and author search, category filters, catalog order, stable book IDs, and metadata returned for details. |
| An | Confirm History and Playlist APIs for saved pages, ordered traversal, removal, and clearing. Agree how the reader chooses the previous and next book for each `source`. |
| Meas | Confirm user verification, session issue/lookup/revocation, the session cookie policy, CSRF token lifecycle, and FileManager APIs for authenticated TXT/PDF access and persistence failures. |

The mock server is the reference for visible form behavior. For the Crow implementation, use an opaque browser session, return HTTP 403 on authenticated role denial, and return HTTP 404 for a missing book. Confirm production cookie settings and the internal error mapping with the respective module owners.

## 11. Build and test commands (Windows PowerShell, from the `jolmerl` folder)

Configure the backend once, then build:

```powershell
cmake -S jolmerl_backend -B jolmerl_backend/build -G Ninja "-DCMAKE_TLS_CAINFO=C:/Program Files/Git/usr/ssl/certs/ca-bundle.crt"
```

```powershell
cmake --build jolmerl_backend/build
```

Run the server with `.\jolmerl_backend\build\jolmerl_backend.exe`, then open http://127.0.0.1:8080/.

A new `.cpp` file used by the server must be added to `add_executable` in `CMakeLists.txt` (Meas's file).

A console test is a small program with its own `main()` that uses `cout`, like `test_book.cpp` in section 7. Compile and run it in one line, and list every `.cpp` file it needs. For Library:

```powershell
g++ -std=c++17 -Wall -Wextra -I jolmerl_backend/src jolmerl_backend/tests/test_library.cpp jolmerl_backend/src/ds/Library.cpp jolmerl_backend/src/models/Book.cpp -o jolmerl_backend/build/test_library.exe; if ($?) { .\jolmerl_backend\build\test_library.exe }
```

The `jolmerl_backend/build` folder must exist. For other tests, change the file names.

## 12. Git

Do not work directly on `main`. Create your own branch from the newest `main`, commit your files, push, and open a pull request.

## 13. Required answer format

Use this format when your answer contains code. If the student asks for something else, such as a question, an explanation or a review, answer in the way that fits their request. When you write code, answer in this order:

1. **My understanding** (2-4 short lines): the task, the owner, and the files you will change.
2. **Code**, one block per file. Put the **full file path as a heading** directly above each block. Give the **complete file** so the student can replace everything in it. No `...` and no "rest stays the same". **Exception for large files** (more than about 200 lines, or very long lines such as `mockups/index.html`): give exact edits instead. For each edit, show a **Find** block copied exactly from the file and a **Replace with** block. Order: `.h`, then `.cpp`, then the test file.
3. **Explanation**: a short table of each new function and what it does, in simple words.
4. **How to test**: the one-line command and the expected output. When there is a list, test the empty, one-item and many-item cases.
5. **Ask the file owner**: changes needed in other people's files, with the exact lines. Write "None" if there are none.
6. **Confirm with the team**: every decision you made yourself.

Example of the code part (it shows only the layout; in a real answer, write the complete code):

### `jolmerl_backend/src/ds/Library.h`

```cpp
#pragma once

#include "models/Book.h"

using namespace std;

namespace jolmerl {

class Library {
    // complete class here
};

}
```

### `jolmerl_backend/src/ds/Library.cpp`

```cpp
#include "Library.h"

namespace jolmerl {
    // complete function bodies here
}
```

---

## 14. Layheang's task cards

Layheang owns the frontend, `src/routes/` and `src/main.cpp`. `CMakeLists.txt` belongs to Meas (section 3). R4 lists it, so give Meas's file changes under "Ask the file owner".

Status is copied from the Notion board on 30 November 2026. It may be behind. "Waits for" was worked out from the card notes; the board does not store it. In Dependencies, "your task" means Layheang's task.

| ID | Task | Due | Status | Waits for |
|---|---|---|---|---|
| R1 | Apply Poppins to frontend mockups | 13 Nov | Completed | nothing |
| R2 | Review user/admin flows for DLL-based JolMerl | 13 Nov | In progress | nothing |
| R3 | Agree template variables and form/route contract | 20 Nov | To do | R2; answers from Liem, An and Meas |
| R4 | Connect frontend to C++ with Crow routes and rendering | 20 Nov | To do | R3; Meas: clean build |
| R5 | Build shared Mustache shell and admin dashboard | 20 Nov | To do | R4; Meas: admin permission check |
| R6 | Build home/catalog and book-detail templates | 20 Nov | To do | R4; Liem: findBook; Meas: catalog loading |
| R7 | Build login and registration templates | 20 Nov | To do | R4; Meas: registration, login, sessions |
| R8 | Build admin book form and connect reader/admin pages | 27 Nov | To do | R5, R9; Liem: upload and book CRUD; Meas: file saving |
| R9 | Build TXT/PDF reader templates and reading routes | 27 Nov | To do | R3, R4; Meas: sessions; Liem: findBook, upload; An: saved page |
| R10 | Build history and playlist templates | 4 Dec | To do | R9; An: History and Playlist functions; Meas: saving them |


R2 and R3 need no C++ code. Their results are review findings or contract text, plus changes to the files the card lists. When the student asks for code for R2 or R3, write the HTML or Markdown changes to those files, using section 15.

### R1. Apply Poppins to frontend mockups

Due 13 Nov · Completed · Waits for: nothing

#### Task

Keep Poppins as the selected font in the JolMerl mockups. This card covers the font choice and mockups only.

- Use Poppins for interface text and book titles in the three mockup files.
- Leave production CSS to the shared-shell task.

#### Files

- `jolmerl_frontend/mockups/index.html`
- `jolmerl_frontend/mockups/flows.html`
- `jolmerl_frontend/mockups/fonts.html`

#### Done when

The mockups use Poppins. This scope does not mean the production pages are finished.

### R2. Review user/admin flows for DLL-based JolMerl

Due 13 Nov · In progress · Waits for: nothing

#### Task

Check each user and admin flow, then fix the mockups and write down what is missing.

- User: browse, search, book details, register, log in, log out, read TXT/PDF, resume a page.
- History: delete one, clear all, previous and next book. Playlist: add, remove, previous and next book.
- Admin: dashboard, add, edit and delete a book.
- Extras: custom book, write and post a book, admin stories.
- Check empty, error, sign-in-required, 403 and 404 states.
- Remove the old borrowing and loan screens.

#### Files

- `jolmerl_frontend/mockups/flows.html`
- `jolmerl_frontend/mockups/index.html`
- `jolmerl_frontend/TEMPLATE_VARIABLES.md`

#### Done when

Every flow above is shown with no borrowing steps, and each review finding and missing screen is written down. Team approval is recorded only if the team gives it.

#### Dependencies

Compare with `doc/WEBSITE_WORKFLOW.md` and the Python demo (`jolmerl_frontend/mockups/demo_server.py`).

### R3. Agree template variables and form/route contract

Due 20 Nov · To do · Waits for: R2; answers from Liem, An and Meas

#### Task

Lead the team to agree how Crow routes, templates and core C++ functions connect. `TEMPLATE_VARIABLES.md` holds the proposal.

- Page routes: URL, template and the variables each page gets.
- Form routes: field names, CSRF token, and a 303 redirect after a successful save.
- Book row fields, list fields and partial paths.
- Errors: invalid input shows the form again; wrong role is 403; missing book is 404.
- Per-browser sessions and logout.
- Function names and return values from Liem (Book, Library, including the getter names), An (History, Playlist) and Meas (User, Session, FileManager).

#### Files

- `jolmerl_frontend/TEMPLATE_VARIABLES.md`
- `jolmerl_backend/README.md`

#### Done when

Each owner has confirmed their function names, inputs and results, the two files show the agreed version, and open decisions are listed.

#### Dependencies

Needs answers from Liem, An and Meas. Agreeing a signature does not mean the function is finished.

### R4. Connect frontend to C++ with Crow routes and rendering

Due 20 Nov · To do · Waits for: R3; Meas: clean build

#### Task

Run one Crow server that connects the HTML pages to the team's C++ functions.

- In `main.cpp`, set the template folder and serve `static/` at `/static/`.
- Load saved data at startup with Meas's FileManager functions.
- Give each route file a register function and call it from `main.cpp`.
- Keep handlers thin: read the request, check access, call core code, render the template.
- Do not serve `data/books/` as public files.
- Ask Meas for any build-setting change that is outside your Crow setup.

#### Files

- `jolmerl_backend/src/main.cpp`
- `jolmerl_backend/src/routes/` (Auth, Book, Reader, History, Playlist and Admin route files)
- `jolmerl_backend/CMakeLists.txt` (coordinate with Meas)

#### Done when

A clean build starts the server, pages and static files load, every route file is registered, and book files cannot be opened by a public static URL.

#### Dependencies

Needs the clean build and the agreed route contract. Startup loading needs Meas's FileManager functions.

### R5. Build shared Mustache shell and admin dashboard

Due 20 Nov · To do · Waits for: R4; Meas: admin permission check

#### Task

Build the layout that pages share, and the admin's main page.

- Header and navigation: Discover, Playlist, Reading History, Write a Book, and Admin for admins only.
- Mark the active page and show Sign in or Log out.
- Footer partial, plus Poppins styles that work on narrow screens and with a keyboard.
- `/admin`: table of books with Add, Edit and Delete actions and an empty state.
- Check the admin role in the route, not only by hiding the link. Visitors go to login; normal users get 403.

#### Files

- `jolmerl_frontend/templates/partials/header.html`
- `jolmerl_frontend/templates/partials/footer.html`
- `jolmerl_frontend/templates/admin/dashboard.html`
- `jolmerl_frontend/static/css/base.css`
- `jolmerl_frontend/static/css/components.css`
- `jolmerl_frontend/static/css/pages.css`
- `jolmerl_backend/src/routes/AdminRoutes.h`
- `jolmerl_backend/src/routes/AdminRoutes.cpp`

#### Done when

Pages share the same layout, the admin sees the dashboard with the catalog, and a normal user cannot open it.

#### Dependencies

Needs the Crow connection task, Meas's admin permission check and sessions, and the book list from Library.

### R6. Build home/catalog and book-detail templates

Due 20 Nov · To do · Waits for: R4; Liem: findBook; Meas: catalog loading

#### Task

Show the real book catalog and one book's details.

- `/`: book cards, search by title or author (`q`), category filter (`category`) and an empty-result message.
- `/book/:id`: title, author, category, year, file type, description and cover.
- Show a 404 error page for a missing book.
- Replace the sample books in `BookRoutes.cpp` with data from Library.
- Add the Read and Add to playlist actions. The playlist action works after Playlist is ready.

#### Files

- `jolmerl_frontend/templates/home.html`
- `jolmerl_frontend/templates/book.html`
- `jolmerl_backend/src/routes/BookRoutes.h`
- `jolmerl_backend/src/routes/BookRoutes.cpp`
- `jolmerl_frontend/static/css/pages.css`

#### Done when

Both pages show books loaded through Library, search and category filter work, and an empty result and a missing book are handled.

#### Dependencies

Needs Liem's Library functions and Meas's catalog loading. `BookRoutes.cpp` must use the same getter names as `Book`.

### R7. Build login and registration templates

Due 20 Nov · To do · Waits for: R4; Meas: registration, login, sessions

#### Task

Build the sign-in and register pages and connect them to Meas's account functions.

- `/login`: `username` and `password`. `/register`: `name`, `username` and `password`. Both send the CSRF token.
- On an error, show the form again with a message. Keep the typed name and username, never the password.
- On success, create the session and redirect with 303 to the requested page; otherwise admin to `/admin` and user to `/`.
- `POST /logout` ends the session and returns to Discover.

#### Files

- `jolmerl_frontend/templates/login.html`
- `jolmerl_frontend/templates/register.html`
- `jolmerl_frontend/static/css/components.css`
- `jolmerl_backend/src/routes/AuthRoutes.h`
- `jolmerl_backend/src/routes/AuthRoutes.cpp`

#### Done when

A new account can register, log in and log out in the browser; wrong or duplicate input shows an error; user and admin reach the correct page.

#### Dependencies

Needs Meas's registration, login check and sessions.

### R8. Build admin book form and connect reader/admin pages

Due 27 Nov · To do · Waits for: R5, R9; Liem: upload and book CRUD; Meas: file saving

#### Task

Build the add and edit book form and connect the admin actions.

- `/admin/books/new` and `/admin/books/:id/edit`: `title`, `author`, `category`, `year`, `description` and `file`.
- The TXT/PDF file is required for a new book and optional on edit.
- Delete with `POST /admin/books/:id/delete` after a confirmation.
- Show success, validation and permission messages. Check the CSRF token and admin role on every action.
- Read the multipart request in Crow, then pass the data to the core functions.

#### Files

- `jolmerl_frontend/templates/admin/book_form.html`
- `jolmerl_frontend/templates/admin/dashboard.html`
- `jolmerl_backend/src/routes/AdminRoutes.h`
- `jolmerl_backend/src/routes/AdminRoutes.cpp`
- `jolmerl_frontend/static/css/pages.css`

#### Done when

An admin can add, edit and delete a book, the change stays after a restart, invalid input shows an error, a normal user is blocked, and a user can read the added book page by page.

#### Dependencies

Needs the shared dashboard, Liem's upload and book CRUD, Meas's file saving and permission check, and your reader task.

### R9. Build TXT/PDF reader templates and reading routes

Due 27 Nov · To do · Waits for: R3, R4; Meas: sessions; Liem: findBook, upload; An: saved page

#### Task

Let a signed-in user read TXT and PDF books.

- `/reader/:id?page=N`: use the requested page; without one, use the saved page or page 1. Keep it between 1 and the last page.
- TXT: show the page text with Previous and Next. Pagination comes from the C++ core.
- PDF: show it in an iframe through `/reader/:id/pdf`, sent as `application/pdf` to signed-in users only.
- Save the requested page to History.
- Send visitors to login and show 404 for a missing book.

#### Files

- `jolmerl_frontend/templates/reader.html`
- `jolmerl_frontend/templates/reader_pdf.html`
- `jolmerl_backend/src/routes/ReaderRoutes.h`
- `jolmerl_backend/src/routes/ReaderRoutes.cpp`
- `jolmerl_frontend/static/js/pdf-progress.js` (optional)

#### Done when

A user reads a TXT book page by page and opens a PDF, the page resumes when reopened, out-of-range pages are handled, and a visitor cannot get the PDF.

#### Dependencies

Needs sessions and safe file reading (Meas), findBook and TXT paging (Liem), and saved-page functions (An).

### R10. Build history and playlist templates

Due 4 Dec · To do · Waits for: R9; An: History and Playlist functions; Meas: saving them

#### Task

Build the Reading History and Playlist pages and their actions.

- `/history`: title, author, saved page, total pages and Resume. Add `POST /history/remove` and `POST /history/clear`.
- `/playlist`: books in order with Read. Add `POST /playlist/add` and `POST /playlist/remove`.
- Reader links carry `source=history` or `source=playlist`, so Previous and Next book follow that list.
- Require sign-in, check the CSRF token and redirect with 303 after a change.
- Show a message when a list is empty.

#### Files

- `jolmerl_frontend/templates/history.html`
- `jolmerl_frontend/templates/playlist.html`
- `jolmerl_backend/src/routes/HistoryRoutes.h`
- `jolmerl_backend/src/routes/HistoryRoutes.cpp`
- `jolmerl_backend/src/routes/PlaylistRoutes.h`
- `jolmerl_backend/src/routes/PlaylistRoutes.cpp`
- `jolmerl_backend/src/routes/ReaderRoutes.h`
- `jolmerl_backend/src/routes/ReaderRoutes.cpp`

#### Done when

Add, remove, clear, resume, and previous and next book work in the browser, empty lists show correctly, and changes stay after a restart.

#### Dependencies

Needs your reader task, An's History and Playlist functions, and Meas's history and playlist saving.

---

## 15. Frontend files and reference documents

Exact copies from 30 November 2026. You have these files. Partials are in section 7. Not included: the Python demo (`demo_server.py`, `demo_data.py`), images and the icon file.

### `jolmerl_frontend/TEMPLATE_VARIABLES.md`

````markdown
# JolMerl frontend contract

The production screens are in `templates/` and use Crow Mustache. Point Crow's template root to that directory and serve `static/` at `/static/`. Partial names include the path and extension, for example `{{>partials/header.html}}`. Render template values with escaped Mustache tags.

The Python mock server and Crow use these same templates. Crow currently implements Discover and book details with fixture books. The remaining rows below are the proposed shared contract for backend integration. Keep identity, permissions, and book files in the server layer. Only public frontend assets belong in `static/`.

## Shared view model

Every rendered page expects `navigation` (array of `label`, `url`, `icon`, and `active`), `user` (truthy when signed in), and `csrf_token`. Use icon keys `discover`, `playlist`, `history`, `write`, and `admin`. Show the admin item only to admins and enforce the role in the route handlers. Include `message` or `error` as plain text when applicable. Set `is_demo` only in the local preview.

The fixture-backed Crow preview sets `catalog_preview` to hide account and book actions while their Crow routes are pending. Leave this flag unset when those actions are available.

A book row contains `id`, `title`, `author`, `category`, `year`, `file_type`, `description`, optional `cover_url`, `detail_url`, and `read_url`. Include `saved_page` when there is a resume point, `total_pages` for the history list, and `in_playlist` for book details. Validate asset URLs and generate links server-side. Page numbers start at 1.

## Page routes

| GET route | Template | Additional view model |
| --- | --- | --- |
| `/` | `home.html` | `query`, `shelf_title`, `categories` (items with `name` and `selected`), `books`, `more_books`, `has_more`. Query parameters are `q` and `category`. |
| `/book/:id` | `book.html` | `book` |
| `/reader/:id` | `reader.html` or `reader_pdf.html` | `book`, `content` (TXT) or `pdf_url` (PDF), `page`, `total_pages`, optional `prev_page_url`, `next_page_url`, `prev_book_url`, `next_book_url`, and `has_book_navigation`. Optional query parameters are `page` and `source` (`playlist` or `history`). |
| `/reader/:id/pdf` | PDF response | Authenticated file delivery as `application/pdf`. |
| `/playlist` | `playlist.html` | `playlist` (ordered book rows with reader links carrying `source=playlist`) |
| `/history` | `history.html` | `history` (book rows with reader links carrying `source=history`), `has_history` |
| `/login` | `login.html` | `username` when redisplaying input |
| `/register` | `register.html` | `name`, `username` when redisplaying input |
| `/write-book` | `write_book.html` | `story` with `title`, `category`, and `content`. Supply an empty story context for a new draft. |
| `/custom-book` | `custom_book.html` | `title`, `author`, `category` when redisplaying input |
| `/admin` | `admin/dashboard.html` | `books` |
| `/admin/books/new`, `/admin/books/:id/edit` | `admin/book_form.html` | `book` (empty fields for create), `heading`, `form_action`, `file_label`, `require_file` |
| `/admin/stories` | `admin/stories.html` | `stories` (book rows) |
| Error response | `error.html` | `heading`, `detail` |

## Form routes

All POST forms send `csrf_token`. On successful writes, redirect with HTTP 303. On validation failure, render the form with the submitted non-secret values and an error message. Authenticate reader, playlist, history, writing, and import operations. Require an admin session for all admin pages and actions.

| POST route | Form fields |
| --- | --- |
| `/login` | `username`, `password` |
| `/register` | `name`, `username`, `password` |
| `/logout` | CSRF token only |
| `/playlist/add`, `/playlist/remove`, `/history/remove` | `book_id` |
| `/history/clear` | CSRF token only |
| `/write-book` | `title`, `category`, `content`, `intent` (`draft` or `publish`) |
| `/custom-book` | Multipart `title`, `author`, `category`, `file` (TXT/PDF) |
| `/admin/books/new`, `/admin/books/:id/edit` | Multipart `title`, `author`, `category`, `year`, `description`, `file` (optional on edit) |
| `/admin/books/:id/delete` | CSRF token only |

Save the requested page when rendering the reader. The PDF screen updates progress through JolMerl's Previous/Next controls. A native PDF viewer does not expose its internal scroll position to the app.

## Team integration decisions

| Owner | Confirm before wiring their routes |
| --- | --- |
| Layheang | Keep the paths and methods in this document as the HTTP interface. Map core results to view models and form errors. Verify each route against the shared templates. |
| Liem | Confirm the `Book`/Library API for title and author search, category filters, catalog order, stable book IDs, and metadata returned for details. |
| An | Confirm History and Playlist APIs for saved pages, ordered traversal, removal, and clearing. Agree how the reader chooses the previous and next book for each `source`. |
| Meas | Confirm user verification, session issue/lookup/revocation, the session cookie policy, CSRF token lifecycle, and FileManager APIs for authenticated TXT/PDF access and persistence failures. |

The mock server is the reference for visible form behavior. For the Crow implementation, use an opaque browser session, return HTTP 403 on authenticated role denial, and return HTTP 404 for a missing book. Confirm production cookie settings and the internal error mapping with the respective module owners.
````

### `jolmerl_frontend/DESIGN_RULES.md`

````markdown
# JolMerl design rules

Use a compact, cover-first catalog and a white icon sidebar. The catalog screenshot guides book density and typography. The BookBase screenshot guides sidebar grouping and the cobalt active state. Use JolMerl's own wordmark, icons, and navigation labels.

## Color

| Role | Hex |
| --- | --- |
| Catalog background | `#F8F9FB` |
| Sidebar and panels | `#FFFFFF` |
| Titles, headings, and active navigation text | `#111827` |
| Author names and inactive navigation text | `#566171` |
| Dividers and inactive icon tiles | `#E9EDF3` |
| Active icon tile, primary actions, and focus outline | `#005DEB` |
| Text and icons on cobalt | `#FFFFFF` |

Reserve cobalt for selection, focus, and primary actions such as **Read**. Let the covers supply the catalog's color. Put rule values in CSS custom properties in `static/css/base.css` as screens adopt this design.

## Typography

Use Lato for the catalog and Poppins for the sidebar. Sizes below are in pixels.

| Element | Family | Size / line height | Weight |
| --- | --- | --- | --- |
| JolMerl wordmark | Poppins | 22 / 28 | 700 |
| Sidebar label | Poppins | 13 / 20 | 400 inactive, 600 active |
| Catalog section heading | Lato | 16 / 22 | 400 |
| Book title | Lato | 12 / 16 | 700 |
| Author name | Lato | 11 / 14 | 400 |

## Sidebar

- Start with a 200 px sidebar on desktop. Place the JolMerl wordmark above the navigation.
- Use **Discover**, **Playlist**, **Reading History**, and **Write a Book** for the main group. Show **Admin** when available to the signed-in user. Place **Log out** in a lower group separated by a divider.
- Use matching outline icons. Give the current page a white icon on a cobalt tile and a semibold label. Give inactive icons pale gray tiles. Mark the current link with `aria-current="page"`.
- On narrow screens, move navigation above the catalog so the book grid can use the available width. Keep route labels and the current page visible.
- On browsers that expose a dual-screen hinge, place navigation and content in separate viewport segments. Keep sign-in within one segment when the screens are side by side.

## Small screens and touch

- Keep the search field on its own row when space is tight. Let filters, reader controls, and book actions fit within the available width.
- Use at least 44 px for touch form controls and primary buttons. Respect the device safe-area insets and allow browser zoom.
- Keep the admin table scrollable inside its own region. Place PDF page controls above the embedded document and provide a link to open the PDF directly.

## Catalog and book details

- Put **Recently Added** first. Each catalog item has a portrait cover, title, and author. Place the metadata directly on the catalog background.
- Use a consistent 2:3 cover ratio, 4 px cover corners, and 12–14 px gaps between books. Let columns reflow with the available width.
- Use a single line for the title and author in the grid. If text truncates, keep the full title available in the link name and on the detail page.
- Make the cover and title a single link to book details. Give keyboard focus a visible outline. Keep actions available without hover.
- On book details, use **Read** or **Continue reading** as the primary action according to saved progress. Place **Add to playlist** beside it as a secondary action.
````

### `doc/WEBSITE_WORKFLOW.md`

````markdown
# JolMerl whole website workflow

This follows the Python demo (`jolmerl_frontend/mockups/demo_server.py`), which is the reference for how the C++ site should behave. The C++ Crow server currently has only Discover (`/`) and book details (`/book/:id`).

## 1. All pages

```mermaid
flowchart TD
    Start([Open website]) --> Home["Discover /<br>search and category filter"]
    Home --> Book["Book details /book/:id"]

    Book -->|Read| Auth{Signed in?}
    Home -->|Playlist, History, Write| Auth
    Auth -->|No| Login["Login /login"]
    Login <--> Register["Register /register"]
    Login -->|Success| Back["Return to the requested page<br>otherwise admin to /admin, user to /"]
    Register -->|Success| Back
    Back --> Auth

    Auth -->|Yes| Reader["Reader /reader/:id<br>TXT or PDF"]
    Auth -->|Yes| Playlist["Playlist /playlist"]
    Auth -->|Yes| History["Reading History /history"]
    Auth -->|Yes| Write["Write a Book /write-book"]
    Auth -->|Yes| Custom["Custom book /custom-book"]

    Playlist --> Reader
    History --> Reader
    Write -->|Publish| Book
    Custom -->|Import| Book
```

Discover and book details are open to everyone. If a visitor presses "Add to playlist", the site asks them to sign in and then returns to that book.

## 2. Reading

```mermaid
flowchart TD
    Open["Open /reader/:id"] --> Page{"Page given in the link?"}
    Page -->|Yes| Show["Show that page, kept within 1 and last page"]
    Page -->|No| Saved["Use the saved page, or page 1"]
    Saved --> Show
    Show --> Save["Save page and move book to newest in history"]
    Save --> Turn["Previous / next page"]
    Turn --> Open
    Save --> Move["Previous / next book<br>only when opened from Playlist or History"]
    Move --> Open
```

## 3. Playlist and history

```mermaid
flowchart LR
    B["Book details"] -->|Add to playlist| P["Playlist"]
    P -->|Remove| P
    P -->|Read| R["Reader"]
    R -->|Saved automatically| H["Reading History"]
    H -->|Delete one| H
    H -->|Clear all| H
    H -->|Resume| R
```

## 4. Write or import a book

```mermaid
flowchart TD
    W["Write a Book<br>title, category, text"] --> I{Button}
    I -->|Save draft| D["Draft saved, stay on the page"]
    I -->|Publish| C["Added to the catalog as a story"]
    U["Custom book<br>upload TXT or PDF"] --> C2["Added to the catalog"]
    C --> B["Book details"]
    C2 --> B
```

In the demo, published and imported books appear in the catalog that everyone sees.

## 5. Admin

```mermaid
flowchart TD
    A["Open /admin"] --> L{Signed in?}
    L -->|No| Login["Login"] --> A
    L -->|Yes| R{Admin?}
    R -->|No| F["403 error page"]
    R -->|Yes| D["Dashboard: all books"]
    D --> New["Add book<br>/admin/books/new"]
    D --> Edit["Edit book<br>/admin/books/:id/edit"]
    D --> Del["Delete book"]
    D --> S["Stories<br>/admin/stories"]
    New --> D
    Edit --> D
    Del -->|Also removed from every playlist and history| D
```

## 6. Rules for every page

| Case | Result |
|---|---|
| Form sent without a valid CSRF token | 400 error page |
| Normal user opens an admin page | 403 error page |
| Book or page address does not exist | 404 error page |
| Upload larger than 5 MB | 413 error page |
| Invalid form input | Same form again with an error message |
| Successful form | Redirect (303) to the next page |
| Log out | Session cleared, return to Discover |

The demo keeps data in memory and resets on restart. The C++ version must save it to files.
````

### `jolmerl_backend/README.md`

````markdown
# JolMerl backend

C++ team workspace. Crow renders the shared frontend templates and serves public assets at `/static/`. CMake resolves both paths from the source tree so the executable can start from another working directory.

## Build and run the Crow preview

```sh
cmake -S . -B build
cmake --build build
```

Use CMake 3.18 or newer and a C++17 compiler. Run `build/jolmerl_backend.exe` for MinGW, `build/Debug/jolmerl_backend.exe` for Visual Studio, or `build/jolmerl_backend` on Linux/macOS. Open [Discover on Crow](http://127.0.0.1:8080/).

The Crow preview implements `GET /`, title/author search via `q`, category filtering via `category`, and `GET /book/:id`. Discover and book details use three shared catalog fixtures. Unknown book IDs return a styled HTTP 404. Login, reader, history, playlist, and admin routes still require integration. The Python preview remains available for testing those flows on port 8765.

The first CMake configure downloads pinned Crow and Asio source archives. See [dependency setup](external/README.md) for local source overrides.

## Responsibilities

- routes: request parsing, access checks, core calls, Mustache rendering.
- models: Book, User, Admin with private fields and inheritance.
- ds: custom doubly linked Library, History and Playlist; define ownership/copy behavior.
- storage: pipe-delimited TXT persistence and book file handling.
- utils: parsing and per-browser sessions.
- tests: console DLL checks independent of Crow.

Use the [frontend route and data contract](../jolmerl_frontend/TEMPLATE_VARIABLES.md) when implementing the remaining handlers.

`data/users.txt` and `data/books.txt` start empty; choose and document their record format before implementation. They are not a conversion of the earlier CSV design. The earlier scaffold and CSV headers are preserved in `../docs/legacy-scaffold/`.
````

### `jolmerl_frontend/templates/home.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Discover | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <header class="page-header"><h1>Discover</h1>
    <form class="search" action="/" method="get" role="search">
      <label class="sr-only" for="q">Search books</label><input id="q" name="q" type="search" value="{{query}}" placeholder="Search title or author">
      <label class="sr-only" for="category">Category</label><select id="category" name="category"><option value="">All categories</option>{{#categories}}<option {{#selected}}selected{{/selected}}>{{name}}</option>{{/categories}}</select>
      <button class="button primary">Search</button>
    </form></header>
    <section aria-labelledby="shelf"><h2 id="shelf">{{shelf_title}}</h2>
    <div class="book-grid">{{#books}}{{>partials/card.html}}{{/books}}</div>
    {{^books}}<p class="empty">No books found. <a href="/">Browse the full catalog</a>.</p>{{/books}}</section>
    {{#has_more}}<section aria-labelledby="all-books"><h2 id="all-books">More to explore</h2><div class="book-grid">{{#more_books}}{{>partials/card.html}}{{/more_books}}</div></section>{{/has_more}}
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/book.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Book details | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    {{#book}}<a class="back" href="/">← Discover</a>
    <div class="detail">
      {{>partials/cover.html}}
      <div><h1>{{title}}</h1><p class="byline">{{author}}</p>
        <p class="metadata">{{category}}{{#year}} · {{year}}{{/year}} · {{file_type}}</p>
        <p class="description">{{description}}</p>
        {{^catalog_preview}}<div class="actions"><a class="button primary" href="{{read_url}}">{{#saved_page}}Continue reading{{/saved_page}}{{^saved_page}}Read{{/saved_page}}</a>
        {{#in_playlist}}<a class="button" href="/playlist">View in playlist</a>{{/in_playlist}}
        {{^in_playlist}}<form method="post" action="/playlist/add"><input type="hidden" name="csrf_token" value="{{csrf_token}}"><input type="hidden" name="book_id" value="{{id}}"><button class="button">Add to playlist</button></form>{{/in_playlist}}</div>{{/catalog_preview}}
      </div>
    </div>{{/book}}
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/login.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Sign in | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body class="auth-page">
  <header class="auth-header"><a class="brand" href="/"><span aria-hidden="true">&#10070;</span> JolMerl</a><a href="/">Browse library</a></header>
  <main id="main" class="auth-main">
    <section class="form-panel auth" aria-labelledby="auth-title"><h1 id="auth-title">Sign in</h1>{{>partials/feedback.html}}
    <form class="fields" method="post" action="/login"><input type="hidden" name="csrf_token" value="{{csrf_token}}">
    <label>Username<input name="username" value="{{username}}" autocomplete="username" required></label>
    <label>Password<input name="password" type="password" autocomplete="current-password" required></label>
    <button class="button primary">Sign in</button></form><p class="auth-switch">New to JolMerl? <a href="/register">Create an account</a></p>
    </section>
    {{#is_demo}}<details class="demo-access"><summary>Demo sign-in details</summary><p>Use <strong>reader</strong> or <strong>admin</strong> with password <code>jolmerl-demo</code>.</p></details>{{/is_demo}}
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/register.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Create an account | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body class="auth-page">
  <header class="auth-header"><a class="brand" href="/"><span aria-hidden="true">&#10070;</span> JolMerl</a><a href="/">Browse library</a></header>
  <main id="main" class="auth-main">
    <section class="form-panel auth" aria-labelledby="auth-title"><h1 id="auth-title">Create an account</h1>{{>partials/feedback.html}}
    <form class="fields" method="post" action="/register"><input type="hidden" name="csrf_token" value="{{csrf_token}}">
    <label>Name<input name="name" value="{{name}}" autocomplete="name" required maxlength="80"></label>
    <label>Username<input name="username" value="{{username}}" autocomplete="username" required pattern="[A-Za-z0-9_]{3,24}" title="3–24 letters, numbers, or underscores"></label>
    <label>Password<input name="password" type="password" autocomplete="new-password" required minlength="8"></label>
    <button class="button primary">Create account</button></form><p class="auth-switch"><a href="/login">Already have an account? Sign in</a></p></section>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/reader.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Read | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <div class="reader">{{#book}}<a class="back" href="{{detail_url}}">← Book details</a><h1>{{title}}</h1><p class="byline">{{author}}</p>{{/book}}
    <article class="reading-content">{{content}}</article>{{>partials/reader_controls.html}}</div>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/reader_pdf.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Read PDF | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <div class="reader pdf-reader">{{#book}}<a class="back" href="{{detail_url}}">← Book details</a><h1>{{title}}</h1>{{/book}}
    {{>partials/reader_controls.html}}
    <p class="related"><a href="{{pdf_url}}#page={{page}}" target="_blank" rel="noopener">Open PDF in a new tab</a></p>
    <iframe title="PDF document" src="{{pdf_url}}#page={{page}}&amp;toolbar=0&amp;navpanes=0"></iframe>
    </div>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/history.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Reading History | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <header class="page-header"><h1>Reading History</h1>
    {{#has_history}}<form method="post" action="/history/clear" data-confirm="Clear your reading history?"><input type="hidden" name="csrf_token" value="{{csrf_token}}"><button class="button">Clear history</button></form>{{/has_history}}</header>
    {{#history}}<article class="list-row">{{>partials/cover.html}}<div><a href="{{detail_url}}"><strong>{{title}}</strong></a><p>{{author}} · Page {{saved_page}} of {{total_pages}}</p></div>
    <div class="actions"><a class="button primary" href="{{read_url}}">Resume</a>
    <form method="post" action="/history/remove"><input type="hidden" name="csrf_token" value="{{csrf_token}}"><input type="hidden" name="book_id" value="{{id}}"><button class="button">Remove</button></form></div></article>{{/history}}
    {{^history}}<p class="empty">Your reading history is empty. <a href="/">Discover a book</a>.</p>{{/history}}
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/playlist.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Playlist | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <h1>Playlist</h1>
    {{#playlist}}<article class="list-row">{{>partials/cover.html}}<div><a href="{{detail_url}}"><strong>{{title}}</strong></a><p>{{author}}</p></div>
    <div class="actions"><a class="button primary" href="{{read_url}}">Read</a>
    <form method="post" action="/playlist/remove"><input type="hidden" name="csrf_token" value="{{csrf_token}}"><input type="hidden" name="book_id" value="{{id}}"><button class="button">Remove</button></form></div></article>{{/playlist}}
    {{^playlist}}<p class="empty">Your playlist is empty. <a href="/">Find a book to add</a>.</p>{{/playlist}}
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/write_book.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Write a Book | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <header class="page-header"><h1>Write a Book</h1><a href="/custom-book">Import a book</a></header>
    <form class="fields form-panel writing" method="post" action="/write-book"><input type="hidden" name="csrf_token" value="{{csrf_token}}">
    {{#story}}<label>Title<input name="title" value="{{title}}" required maxlength="120"></label>
    <label>Category<input name="category" value="{{category}}" required maxlength="50"></label>
    <label>Manuscript<textarea name="content" required rows="16" maxlength="100000">{{content}}</textarea></label>{{/story}}
    <div class="actions"><button class="button" name="intent" value="draft">Save draft</button><button class="button primary" name="intent" value="publish">Publish</button></div></form>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/custom_book.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Import a book | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <a class="back" href="/write-book">← Write a Book</a><h1>Import a book</h1>
    <form class="fields form-panel" method="post" action="/custom-book" enctype="multipart/form-data"><input type="hidden" name="csrf_token" value="{{csrf_token}}">
    <label>Title<input name="title" value="{{title}}" required maxlength="120"></label>
    <label>Author<input name="author" value="{{author}}" required maxlength="80"></label>
    <label>Category<input name="category" value="{{category}}" required maxlength="50"></label>
    <label>Book file<input name="file" type="file" accept=".txt,.pdf" required></label>
    <button class="button primary">Import book</button></form>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/error.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>{{heading}} | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <h1>{{heading}}</h1><p>{{detail}}</p><a class="button" href="/">Back to Discover</a>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/admin/dashboard.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Manage catalog | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <header class="page-header"><h1>Manage catalog</h1><div class="actions"><a href="/admin/stories">Published stories</a><a class="button primary" href="/admin/books/new">Add book</a></div></header>
    <div class="table-wrap" role="region" aria-label="Book catalog" tabindex="0"><table><thead><tr><th scope="col">Title</th><th scope="col">Author</th><th scope="col">Format</th><th scope="col">Actions</th></tr></thead><tbody>
    {{#books}}<tr><td><a href="{{detail_url}}">{{title}}</a></td><td>{{author}}</td><td>{{file_type}}</td><td><div class="actions"><a class="button" href="/admin/books/{{id}}/edit">Edit</a>
    <form method="post" action="/admin/books/{{id}}/delete" data-confirm="Delete this book?"><input type="hidden" name="csrf_token" value="{{csrf_token}}"><button class="button danger">Delete</button></form></div></td></tr>{{/books}}
    {{^books}}<tr><td colspan="4">The catalog is empty.</td></tr>{{/books}}
    </tbody></table></div>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/admin/book_form.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Manage book | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <a class="back" href="/admin">← Manage catalog</a><h1>{{heading}}</h1>
    <form class="fields form-panel" method="post" action="{{form_action}}" enctype="multipart/form-data"><input type="hidden" name="csrf_token" value="{{csrf_token}}">
    {{#book}}<label>Title<input name="title" required maxlength="120" value="{{title}}"></label>
    <label>Author<input name="author" required maxlength="80" value="{{author}}"></label>
    <label>Category<input name="category" required maxlength="50" value="{{category}}"></label>
    <label>Year<input type="number" name="year" min="1" max="9999" value="{{year}}"></label>
    <label>Description<textarea name="description" rows="4" maxlength="1500">{{description}}</textarea></label>{{/book}}
    <label>{{file_label}}<input type="file" name="file" accept=".txt,.pdf" {{#require_file}}required{{/require_file}}></label>
    <button class="button primary">Save book</button></form>
  </main>
</body>
</html>
````

### `jolmerl_frontend/templates/admin/stories.html`

````html
<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>Published stories | JolMerl</title>
  <link rel="stylesheet" href="/static/css/base.css">
  <link rel="stylesheet" href="/static/css/components.css">
  <link rel="stylesheet" href="/static/css/pages.css">
  <script src="/static/js/ui.js" defer></script>
</head>
<body>
  {{>partials/header.html}}
  <main id="main" class="page">
    {{>partials/feedback.html}}
    <a class="back" href="/admin">← Manage catalog</a><h1>Published stories</h1>
    {{#stories}}<article class="list-row"><div><a href="{{detail_url}}"><strong>{{title}}</strong></a><p>{{author}} · {{category}}</p></div>
    <div class="actions"><a class="button" href="/admin/books/{{id}}/edit">Edit</a><form method="post" action="/admin/books/{{id}}/delete" data-confirm="Delete this story?"><input type="hidden" name="csrf_token" value="{{csrf_token}}"><button class="button danger">Delete</button></form></div></article>{{/stories}}
    {{^stories}}<p class="empty">No stories have been published.</p>{{/stories}}
  </main>
</body>
</html>
````

### `jolmerl_frontend/static/css/base.css`

````css
@import url('https://fonts.googleapis.com/css2?family=Lato:wght@400;700&family=Poppins:wght@400;600;700&display=swap');

:root {
  --ink: #111827;
  --muted: #566171;
  --accent: #005deb;
  --accent-hover: #004bc0;
  --surface: #f8f9fb;
  --panel: #fff;
  --line: #e9edf3;
  --control-border: #858f9e;
  --danger: #972e38;
  --sidebar-width: 200px;
  --safe-top: env(safe-area-inset-top, 0px);
  --safe-right: env(safe-area-inset-right, 0px);
  --safe-bottom: env(safe-area-inset-bottom, 0px);
  --safe-left: env(safe-area-inset-left, 0px);
}
* { box-sizing: border-box; }
body { margin: 0; background: var(--surface); color: var(--ink); font: 16px/1.5 Lato, Arial, sans-serif; }
button, input, textarea, select { font: inherit; }
button, select { cursor: pointer; }
a { color: var(--accent); }
:focus-visible { outline: 2px solid var(--accent); outline-offset: 3px; }
h1 { margin: 0 0 18px; font-size: 27px; line-height: 1.2; }
h2 { margin: 0 0 12px; font-size: 16px; line-height: 22px; font-weight: 400; }
p { margin: 0 0 14px; }
.sr-only, .skip:not(:focus) { position: absolute; width: 1px; height: 1px; overflow: hidden; clip-path: inset(50%); white-space: nowrap; }
.skip:focus { position: fixed; top: 8px; left: 8px; z-index: 3; background: var(--panel); padding: 8px 12px; }
````

### `jolmerl_frontend/static/css/components.css`

````css
.sidebar { position: fixed; inset: 0 auto 0 0; width: calc(var(--sidebar-width) + var(--safe-left)); padding: calc(23px + var(--safe-top)) 16px calc(23px + var(--safe-bottom)) calc(16px + var(--safe-left)); background: var(--panel); border-right: 1px solid var(--line); font-family: Poppins, sans-serif; overflow-y: auto; }
.sidebar-header { display: flex; justify-content: space-between; align-items: center; gap: 12px; margin-bottom: 28px; padding: 0 8px; }
.brand { display: inline-flex; gap: 8px; align-items: center; color: var(--ink); font: 700 22px/28px Poppins, sans-serif; text-decoration: none; }
.sidebar .menu-toggle { display: none; }
.brand span { color: var(--accent); }
.sidebar nav { display: grid; gap: 10px; }
.sidebar nav a, .sidebar button { display: flex; align-items: center; gap: 10px; padding: 7px 8px; border: 0; border-radius: 6px; background: transparent; color: var(--muted); text-decoration: none; font: 400 13px/20px Poppins, sans-serif; white-space: nowrap; }
.sidebar nav a:hover, .sidebar button:hover { background: var(--surface); }
.sidebar a[aria-current] { color: var(--ink); font-weight: 600; background: #eef4ff; }
.nav-icon { display: grid; place-items: center; width: 28px; height: 28px; background: var(--line); border-radius: 6px; }
.nav-icon svg { width: 17px; height: 17px; fill: none; stroke: currentColor; stroke-width: 1.7; stroke-linecap: round; stroke-linejoin: round; }
.sidebar a[aria-current] .nav-icon { background: var(--accent); color: white; }
.sidebar .secondary-nav { border-top: 1px solid var(--line); margin-top: 22px; padding-top: 14px; }
.secondary-nav form, .secondary-nav form button { width: 100%; }
.button { display: inline-flex; align-items: center; justify-content: center; min-height: 38px; padding: 7px 13px; border: 1px solid var(--control-border); border-radius: 6px; background: var(--panel); color: var(--ink); font-weight: 700; font-size: 14px; text-decoration: none; }
.button:hover { background: var(--line); }
.button.primary { background: var(--accent); border-color: var(--accent); color: white; }
.button.primary:hover { background: var(--accent-hover); }
.button.danger { color: var(--danger); }
.actions { display: flex; align-items: center; flex-wrap: wrap; gap: 9px; }
input, select, textarea { width: 100%; min-width: 0; border: 1px solid var(--control-border); border-radius: 6px; padding: 8px 10px; background: var(--panel); color: var(--ink); }
@media (pointer: coarse) {
  .button, input, select, .sidebar nav a, .sidebar button { min-height: 44px; }
  input, select, textarea { font-size: 16px; }
}
textarea { resize: vertical; }
.feedback, .empty { padding: 12px 14px; border: 1px solid var(--line); border-radius: 6px; background: var(--panel); }
.feedback.error { color: var(--danger); }
.cover { position: relative; display: grid; place-items: center; width: 100%; aspect-ratio: 2/3; overflow: hidden; background: #25364f; border-radius: 4px; color: white; }
.cover img { position: absolute; inset: 0; width: 100%; height: 100%; object-fit: cover; }
.cover-fallback { padding: 10px; text-align: center; font: 700 1em/1.2 Georgia, serif; }
````

### `jolmerl_frontend/static/css/pages.css`

````css
.page { --gutter: clamp(16px, 3vw, 44px); margin-left: calc(var(--sidebar-width) + var(--safe-left)); padding: calc(32px + var(--safe-top)) calc(var(--gutter) + var(--safe-right)) calc(48px + var(--safe-bottom)) var(--gutter); max-width: 1660px; overflow-wrap: anywhere; }
.page-header { display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 12px 22px; margin-bottom: 23px; }
.page-header h1 { margin: 0; }
.search { display: flex; flex-wrap: wrap; gap: 8px; flex: 0 1 475px; }
.search input { flex: 1 1 150px; width: auto; min-width: 0; }
.search select { width: auto; max-width: 100%; }
section + section { margin-top: 27px; }
.book-grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(min(100%, max(106px, (100% - 84px) / 7)), 1fr)); gap: 19px 14px; }
.book-card { min-width: 0; }
.book-card a { display: block; color: var(--ink); text-decoration: none; }
.book-card a:hover strong { color: var(--accent); text-decoration: underline; }
.book-card a:hover .cover { box-shadow: 0 3px 10px #11182722; }
.book-card strong, .author { display: block; overflow: hidden; white-space: nowrap; text-overflow: ellipsis; }
.book-card strong { margin-top: 6px; font-size: 12px; line-height: 16px; }
.author { font-size: 11px; line-height: 14px; color: var(--muted); }
.back { display: inline-block; margin-bottom: 16px; }
.detail { display: grid; grid-template-columns: minmax(100px, 195px) minmax(0, 545px); align-items: start; gap: 25px; }
.byline, .metadata, .hint, .list-row p { color: var(--muted); }
.description { max-width: 60ch; }
.reader { width: min(100%, 740px); margin: auto; }
.reader.pdf-reader { width: 100%; }
.reading-content { min-height: 240px; padding: clamp(20px, 5vw, 58px); margin-bottom: 14px; background: var(--panel); border: 1px solid var(--line); border-radius: 6px; white-space: pre-wrap; overflow-wrap: anywhere; font: 18px/1.7 Georgia, serif; }
.reader iframe { display: block; width: 100%; height: clamp(240px, 65vh, 850px); height: clamp(240px, 65svh, 850px); margin-top: 12px; border: 1px solid var(--line); }
.reader-controls { display: grid; grid-template-columns: minmax(0, 1fr) auto minmax(0, 1fr); align-items: center; gap: 8px; text-align: center; }
.reader-controls > :first-child { justify-self: start; }
.reader-controls > :last-child { justify-self: end; }
.related { justify-content: space-between; margin-top: 18px; }
.form-panel, .list-row, .table-wrap { background: var(--panel); border: 1px solid var(--line); border-radius: 6px; }
.form-panel { padding: clamp(16px, 3vw, 26px); max-width: 640px; }
.auth-header { --gutter: clamp(16px, 4vw, 44px); display: flex; justify-content: space-between; align-items: center; gap: 12px; padding: calc(16px + var(--safe-top)) calc(var(--gutter) + var(--safe-right)) 16px calc(var(--gutter) + var(--safe-left)); background: var(--panel); border-bottom: 1px solid var(--line); }
.auth-header .brand { margin: 0; }
.auth-header > a:last-child { display: inline-flex; align-items: center; min-height: 44px; font-size: 14px; font-weight: 700; }
.auth-main { width: min(100%, calc(452px + var(--safe-left) + var(--safe-right))); margin: clamp(28px, 12vh, 110px) auto 0; padding: 0 calc(16px + var(--safe-right)) calc(40px + var(--safe-bottom)) calc(16px + var(--safe-left)); }
.form-panel.auth { padding: clamp(20px, 5vw, 32px); border-radius: 10px; box-shadow: 0 6px 24px #11182708; }
.auth h1 { margin-bottom: 24px; }
.auth .fields label { font-size: 14px; font-weight: 700; }
.auth .fields input { min-height: 44px; font-weight: 400; }
.auth .fields > .button { justify-self: stretch; min-height: 44px; margin-top: 4px; }
.auth-switch { margin: 20px 0 0; padding-top: 16px; border-top: 1px solid var(--line); color: var(--muted); text-align: center; font-size: 14px; }
.demo-access { margin-top: 12px; padding: 10px 14px; border: 1px solid var(--line); border-radius: 8px; background: var(--panel); color: var(--muted); font-size: 13px; }
.demo-access summary { cursor: pointer; }
.demo-access p { margin: 8px 0 0; }
.form-panel.writing { max-width: 830px; }
.fields, .fields label { display: grid; grid-template-columns: minmax(0, 1fr); gap: 8px; }
.fields { gap: 14px; }
.fields > .button { justify-self: start; }
.list-row { display: flex; align-items: center; gap: 13px; padding: 10px 14px; margin-bottom: 8px; }
.list-row .cover { width: 38px; flex: 0 0 38px; font-size: 8px; }
.list-row p { margin: 3px 0 0; font-size: 13px; }
.list-row > div:not(.actions) { min-width: 0; flex: 1; }
.list-row .actions { margin-left: auto; }
.table-wrap { overflow-x: auto; }
table { width: 100%; border-collapse: collapse; text-align: left; }
th, td { padding: 10px 14px; border-bottom: 1px solid var(--line); }
.table-wrap table { min-width: 480px; }
@media (max-width: 720px) {
  .sidebar { position: static; width: auto; padding: calc(12px + var(--safe-top)) calc(12px + var(--safe-right)) 12px calc(12px + var(--safe-left)); border-bottom: 1px solid var(--line); }
  .sidebar-header { margin: 0; }
  .sidebar .menu-toggle:not([hidden]) { display: flex; align-items: center; justify-content: center; min-height: 44px; min-width: 64px; border: 1px solid var(--control-border); }
  .sidebar .menu-toggle[aria-expanded="false"]:not([hidden]) { background: var(--panel); }
  .sidebar:has(.menu-toggle[aria-expanded="false"]:not([hidden])) .sidebar-links { display: none; }
  .sidebar-links { margin-top: 10px; }
  .sidebar nav { gap: 4px; }
  .sidebar .secondary-nav { margin-top: 8px; padding-top: 6px; }
  .page { margin-left: 0; padding-top: 20px; padding-left: calc(var(--gutter) + var(--safe-left)); }
  .book-grid { grid-template-columns: repeat(auto-fill, minmax(min(100%, 95px), 1fr)); }
}
@media (max-width: 420px) {
  .search { display: grid; grid-template-columns: minmax(0, 1fr) auto; }
  .search input { grid-column: 1 / -1; width: 100%; }
  .detail { grid-template-columns: 1fr; }
  .detail > .cover { max-width: 145px; }
  .list-row { flex-wrap: wrap; }
  .list-row > div:not(.actions) { flex-basis: 60%; }
  .list-row .actions { flex-basis: 100%; }
  .reader-controls .button { padding-inline: 5px; line-height: 1.2; }
}

@media (horizontal-viewport-segments: 2) {
  body:not(.auth-page) {
    display: grid;
    grid-template-columns: env(viewport-segment-width 0 0) env(viewport-segment-width 1 0);
    column-gap: calc(env(viewport-segment-left 1 0) - env(viewport-segment-right 0 0));
    min-height: 100vh;
  }
  .sidebar { position: sticky; top: 0; width: 100%; max-height: 100dvh; align-self: start; }
  .sidebar .menu-toggle:not([hidden]) { display: none; }
  .sidebar:has(.menu-toggle[aria-expanded="false"]:not([hidden])) .sidebar-links { display: block; }
  .page { min-width: 0; margin: 0; padding-left: 16px; }
  .auth-page { max-width: env(viewport-segment-width 0 0); }
}

@media (vertical-viewport-segments: 2) {
  body { display: grid; grid-template-rows: env(viewport-segment-height 0 0) env(viewport-segment-height 0 1); row-gap: calc(env(viewport-segment-top 0 1) - env(viewport-segment-bottom 0 0)); }
  .sidebar { position: static; width: auto; }
  .page, .auth-main { margin: 0; min-width: 0; min-height: 0; overflow: auto; }
  .auth-header { align-items: start; }
  .auth-main { justify-self: center; padding-top: 16px; }
}
````

### `jolmerl_frontend/mockups/index.html`

````html
<!DOCTYPE html>
<html lang="en"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>E-Library · Your reading space</title>
<link href="https://fonts.googleapis.com/css2?family=Poppins:wght@400;500;600;700;800&display=swap" rel="stylesheet"><style>
:root{--ink:#18343c;--muted:#75878c;--teal:#167b80;--line:#e4edef;--bg:#f3f8fa}*{box-sizing:border-box}body{margin:0;background:#dfe9ee;color:var(--ink);font-family:'Poppins',sans-serif;font-size:14px}button,input,select{font:inherit}button{cursor:pointer}button:focus-visible,a:focus-visible,input:focus-visible,select:focus-visible{outline:3px solid #e7ae4f;outline-offset:3px}button{border:0;background:none;color:inherit} .app{max-width:1530px;min-height:100vh;margin:auto;background:white;display:grid;grid-template-columns:220px 1fr}.sidebar{padding:34px 22px;border-right:1px solid var(--line);display:flex;flex-direction:column;gap:30px}.brand{font-size:23px;font-weight:750;letter-spacing:-1px;display:flex;align-items:center;gap:10px}.brand span{background:var(--teal);color:white;border-radius:10px;padding:5px 9px;font-family:'Poppins',sans-serif}.brand small{font-size:11px;display:block;font-weight:400;letter-spacing:0;color:var(--muted);margin-top:3px}nav{display:grid;gap:8px}nav button{text-align:left;padding:13px 15px;border-radius:8px;color:#62777d}nav button.active{background:#e8f4f3;color:#126d72;font-weight:650}nav b{display:inline-block;width:27px;font-size:18px;font-weight:400}.sidebar-bottom{margin-top:auto}.side-note{background:#f2f7f8;padding:18px;border-radius:12px;font-size:12px;line-height:1.7;margin-bottom:20px}.side-note strong{display:block;font-size:14px}.profile{display:flex;align-items:center;gap:10px}.avatar{width:36px;height:36px;border-radius:50%;display:grid;place-items:center;background:#e9d6bb;color:#765b38;font-weight:650}.profile small{color:var(--muted);display:block;margin-top:3px}.workspace{min-width:0}header{height:95px;border-bottom:1px solid var(--line);padding:0 38px;display:flex;align-items:center;justify-content:space-between;gap:20px}.search{display:flex;align-items:center;gap:12px;width:430px;background:#f3f7f9;border-radius:8px;padding:12px 15px}.search input{border:0;background:none;outline:none;width:100%;color:var(--ink)}.header-end{display:flex;gap:17px;align-items:center;color:var(--muted);font-size:12px}.demo{border:1px solid var(--line);padding:7px 10px;border-radius:6px}.main{background:var(--bg);padding:32px 36px 40px}.heading{display:flex;align-items:end;justify-content:space-between;margin-bottom:25px}h1{font-size:29px;letter-spacing:-.8px;margin:0 0 7px}p{color:var(--muted);line-height:1.6;margin:0}.date{font-size:12px;color:var(--muted)}.columns{display:grid;grid-template-columns:minmax(0,1fr) 270px;gap:26px}.section-head{display:flex;align-items:center;justify-content:space-between;gap:10px;margin:0 0 18px}h2{font-size:18px;letter-spacing:-.3px;margin:0}.link{color:var(--teal);font-size:12px;font-weight:600}.continue{background:#e4f0ef;border-radius:13px;padding:23px;display:flex;gap:24px;align-items:center;position:relative;overflow:hidden;margin-bottom:30px}.continue .cover{width:105px;min-width:105px;height:148px;font-size:17px}.continue-info{flex:1}.continue h3{font-family:'Poppins',sans-serif;font-size:25px;font-weight:400;margin:7px 0}.eyebrow{font-size:11px;color:var(--teal);font-weight:600}.continue p{font-size:12px;color:#658080}.progress{height:4px;background:#ccdedc;border-radius:4px;margin:14px 0 7px;overflow:hidden}.progress i{display:block;height:100%;background:var(--teal)}.progress-label{font-size:11px;display:flex;justify-content:space-between;color:#648084}.primary{background:var(--teal);color:white;padding:11px 17px;border-radius:7px;font-weight:600;font-size:12px}.continue .primary{margin-top:16px}.filters{display:flex;gap:8px;flex-wrap:wrap;margin-bottom:22px}.chip{font-size:12px;color:#6c7f85;padding:8px 13px;border-radius:6px;background:white;border:1px solid var(--line)}.chip.selected{background:var(--ink);color:white;border-color:var(--ink)}.books{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:25px 20px}.book{min-width:0;position:relative}.book-hit{padding:0;text-align:left;width:100%}.cover{height:206px;border-radius:3px 8px 8px 3px;box-shadow:4px 6px 11px #1b3a4214,inset 4px 0 0 #ffffff22,inset 7px 0 0 #0000000c;position:relative;overflow:hidden;padding:20px 14px;display:flex;flex-direction:column;justify-content:space-between;font-family:'Poppins',sans-serif;color:white;font-size:24px;line-height:1.1;isolation:isolate}.cover:after{content:'';position:absolute;width:130px;height:130px;border:1px solid currentColor;border-radius:50%;opacity:.22;right:-30px;bottom:-35px;z-index:-1;box-shadow:0 0 0 17px #ffffff12,0 0 0 35px #ffffff0a}.cover small{font-size:9px;letter-spacing:1.5px;font-family:'Poppins',sans-serif}.cover em{font-size:10px;font-style:normal;line-height:1.6}.book h3{font-size:13px;margin:12px 0 4px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.book p{font-size:11px}.availability{font-size:10px;color:var(--teal);margin-top:8px;display:block}.availability.out{color:#a38257}.save{position:absolute;right:8px;top:8px;background:#ffffffed;border-radius:50%;width:27px;height:27px;color:#47646b;font-size:16px;z-index:2}.save.saved{color:#b55853}.panel{background:white;border:1px solid #edf2f4;border-radius:12px;padding:22px;margin-bottom:20px}.panel h2{font-size:15px;margin-bottom:18px}.loan-meter{display:flex;gap:6px;margin:16px 0 10px}.loan-meter i{height:6px;border-radius:4px;flex:1;background:#e9eff1}.loan-meter i.on{background:var(--teal)}.panel p{font-size:12px}.loan-count{font-size:30px;font-weight:650;letter-spacing:-1px}.loan-count small{font-size:14px;color:var(--muted);font-weight:400;letter-spacing:0}.due-item{display:flex;gap:12px;border-top:1px solid var(--line);padding-top:16px;margin-top:16px}.mini-cover{width:37px;min-width:37px;height:51px;border-radius:2px;display:grid;place-items:center;color:white;font-family:'Poppins',sans-serif}.due-item strong{font-size:12px;display:block;margin:2px 0 6px}.due-item span{font-size:11px;color:#ae7840}.panel .link{padding:0;margin-top:18px}.how{background:#edf3f7;border:0}.how p{margin-top:12px}.how strong{color:#47616c}.category-row{display:flex;justify-content:space-between;font-size:12px;padding:10px 0;color:#6c7f85}.category-row button{padding:0}.category-row span{color:#9aabb0}.empty{padding:50px 20px;text-align:center;color:var(--muted);grid-column:1/-1}.loan-row{background:white;padding:20px;border:1px solid var(--line);border-radius:10px;display:flex;align-items:center;gap:20px;margin-bottom:14px}.loan-row .cover{width:65px;min-width:65px;height:95px;font-size:14px;padding:10px}.loan-row h3{margin:0 0 6px;font-size:16px}.loan-row .actions{margin-left:auto;display:flex;gap:10px}.secondary{border:1px solid #ccdadd;background:white;border-radius:7px;padding:10px 14px;font-size:12px}.admin-table{background:white;border-radius:10px;overflow:auto}table{border-collapse:collapse;width:100%;font-size:12px}th,td{text-align:left;padding:17px;border-bottom:1px solid var(--line)}th{color:var(--muted);font-weight:500}.stats{display:flex;gap:15px;margin-bottom:24px}.stats .panel{flex:1;margin:0}.stats strong{font-size:28px;display:block;margin-top:10px}dialog{border:0;border-radius:16px;padding:30px;width:570px;max-width:92vw;color:var(--ink);box-shadow:0 30px 100px #19343c33}dialog::backdrop{background:#17343c70;backdrop-filter:blur(3px)}.close{float:right;font-size:24px}.detail{display:flex;gap:25px;margin:15px 0 25px}.detail .cover{width:155px;min-width:155px;height:225px}.detail h2{font-family:'Poppins',sans-serif;font-size:28px;margin:15px 0 8px}.detail p{font-size:13px;margin:15px 0}.modal-actions{display:flex;gap:10px}.reader{max-width:700px;margin:auto;background:#fffdf7;padding:38px 60px;border:1px solid #e8e6dc;border-radius:8px}.reader h2{font:30px Georgia;margin:20px 0}.reader article{font:18px/1.95 Georgia;color:#435256;min-height:340px}.reader-controls{display:flex;align-items:center;justify-content:space-between;margin-top:25px}.toast{position:fixed;bottom:26px;left:50%;transform:translateX(-50%);background:var(--ink);color:white;border-radius:8px;padding:13px 23px;z-index:10;font-size:13px}.role{font-size:12px;width:100%;text-align:left;border-top:1px solid var(--line);padding:18px 0 0;color:var(--teal)}@media(min-width:1450px){.cover{height:240px}}@media(max-width:1150px){.columns{grid-template-columns:1fr}.rail{display:grid;grid-template-columns:1fr 1fr;gap:15px}.rail .panel:last-child{display:none}.app{grid-template-columns:190px 1fr}.main{padding:28px}.cover{height:210px}}@media(max-width:760px){.app{grid-template-columns:minmax(0,1fr)}.sidebar{min-width:0;padding:18px;gap:18px;border-bottom:1px solid var(--line)}nav{display:flex;overflow:auto}nav button{white-space:nowrap;padding:10px}.sidebar-bottom{display:none}header{height:72px;padding:0 20px}.search{min-width:0}.header-end{flex-shrink:0}.header-end .avatar{display:none}.demo{font-size:10px}.section-head select{max-width:130px}.header-end .date{display:none}.main{padding:24px 18px}.books{grid-template-columns:repeat(2,1fr)}.cover{height:230px}.heading .date{display:none}.continue{padding:18px;gap:16px}.continue h3{font-size:22px}.rail{grid-template-columns:1fr}.rail .how{display:none}.loan-row{gap:12px;flex-wrap:wrap}.loan-row .actions{margin-left:0}.reader{padding:25px}.detail{gap:15px}.detail .cover{min-width:110px;width:110px;height:180px}.detail h2{font-size:24px}.stats{flex-wrap:wrap}.stats .panel{min-width:120px}}
</style></head><body><div class="app"><aside class="sidebar"><div class="brand"><span>▥</span><div>E-Library<small>A little space to get lost.</small></div></div><nav id="nav"></nav><div class="sidebar-bottom"><div class="side-note"><strong>Your next chapter awaits.</strong>Borrow a book. Find a quiet moment. Make it yours.</div><div class="profile"><div class="avatar">RL</div><div><strong>Rin Layheang</strong><small id="roleLabel">Library member</small></div></div><button class="role" onclick="toggleRole()">⇄ Switch to librarian demo</button></div></aside><div class="workspace"><header><label class="search"><span>⌕</span><input id="search" placeholder="Search by title, author, or category" aria-label="Search books" oninput="searchBooks(this.value)"></label><div class="header-end"><span class="demo">Interactive prototype</span><div class="avatar">RL</div></div></header><main class="main" id="main"></main></div></div><dialog id="modal"></dialog><div id="notice" hidden class="toast" role="status"></div>
<script>
const books=[
{id:1,title:'The Secret Garden',author:'Frances Hodgson Burnett',category:'Fiction',color:'#375b50',accent:'#d9dcaf',year:1911,pages:180,copies:3,subtitle:'A door to a world<br>waiting to bloom.'},
{id:2,title:'A Brief History of Time',author:'Stephen Hawking',category:'Science',color:'#233e63',accent:'#cbddee',year:1988,pages:212,copies:2,subtitle:'From the big bang<br>to black holes.'},
{id:3,title:'The Art of Seeing',author:'Aldous Huxley',category:'Arts & culture',color:'#d27c54',accent:'#fff0d1',year:1942,pages:160,copies:0,subtitle:'Look a little closer.'},
{id:4,title:'Pride and Prejudice',author:'Jane Austen',category:'Fiction',color:'#948096',accent:'#f5e3da',year:1813,pages:279,copies:4,subtitle:'An enduring story<br>of first impressions.'},
{id:5,title:'The World of Mathematics',author:'James R. Newman',category:'Education',color:'#d0b26a',accent:'#383e34',year:1956,pages:230,copies:2,subtitle:'Patterns. Ideas.<br>Possibilities.'},
{id:6,title:'Walden',author:'Henry David Thoreau',category:'Arts & culture',color:'#598184',accent:'#ebeddb',year:1854,pages:220,copies:3,subtitle:'Life in the woods.'},
{id:7,title:'The Time Machine',author:'H. G. Wells',category:'Science',color:'#b25a4b',accent:'#ffe1af',year:1895,pages:118,copies:1,subtitle:'Beyond the edge<br>of tomorrow.'},
{id:8,title:'A Room of One’s Own',author:'Virginia Woolf',category:'Arts & culture',color:'#697ca2',accent:'#f4e7cd',year:1929,pages:112,copies:2,subtitle:'On life, freedom,<br>and finding a voice.'}];
let state;try{state=JSON.parse(localStorage.getItem('elibrary-demo-v1'))}catch{}state=state||{loans:[{id:1,page:68,due:'Nov 18, 2026'},{id:2,page:24,due:'Nov 23, 2026'}],favorites:[4,6],history:[1,2]};let view='Home',category='All books',query='',admin=false,currentBook=1;const main=document.getElementById('main');const esc=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
function persist(){localStorage.setItem('elibrary-demo-v1',JSON.stringify(state))}function toast(t){const n=document.getElementById('notice');n.textContent=t;n.hidden=false;clearTimeout(window.nt);window.nt=setTimeout(()=>n.hidden=true,3000)}
function cover(b,extra=''){return `<div class="cover ${extra}" style="background:${b.color};color:${b.accent}"><small>E-LIBRARY EDITIONS</small><div>${esc(b.title)}</div><em>${esc(b.author)}</em></div>`}
function navigate(v){view=v;query='';document.getElementById('search').value='';render()}function nav(){document.getElementById('nav').innerHTML=(admin?['Dashboard','Manage books','Members & loans']:['Home','Discover','My loans','Favorites','Reading history']).map((x,i)=>`<button class="${view===x?'active':''}" onclick="navigate('${x}')"><b>${['⌂','▦','▤','♡','◷'][i]}</b>${x}</button>`).join('')}
function toggleRole(){admin=!admin;view=admin?'Dashboard':'Home';document.getElementById('roleLabel').textContent=admin?'Librarian':'Library member';document.querySelector('.role').textContent=admin?'⇄ Switch to member demo':'⇄ Switch to librarian demo';render()}
function searchBooks(s){query=s;if(!['Home','Discover','Favorites'].includes(view)){view='Discover';admin=false}render()}
function card(b){const loan=state.loans.some(l=>l.id===b.id);return `<div class="book"><button class="save ${state.favorites.includes(b.id)?'saved':''}" aria-label="${state.favorites.includes(b.id)?'Remove from':'Add to'} favorites: ${esc(b.title)}" onclick="favorite(${b.id})">${state.favorites.includes(b.id)?'♥':'♡'}</button><button class="book-hit" onclick="details(${b.id})">${cover(b)}<h3>${esc(b.title)}</h3><p>${esc(b.author)}</p><span class="availability ${!b.copies?'out':''}">${loan?'✓ On your shelf':b.copies?'● '+b.copies+' copies available':'○ All copies borrowed'}</span></button></div>`}
function rail(){return `<aside class="rail"><div class="panel"><h2>Your borrowing space</h2><div class="loan-count">${state.loans.length} <small>/ 3 books borrowed</small></div><div class="loan-meter">${[0,1,2].map(i=>`<i class="${i<state.loans.length?'on':''}"></i>`).join('')}</div><p>${3-state.loans.length?`Room for ${3-state.loans.length} more ${3-state.loans.length===1?'story':'stories'}.`:'Your shelf is full. Return a book to borrow another.'}</p>${state.loans.map(l=>{const b=books.find(b=>b.id===l.id);return `<div class="due-item"><div class="mini-cover" style="background:${b.color}">▥</div><div><strong>${esc(b.title)}</strong><span>Due ${l.due}</span></div></div>`}).join('')}<button class="link" onclick="navigate('My loans')">Manage my loans ↗</button></div><div class="panel how"><h2>A library on your terms</h2><p><strong>14 days per book</strong><br>Time to settle into a good read.</p><p><strong>Your place, saved</strong><br>Pick up exactly where you left off.</p><p><strong>Automatic returns</strong><br>Your loan ends when it’s due.</p></div><div class="panel"><h2>Explore the shelves</h2>${['Fiction','Science','Arts & culture','Education'].map(c=>`<div class="category-row"><button onclick="category='${c}';view='Discover';render()">${c}</button><span>${books.filter(b=>b.category===c).length}</span></div>`).join('')}</div></aside>`}
function render(){nav();if(admin){renderAdmin();return}if(view==='Reader'){renderReader();return}let sub={'Home':'Find your next read, or return to a familiar world.','Discover':'A whole library, just a few pages away.','My loans':'Your borrowed books, all in one place.','Favorites':'The books you want to come back to.','Reading history':'A trail of the worlds you’ve visited.'};main.innerHTML=`<div class="heading"><div><h1>${view==='Home'?'Welcome back, Rin.':view}</h1><p>${sub[view]||''}</p></div><span class="date">Wednesday, November 11</span></div><div class="columns"><section id="content"></section>${rail()}</div>`;const content=document.getElementById('content');if(view==='My loans'||view==='Reading history'){let list=view==='My loans'?state.loans.map(l=>l.id):state.history;content.innerHTML=list.length?list.map(id=>{const b=books.find(x=>x.id===id),l=state.loans.find(x=>x.id===id);return `<div class="loan-row">${cover(b)}<div><h3>${esc(b.title)}</h3><p>${esc(b.author)}</p><p>${l?`Page ${l.page} of ${b.pages} · Due ${l.due}`:'Previously opened'}</p></div><div class="actions">${l?`<button class="primary" onclick="read(${id})">Continue reading</button><button class="secondary" onclick="returnBook(${id})">Return</button>`:`<button class="secondary" onclick="details(${id})">View book</button>`}</div></div>`}).join(''):'<div class="empty">Your shelf is empty. Discover a book to get started.<br><button class="link" onclick="navigate(\'Discover\')">Browse the library</button></div>';return}
let first=state.loans[0];let continueBlock='';if(view==='Home'&&first&&!query){const b=books.find(b=>b.id===first.id);continueBlock=`<div class="section-head"><h2>Continue reading</h2><button class="link" onclick="navigate('My loans')">My bookshelf ↗</button></div><div class="continue">${cover(b)}<div class="continue-info"><span class="eyebrow">A little further into the story</span><h3>${esc(b.title)}</h3><p>${esc(b.author)}</p><div class="progress"><i style="width:${Math.round(first.page/b.pages*100)}%"></i></div><div class="progress-label"><span>Page ${first.page} of ${b.pages}</span><span>${Math.round(first.page/b.pages*100)}%</span></div><button class="primary" onclick="read(${b.id})">Continue reading &nbsp; ↗</button></div></div>`}
const filtered=books.filter(b=>(view!=='Favorites'||state.favorites.includes(b.id))&&(category==='All books'||category===b.category)&&(!query||`${b.title} ${b.author} ${b.category}`.toLowerCase().includes(query.toLowerCase())));content.innerHTML=continueBlock+`<div class="section-head"><h2>${view==='Favorites'?'Saved for another chapter':query?'Search results':'Find your next chapter'}</h2><select aria-label="Sort books" onchange="sortBooks(this.value)"><option value="recommended">Recommended</option><option value="title">Title A–Z</option><option value="year">Newest published</option></select></div><div class="filters">${['All books','Fiction','Science','Arts & culture','Education'].map(c=>`<button class="chip ${category===c?'selected':''}" onclick="category='${c}';render()">${c}</button>`).join('')}</div><div class="books" id="grid">${filtered.length?filtered.map(card).join(''):'<div class="empty">No books found. Try another category or search.</div>'}</div>`}
function sortBooks(v){books.sort(v==='title'?(a,b)=>a.title.localeCompare(b.title):v==='year'?(a,b)=>b.year-a.year:(a,b)=>a.id-b.id);const ids=[...document.querySelectorAll('#grid .book-hit')];render();const select=document.querySelector('select');if(select)select.value=v}
function favorite(id){state.favorites=state.favorites.includes(id)?state.favorites.filter(x=>x!==id):[...state.favorites,id];persist();render()}
function details(id){const b=books.find(b=>b.id===id),l=state.loans.find(l=>l.id===id),m=document.getElementById('modal');m.innerHTML=`<button class="close" aria-label="Close" onclick="modal.close()">×</button><div class="detail">${cover(b)}<div><span class="eyebrow">${b.category} · ${b.year}</span><h2>${esc(b.title)}</h2><p>by ${esc(b.author)}</p><p>${b.subtitle.replace('<br>',' ')} Explore this title in your personal reading space.</p><p>${b.pages} pages · Digital edition<br>${b.copies} copies available</p></div></div><p>Borrow for 14 days. Your reading position is saved automatically.</p><div class="modal-actions" style="margin-top:20px">${l?`<button class="primary" onclick="modal.close();read(${id})">Continue reading</button>`:`<button class="primary" ${!b.copies||state.loans.length>=3?'disabled':''} onclick="borrow(${id})">${!b.copies?'Currently unavailable':state.loans.length>=3?'Borrowing limit reached':'Borrow e-book'}</button>`}<button class="secondary" onclick="favorite(${id});modal.close()">${state.favorites.includes(id)?'Remove favorite':'Save to favorites'}</button></div>`;m.showModal()}
function borrow(id){const b=books.find(b=>b.id===id);if(state.loans.length>=3||!b.copies)return;state.loans.push({id,page:1,due:'Nov 25, 2026'});persist();document.getElementById('modal').close();render();toast('Book borrowed. It’s ready on your shelf.')}function returnBook(id){state.loans=state.loans.filter(l=>l.id!==id);persist();render();toast('Book returned. You can borrow another.')}function read(id){if(!state.loans.some(l=>l.id===id))return;currentBook=id;state.history=[id,...state.history.filter(x=>x!==id)];persist();view='Reader';render()}
function renderReader(){const b=books.find(b=>b.id===currentBook),l=state.loans.find(l=>l.id===currentBook);main.innerHTML=`<div class="section-head"><button class="link" onclick="navigate('My loans')">← Back to my loans</button><span class="date">Bookmark saved automatically</span><button class="secondary" onclick="document.querySelector('.reader article').style.fontSize=(parseInt(getComputedStyle(document.querySelector('.reader article')).fontSize)>=24?16:parseInt(getComputedStyle(document.querySelector('.reader article')).fontSize)+2)+'px'">Aa</button></div><div class="reader"><p>${esc(b.author)}</p><h2>${esc(b.title)}</h2><article><p style="font:12px 'Segoe UI';margin-bottom:20px;color:#87918c">Sample reading content · Page ${l.page}</p>${currentBook===1?'When Mary Lennox was sent to Misselthwaite Manor to live with her uncle everybody said she was the most disagreeable-looking child ever seen. It was true, too.<br><br>She had a little thin face and a little thin body, thin light hair and a sour expression. Her hair was yellow, and her face was yellow because she had been born in India and had always been ill in one way or another.':'This prototype shows how your reading experience will work. In the finished E-Library, this space will display the borrowed e-book from the C++ server.<br><br>Turn the page, adjust the text size, and leave whenever you like. Your bookmark is saved so you can continue from this page the next time you visit.'}</article><div class="reader-controls"><button class="secondary" ${l.page<=1?'disabled':''} onclick="page(-1)">← Previous</button><label>Page <input style="width:50px;padding:5px;border:1px solid #ddd;border-radius:4px" aria-label="Page number" type="number" min="1" max="${b.pages}" value="${l.page}" onchange="jump(this.value)"> / ${b.pages}</label><button class="primary" ${l.page>=b.pages?'disabled':''} onclick="page(1)">Next →</button></div></div>`}function jump(n){const b=books.find(b=>b.id===currentBook);state.loans.find(l=>l.id===currentBook).page=Math.max(1,Math.min(b.pages,Number(n)||1));persist();renderReader()}function page(n){jump(state.loans.find(l=>l.id===currentBook).page+n)}
function renderAdmin(){main.innerHTML=`<div class="heading"><div><h1>${view==='Dashboard'?'The library at a glance':view}</h1><p>Keep your collection ready for the next reader.</p></div><button class="secondary" onclick="toggleRole()">View member experience</button></div><div class="stats"><div class="panel">Books in catalog<strong>${books.length}</strong></div><div class="panel">Demo member’s active loans<strong>${state.loans.length}</strong></div><div class="panel">Available digital copies<strong>${books.reduce((n,b)=>n+b.copies,0)}</strong></div></div><div class="section-head"><h2>${view==='Members & loans'?'Current member loans':'Book collection'}</h2><span class="date">Librarian preview · Sample data</span></div><div class="admin-table"><table><thead><tr>${(view==='Members & loans'?['Member','Book','Due date','Progress']:['Title','Author','Category','Available copies']).map(t=>`<th>${t}</th>`).join('')}</tr></thead><tbody>${view==='Members & loans'?state.loans.map(l=>{const b=books.find(b=>b.id===l.id);return `<tr><td>Rin Layheang</td><td>${esc(b.title)}</td><td>${l.due}</td><td>${Math.round(l.page/b.pages*100)}%</td></tr>`}).join(''):books.map(b=>`<tr><td>${esc(b.title)}</td><td>${esc(b.author)}</td><td>${b.category}</td><td>${b.copies}</td></tr>`).join('')}</tbody></table></div><p style="margin-top:20px;font-size:12px">This librarian view previews collection and loan information. Account management, book editing, and uploads will connect to the C++ API.</p>`}
render();document.getElementById('modal').addEventListener('click',e=>{if(e.target===e.currentTarget)e.currentTarget.close()});
</script></body></html>
````

### `jolmerl_frontend/mockups/flows.html`

````html
<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>E-Library · Prototype map</title><link href="https://fonts.googleapis.com/css2?family=Poppins:wght@400;500;600;700&display=swap" rel="stylesheet"><style>*{box-sizing:border-box}body{margin:0;background:#f2f6f8;color:#18343c;font:14px Poppins,sans-serif}header{background:white;padding:28px 5vw;border-bottom:1px solid #dce6e9}h1{margin:0 0 8px;font-size:28px;letter-spacing:-.8px}p{color:#72858b;line-height:1.8;margin:0}button{font:inherit;cursor:pointer}.tabs{display:flex;gap:8px;margin-top:22px}.tabs button{padding:10px 22px;border:1px solid #dbe5e8;border-radius:7px;background:white;color:#55727b}.tabs button.active{background:#167b80;color:white;border-color:#167b80}main{padding:28px 5vw 50px;max-width:1500px;margin:auto}.intro{display:flex;justify-content:space-between;align-items:center;margin-bottom:20px;gap:20px}.intro h2{font-size:20px;margin:0 0 5px}.badge{font-size:11px;background:#e5efef;padding:8px 12px;border-radius:6px;white-space:nowrap}.entry{text-align:center;background:white;border:1px solid #cedfe4;border-radius:10px;padding:20px;max-width:550px;margin:0 auto}.entry strong{display:block;font-size:17px}.entry p{font-size:12px}.arrow{text-align:center;color:#8ba2a9;font-size:24px;line-height:1.4;margin:7px}.hub{background:#183e48;color:white;border:0}.hub p{color:#d0e2e5}.branches{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:22px;position:relative;margin-top:26px;padding-top:22px;border-top:2px solid #c9dce1}.branch{position:relative}.branch:before{content:'';position:absolute;height:22px;width:2px;top:-24px;left:50%;background:#c9dce1}.node{border:1px solid #d3e2e6;background:white;border-radius:10px;padding:19px;min-height:120px}.node h3{font-size:15px;margin:0 0 10px;display:flex;gap:9px;align-items:center}.node h3 span{width:24px;height:24px;border-radius:5px;background:#edf4f5;display:grid;place-items:center;font-size:11px;color:#68858e}.node p{font-size:12px}.node small{display:block;color:#167b80;font-size:11px;margin-top:12px}.node.action{background:#e9f4f2;border-color:#bfdbd5}.node.guard{background:#fffaef;border:1px dashed #d9bc77}.node.guard h3{color:#86652e}.node.guard p{color:#89764f}.detail{padding:14px 18px;background:#e8eff2;border-radius:8px;margin-top:12px;font-size:11px;color:#66818a;line-height:1.8}.rules{margin-top:28px;display:grid;grid-template-columns:1fr 1fr;gap:20px}.rules section{padding:22px;border-radius:10px;background:white;border:1px solid #d9e5e8}.rules h3{font-size:14px;margin:0 0 10px}.rules p{font-size:12px}.legend{display:flex;gap:20px;flex-wrap:wrap;margin:20px 0;font-size:11px;color:#70858b}.legend span:before{content:'';display:inline-block;width:11px;height:11px;background:white;border:1px solid #cadde2;border-radius:3px;margin-right:7px;vertical-align:middle}.legend .green:before{background:#e9f4f2;border-color:#bfdbd5}.legend .gold:before{background:#fffaef;border-color:#d9bc77}.footer{font-size:11px;color:#7d9197;margin-top:24px}button:focus-visible{outline:3px solid #d8aa50;outline-offset:3px}.role-note{margin:18px auto 0;max-width:650px;text-align:center;font-size:11px}.shared{margin-top:30px;padding:22px;border:1px dashed #c6d9df;border-radius:10px}.shared h3{font-size:14px;margin:0 0 10px}.shared p{font-size:12px}@media(max-width:800px){.branches{grid-template-columns:1fr}.branch:before{display:none}.intro{display:block}.badge{display:inline-block;margin-top:10px}.rules{grid-template-columns:1fr}h1{font-size:24px}.tabs button{padding:10px 15px}.branches{border-top:0;padding:0}.branch{border-top:2px solid #c9dce1;padding-top:20px}}</style></head><body><header><h1>E-Library · Prototype map</h1><p>Two roles. One library. Plan the screens and their connections before designing them.</p><div class="tabs" role="tablist"><button id="userTab" role="tab" aria-selected="true" class="active" onclick="show('user')">Member / User</button><button id="adminTab" role="tab" aria-selected="false" onclick="show('admin')">Admin / Librarian</button></div></header><main id="map"></main><script>
const node=(title,body,type='',note='',n='')=>`<div class="node ${type}"><h3>${n?'<span>'+n+'</span>':''}${title}</h3><p>${body}</p>${note?'<small>'+note+'</small>':''}</div>`;const arrow='<div class="arrow" aria-label="leads to">↓</div>';const entry=(title,body,hub=false)=>`<div class="entry ${hub?'hub':''}"><strong>${title}</strong><p>${body}</p></div>`;
function show(role){document.querySelectorAll('[role=tab]').forEach(t=>{const active=t.id===(role==='user'?'userTab':'adminTab');t.classList.toggle('active',active);t.setAttribute('aria-selected',String(active))});document.getElementById('map').innerHTML=role==='user'?user():admin()}
function user(){return `<div class="intro"><div><h2>Member journey</h2><p>Find a book → borrow it → read → return.</p></div><span class="badge">Core screens and borrowing flow</span></div>${entry('Welcome / Sign in','Existing member: sign in · New member: create account')}${arrow}${entry('Create account → Sign in','Register a member account, then enter the library.')}${arrow}${entry('Member home','Continue reading · Discover books · Active loans and due dates',true)}<p class="role-note">Main navigation: Home · Discover · My loans · Favorites · Reading history</p><div class="branches"><div class="branch">${node('Discover / Catalog','Search title, author, or category.<br>Filter category; sort by title, year, or popularity.','','Open any book to see its details.','1')}${arrow}${node('Book details','Cover, title, author, category, year, format, and available copies.<br>Actions: Borrow or Save favorite.','','Already borrowed? Show Continue reading.','2')}${arrow}${node('Borrow eligibility','Is a copy available?<br>Does the member have fewer than 3 active loans?','guard','If blocked: explain the reason and link to My loans.','3')}${arrow}${node('Borrow confirmation','Create a 14-day loan.<br>Show its due date and a clear Read now action.','action','The book also appears in My loans.','4')}</div><div class="branch">${node('My loans','Active borrowed books, due dates, and reading progress.<br>Actions: Read or Return.','','Maximum 3 active loans.','5')}${arrow}${node('E-book reader','TXT or PDF reader with Previous, Next, and Jump to page.<br>Open at the saved bookmark.','action','Only members with an active loan can access the book.','6')}${arrow}${node('Bookmark + History','Save the last page as the member reads.<br>Add the book to recently read history.','','Leaving the reader returns to the member’s shelf.','7')}${arrow}${node('Return book','Confirm return → remove the active loan → release a copy.','','Expired loans auto-return; reading access ends.','8')}</div><div class="branch">${node('Favorites','Books saved for later.<br>Open details, borrow an available book, or remove a favorite.','','Saving a favorite does not borrow a book.','9')}${arrow}${node('Book details','Return to the same details and borrowing flow.','','Use the same screen, rather than a separate version.','2')}<div style="height:24px"></div>${node('Reading history','Recently read books with last-read time.<br>Continue an active loan or open book details.','','Returned book? Borrow again before reading.','10')}</div></div><div class="rules"><section><h3>Important states to design</h3><p>Empty shelf · No search results · No available copies · Borrowing limit reached · Expired loan · Missing book file · Saved bookmark</p></section><section><h3>Account flow</h3><p>Sign in checks the role and routes to Member home or Admin dashboard. Registration creates members. Sign out ends the session and returns to Sign in.</p></section></div>${shared()}${legend()}`}
function admin(){return `<div class="intro"><div><h2>Librarian journey</h2><p>Maintain the collection, manage members, and review library activity.</p></div><span class="badge">Core management + optional reports</span></div>${entry('Sign in','Use the same sign-in screen as members.')}${arrow}${node('Role check','Admin role → Librarian workspace.<br>Member role → Member home.','guard')}${arrow}${entry('Librarian workspace','Book catalog is the default screen. Dashboard and reports are optional.',true)}<p class="role-note">Main navigation: Books · Members · Loans · Reports (optional)</p><div class="branches"><div class="branch">${node('Book catalog','Search and view the collection.<br>Actions: Add book, Edit book, Remove book.','','Show total copies and available copies.','1')}${arrow}${node('Add / Edit book','Title, author, category, year, total copies.<br>Upload TXT/PDF e-book and cover image.','action','Require an e-book file for every catalog book.','2')}${arrow}${node('Validate → Save','Check required fields, supported file types, and copy counts.<br>Save → return to the updated catalog.','guard','Show field errors beside the relevant inputs.','3')}<div class="detail">Remove book → confirmation → updated catalog.<br>Proposed rule: block removal while active loans exist, and explain why.</div></div><div class="branch">${node('Member directory','Search members and open their profile.<br>Show identity and borrowing activity.','','Admins manage members; members cannot access this area.','4')}${arrow}${node('Member details','Member information, active loans, due dates, and reading/loan summary.','','Specific account-management actions still need to be defined.','5')}<div style="height:24px"></div>${node('Loan overview','View member, book, borrow date, due date, and return status.<br>Filter active, returned, or overdue records.','','Auto-return updates expired loans and copy availability.','6')}</div><div class="branch">${node('Dashboard / Reports','Most borrowed books and collection activity.<br>Optional summary counts for books, members, and loans.','','Optional after the core library works.','7')}${arrow}${node('Popular book report','Rank books by borrow count.<br>Open a title to review its catalog details.','','Uses the borrowCount already defined in the proposal.','8')}<div class="detail">Not planned for the core version:<br>Author following, blogs, payments, or book sales. They do not support this project’s main library flow.</div></div></div><div class="rules"><section><h3>Management states to design</h3><p>Empty catalog · Invalid upload · Duplicate or missing fields · Save failure · Delete confirmation · Book with active loans · Member not found</p></section><section><h3>Decisions to settle before final screens</h3><p>Which member-management actions are allowed? Can admins change active loans? What should happen to a removed book’s reading history? Proposed deletion rules should be agreed before implementation.</p></section></div>${shared()}${legend()}`}
function shared(){return `<section class="shared"><h3>Shared navigation and access</h3><p>Sign out returns to Sign in. Restricted screens require a valid session and the correct role. Loading, error, and empty states belong to each screen. This is a planning diagram; prototype demo role switching is not part of the real authentication flow.</p></section>`}function legend(){return `<div class="legend"><span>Screen</span><span class="green">Primary action / reading experience</span><span class="gold">Validation / access rule</span></div><p class="footer">Based on the E-Library project proposal. Optional features and proposed rules are labeled explicitly. Numbered boxes identify screens or steps; repeated numbers refer to the same screen.</p>`}show('user');
</script></body></html>
````

### `jolmerl_frontend/mockups/fonts.html`

````html
<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>E-Library · Pick your font</title><link href="https://fonts.googleapis.com/css2?family=Manrope:wght@400;500;600;700&family=Nunito+Sans:wght@400;500;600;700&family=Outfit:wght@400;500;600;700&family=Plus+Jakarta+Sans:wght@400;500;600;700&family=Poppins:wght@400;500;600;700&family=Sora:wght@400;500;600;700&display=swap" rel="stylesheet"><style>*{box-sizing:border-box}body{margin:0;background:#edf3f5;color:#18343c;font-family:Arial,sans-serif}header{padding:32px 5vw 24px;background:white;border-bottom:1px solid #dce7ea}header h1{font-size:27px;margin:0 0 10px;letter-spacing:-.5px}header p{font-size:14px;color:#657c83;line-height:1.6;margin:0;max-width:700px}.controls{margin-top:20px;display:flex;gap:12px;align-items:center;flex-wrap:wrap}input{padding:12px;border:1px solid #cddcdf;border-radius:7px;max-width:100%;width:350px;font:14px Arial}main{padding:28px 5vw;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:24px}.card{background:white;border:1px solid #d7e5e8;border-radius:12px;overflow:hidden}.label{padding:17px 23px;border-bottom:1px solid #e7eef0;display:flex;justify-content:space-between;align-items:center;font:13px Arial}.label b{font-size:15px}.label span{color:#74888e;font-size:12px}.sample{padding:25px}.sample h2{font-size:28px;font-weight:700;letter-spacing:-.6px;line-height:1.3;margin:0 0 10px}.sample p{font-size:14px;line-height:1.7;color:#71858a;margin:0 0 22px}.nav{display:flex;gap:18px;font-size:12px;color:#5d777f;padding-bottom:20px}.nav strong{color:#167b80}.reading{background:#e8f3f2;border-radius:9px;padding:20px}.reading small{font-size:11px;color:#167b80;font-weight:600}.reading h3{font-size:22px;font-weight:600;margin:8px 0}.reading p{font-size:12px;margin:0 0 14px}.reading button{font-family:inherit;padding:10px 16px;border:0;background:#167b80;color:white;font-size:12px;font-weight:600;border-radius:6px}.meta{display:flex;justify-content:space-between;font-size:11px;color:#70868b;margin-top:15px;gap:10px}.bottom{display:flex;justify-content:space-between;padding:16px 23px;border-top:1px solid #e7eef0;align-items:center;gap:10px}.bottom a{font-size:12px;color:#657c83}.pick{padding:9px 15px;border:1px solid #bed3d6;color:#167b80;background:white;border-radius:6px;cursor:pointer}.pick:hover,.picked .pick{background:#167b80;color:white}.picked{outline:2px solid #167b80}button:focus-visible,a:focus-visible,input:focus-visible{outline:3px solid #dba44a;outline-offset:3px}.status{font-size:12px;color:#657c83}#selection{background:#18343c;color:white;padding:15px 5vw;position:sticky;bottom:0;font:14px/1.6 Arial}#selection[hidden]{display:none}@media(max-width:800px){main{grid-template-columns:1fr}.sample h2{font-size:26px}.label span{max-width:130px;text-align:right;line-height:1.4}}</style></head><body><header><h1>Let’s find E-Library’s voice.</h1><p>Six fonts. The same layout, sizes, and words. Compare the heading, book title, navigation, and button—then choose the one that feels right.</p><div class="controls"><input aria-label="Custom sample heading" placeholder="Try your own heading…" oninput="document.querySelectorAll('.sample h2').forEach(e=>e.textContent=this.value||'Welcome back, Rin.')"><span class="status" id="loading">Loading real font files…</span></div></header><main id="samples"></main><div id="selection" hidden role="status"></div><script>const options=[['Outfit','Rounded geometric'],['Plus Jakarta Sans','Clean and contemporary'],['Manrope','Crisp and understated'],['Poppins','Geometric and friendly'],['Nunito Sans','Soft and approachable'],['Sora','Distinctive and structured']];document.getElementById('samples').innerHTML=options.map(([name,mood],i)=>`<section class="card" id="font${i}"><div class="label"><b>${i+1}. ${name}</b><span>${mood}</span></div><div class="sample" style="font-family:'${name}',sans-serif"><div class="nav"><strong>Home</strong><span>Discover</span><span>My loans</span><span>Favorites</span></div><h2>Welcome back, Rin.</h2><p>Find your next read, or return to a familiar world.</p><div class="reading"><small>Continue reading</small><h3>The Secret Garden</h3><p>Frances Hodgson Burnett</p><button onclick="pick(${i})">Continue reading ↗</button><div class="meta"><span>Page 68 of 180 · 38%</span><span>2 / 3 books borrowed</span></div></div></div><div class="bottom"><a href="https://fonts.google.com/specimen/${name.replaceAll(' ','+')}" target="_blank" rel="noopener">View on Google Fonts</a><button class="pick" onclick="pick(${i})">Choose ${name}</button></div></section>`).join('');function pick(i){document.querySelectorAll('.card').forEach(e=>e.classList.remove('picked'));document.getElementById('font'+i).classList.add('picked');const s=document.getElementById('selection');s.hidden=false;s.textContent=options[i][0]+' selected for comparison. Tell me “'+options[i][0]+'” in chat and I’ll apply it to the E-Library prototype.'}document.fonts.ready.then(()=>{const loaded=options.filter(([n])=>document.fonts.check('400 16px "'+n+'"')).length;document.getElementById('loading').textContent=loaded===6?'All 6 fonts loaded · 400 / 500 / 600 / 700 weights':loaded+' of 6 fonts loaded. Check your connection if samples look alike.'});</script></body></html>
````

---

**End of project context.**

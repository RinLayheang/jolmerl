#include "BookView.h"
#include "TeamApi.h"

#include <algorithm>
#include <cctype>
#include <string>

using namespace std;

// Turn a book into the values a template needs.
crow::json::wvalue bookView(const jolmerl::Book& book)
{
    const string id = to_string(book.getID());
    string fileType = book.getFiletype();
    transform(fileType.begin(), fileType.end(), fileType.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });

    crow::json::wvalue row;
    row["id"] = id;
    row["title"] = book.getTitle();
    row["author"] = book.getAuthor();
    row["category"] = book.getCategory();
    if (book.getYear() != 0)
        row["year"] = book.getYear();
    row["file_type"] = fileType;
    row["description"] = book.getDescrip();
    row["detail_url"] = "/book/" + id;
    row["read_url"] = "/reader/" + id;
    const int views = jolmerl::getBookViews(book.getID());
    row["views"] = views;
    row["views_label"] = to_string(views) + (views == 1 ? " view" : " views");
    // Only the 14 sample books (posted by nobody) have a picture.
    // Added books show their title as a cover.
    if (book.getPostedby() == 0 && book.getID() >= 1 && book.getID() <= 14)
        row["cover_url"] = "/static/img/demo/" + id + ".jpg";
    return row;
}

#pragma once
#include "Library.h"
// Doubly linked list of books; add/find/edit/remove.
// TODO: implement owned nodes with previous/next pointers, head/tail, cleanup,
// and safe empty/single-node operations. Do not substitute std::list.
namespace jolmerl {

Library::~Library()
{
    Node* node = head_;
    while (node != nullptr) {
        Node* next = node->next;  // read it before the node is deleted
        delete node;
        node = next;
    }
}

bool Library::containsId(int id) const noexcept
{
    for (const Node* node = head_; node != nullptr; node = node->next) {
        if (node->book.id() == id) return true;
    }
    return false;
}

bool Library::addBook(const Book& book)
{
    if (containsId(book.id())) return false;

    // If new or the Book copy throws, the list has not been changed yet.
    Node* node = new Node{book, tail_, nullptr};

    if (tail_ == nullptr) {
        head_ = node;        // first book
    } else {
        tail_->next = node;  // link the old tail forward
    }
    tail_ = node;
    ++size_;
    return true;
}

vector<Book> Library::firstToLast() const
{
    vector<Book> result;
    for (const Node* node = head_; node != nullptr; node = node->next) {
        result.push_back(node->book);
    }
    return result;
}

vector<Book> Library::lastToFirst() const
{
    vector<Book> result;
    for (const Node* node = tail_; node != nullptr; node = node->prev) {
        result.push_back(node->book);
    }
    return result;
}

}


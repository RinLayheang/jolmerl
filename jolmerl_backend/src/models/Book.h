#pragma once
#include <string>
namespace jolmerl {
class Book {
private:
    int id_{};
    std::string title_;
    std::string author_;
    std::string filePath_;
public:
    int id() const noexcept { return id_; }
    const std::string& title() const noexcept { return title_; }
    // TODO: define validated construction, metadata access, and editing methods.
};
}

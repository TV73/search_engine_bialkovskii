#include "document.hpp"


Document::Document(): file(""), title(""), content("") {
}


Document::Document(const std::string& file, const std::string& title, const std::string& content): file(file), title(title), content(content) {
}
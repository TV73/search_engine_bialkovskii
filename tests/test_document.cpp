#include "document.hpp"

#include <cassert>

int main() {
    const Document document("pets.csv", "Walk", "The dog walks.");
    assert(document.file == "pets.csv");
    assert(document.title == "Walk");
    assert(document.content == "The dog walks.");
}

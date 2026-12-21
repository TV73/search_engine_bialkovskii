#include "document_reader.hpp"

#include <cassert>
#include <filesystem>
#include <stdexcept>

int main() {
    // Папка data/ рядом с tests/
    const auto data = std::filesystem::path(__FILE__).parent_path().parent_path() / "data";

    for (const char* name : {"pets.csv", "pets.json", "pets.xlsx"}) {
        const auto path = data / name;
        const auto documents = chooseyourReader(path)->read(path);

        assert(documents.size() == 2);
        assert(documents[0].title == "Cat and milk");
        assert(documents[1].title == "Walk");
        assert(documents[1].content ==
               "The dog walks in the yard and the cat watches the dog from the window.");
    }

    bool thrown = false;
    try {
        chooseyourReader("file.txt");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    assert(thrown);
}

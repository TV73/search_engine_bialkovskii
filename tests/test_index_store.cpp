#include "embedding.hpp"
#include "index_store.hpp"

#include <cassert>
#include <filesystem>

int main() {
    // Индекс создаётся скриптом make_index.py
    const auto root = std::filesystem::path(__FILE__).parent_path().parent_path();
    const IndexStore store(root / "data" / "index");
    assert(store.documents().size() == 2);

    const auto neighbors = store.nearest(makeEmbedding({"cat", "milk"}), 1);
    assert(neighbors.size() == 1);
    assert(store.documents()[neighbors[0].document].title == "Cat and milk");
}

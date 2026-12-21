#pragma once

#include "document.hpp"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <unordered_map>
#include <vector>

namespace faiss {
struct Index;
}

struct Neighbor {
    std::size_t document;  // позиция в documents()
    float similarity;
};

// Каталог индекса: index.faiss + documents.json.
class IndexStore {
public:
    explicit IndexStore(const std::filesystem::path& directory);
    ~IndexStore();

    const std::vector<Document>& documents() const;

    std::vector<Neighbor> nearest(const std::vector<float>& query, std::size_t k) const;

    void dump(const std::filesystem::path& path) const;

private:
    std::unique_ptr<faiss::Index> index_;
    std::vector<Document> documents_;
    std::unordered_map<std::int64_t, std::size_t> positionById_;
};

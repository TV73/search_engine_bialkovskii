#include "index_store.hpp"
#include "embedding.hpp"

#include <faiss/Index.h>
#include <faiss/index_io.h>
#include <nlohmann/json.hpp>

#include <algorithm>
#include <fstream>
#include <stdexcept>

IndexStore::IndexStore(const std::filesystem::path& directory) {
    const auto indexPath = directory / "index.faiss";
    const auto documentsPath = directory / "documents.json";

    if (!std::filesystem::is_regular_file(indexPath)) {
        throw std::runtime_error("cannot open " + indexPath.string());
    }
    index_.reset(faiss::read_index(indexPath.string().c_str()));
    if (index_->d != static_cast<int>(kEmbeddingDim)) {
        throw std::runtime_error("index dimension must be 512");
    }

    std::ifstream input(documentsPath);
    if (!input) {
        throw std::runtime_error("cannot open " + documentsPath.string());
    }

    try {
        const auto data = nlohmann::json::parse(input);
        if (!data.is_array()) {
            throw std::runtime_error("documents.json must contain an array");
        }
        for (const auto& item : data) {
            const auto id = item.at("id").get<std::int64_t>();
            if (!positionById_.emplace(id, documents_.size()).second) {
                throw std::runtime_error("duplicate id in documents.json");
            }
            documents_.emplace_back(item.at("file").get<std::string>(),
                                    item.at("title").get<std::string>(),
                                    item.at("content").get<std::string>());
        }
    } catch (const nlohmann::json::exception& error) {
        throw std::runtime_error(documentsPath.string() + ": " + error.what());
    }
}

// Здесь, а не в заголовке: тут тип faiss::Index уже полный.
IndexStore::~IndexStore() = default;

const std::vector<Document>& IndexStore::documents() const {
    return documents_;
}

std::vector<Neighbor> IndexStore::nearest(const std::vector<float>& query, std::size_t k) const {
    if (query.size() != kEmbeddingDim) {
        throw std::invalid_argument("query dimension must be 512");
    }
    k = std::min(k, static_cast<std::size_t>(index_->ntotal));
    if (k == 0) {
        return {};
    }

    std::vector<float> similarities(k);
    std::vector<faiss::idx_t> ids(k);
    index_->search(1, query.data(), static_cast<faiss::idx_t>(k),
                   similarities.data(), ids.data());

    std::vector<Neighbor> result;
    for (std::size_t i = 0; i < k; ++i) {
        if (ids[i] < 0) continue;
        const auto found = positionById_.find(ids[i]);
        if (found == positionById_.end()) {
            throw std::runtime_error("index id is missing in documents.json");
        }
        result.push_back({found->second, similarities[i]});
    }
    return result;
}

void IndexStore::dump(const std::filesystem::path& path) const {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("cannot write " + path.string());
    }
    for (const auto& document : documents_) {
        out << "file: " << document.file << '\n'
            << "content: " << document.content << "\n\n";
    }
    if (!out.flush()) {
        throw std::runtime_error("cannot write " + path.string());
    }
}

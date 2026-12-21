#include "embedding.hpp"

#include <cmath>
#include <cstdint>

namespace {

std::uint64_t fnv1a(const std::string& text) {
    std::uint64_t hash = 0xcbf29ce484222325ULL;
    for (unsigned char byte : text) {
        hash = (hash ^ byte) * 0x100000001b3ULL;
    }
    return hash;
}

void addFeature(std::vector<float>& vector, const std::string& feature) {
    const std::uint64_t hash = fnv1a(feature);
    vector[hash % kEmbeddingDim] += (hash >> 63) ? -1.0f : 1.0f;
}

}  // namespace

std::vector<float> makeEmbedding(const std::vector<std::string>& tokens) {
    std::vector<float> result(kEmbeddingDim, 0.0f);

    for (const auto& token : tokens) {
        addFeature(result, "w:" + token);
        const std::string bounded = "<" + token + ">";
        for (std::size_t i = 0; i + 3 <= bounded.size(); ++i) {
            addFeature(result, "g:" + bounded.substr(i, 3));
        }
    }

    double sum = 0.0;
    for (float x : result) {
        sum += static_cast<double>(x) * x;
    }
    if (sum > 0.0) {
        const double norm = std::sqrt(sum);
        for (float& x : result) {
            x = static_cast<float>(x / norm);
        }
    }
    return result;
}

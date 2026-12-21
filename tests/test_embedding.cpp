#include "embedding.hpp"

#include <cassert>
#include <cmath>

int main() {
    const auto vector = makeEmbedding({"cat"});
    assert(vector.size() == kEmbeddingDim);

    double norm = 0.0;
    for (float x : vector) norm += x * x;
    assert(std::abs(norm - 1.0) < 1e-5);

    for (float x : makeEmbedding({})) assert(x == 0.0f);
}

#pragma once

#include <cstddef>
#include <string>
#include <vector>

constexpr std::size_t kEmbeddingDim = 512;

std::vector<float> makeEmbedding(const std::vector<std::string>& tokens);

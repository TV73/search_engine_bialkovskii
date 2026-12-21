#pragma once

#include <cstddef>
#include <string>
#include <vector>

constexpr std::size_t kEmbeddingDim = 512;

// Строит L2-нормированный вектор по токенам (п. 10.3 задания).
std::vector<float> makeEmbedding(const std::vector<std::string>& tokens);

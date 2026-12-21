#pragma once

#include <string>
#include <vector>

class Tokenizer {
public:
    // Принимает текст и возвращает список отдельных слов.
    std::vector<std::string> tokenize(const std::string& text) const;
};
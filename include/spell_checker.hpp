#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class SpellChecker {
private:
    // ключ — слово, значение — частота встрчаемости;
    std::unordered_map<std::string, std::size_t> dictionary;

    std::size_t levenshteinDistance(
        const std::string& first,
        const std::string& second
    ) const;

public:
    void addWord(
        const std::string& word,
        std::size_t frequency = 1
    );

    // Загружает слова из текстового файла.
    // Каждая строка должна содержать одно слово.
    void loadDictionary(const std::string& path);

    bool contains(const std::string& word) const;

    std::string suggest(
        const std::string& word,
        std::size_t maxDistance = 2
    ) const;

    std::string correct(
        const std::string& word,
        std::size_t maxDistance = 2
    ) const;
};
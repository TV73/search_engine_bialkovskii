#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class SpellChecker {
private:
    // Словарь:
    // ключ — слово,
    // значение — частота слова.
    std::unordered_map<std::string, std::size_t> dictionary;

    // Вычисляет расстояние Левенштейна
    // между двумя словами.
    std::size_t levenshteinDistance(
        const std::string& first,
        const std::string& second
    ) const;

public:
    // Добавляет слово в словарь.
    // Если слово уже есть, увеличивает его частоту.
    void addWord(
        const std::string& word,
        std::size_t frequency = 1
    );

    // Загружает слова из текстового файла.
    // Каждая строка должна содержать одно слово.
    void loadDictionary(const std::string& path);

    // Проверяет, существует ли слово в словаре.
    bool contains(const std::string& word) const;

    // Ищет наиболее подходящее исправление.
    // Возвращает пустую строку, если подходящего слова нет.
    std::string suggest(
        const std::string& word,
        std::size_t maxDistance = 2
    ) const;

    // Возвращает исправленное слово.
    // Если исправление не найдено, возвращает исходное.
    std::string correct(
        const std::string& word,
        std::size_t maxDistance = 2
    ) const;
};
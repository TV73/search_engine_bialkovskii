#pragma once

#include "document.hpp"
#include "spell_checker.hpp"
#include "tokenizer.hpp"

#include <cstddef>
#include <limits>
#include <string>
#include <vector>
#include <optional>
struct ProcessedQuery { //по пользовательскому запорсу
    std::vector<std::string> tokens;    //после исправления
    std::vector<std::string> messages;  //соо о том что исправлено и исключено
};

struct SearchResult { //отдельно по файлику в датабазе
    Document document;
    std::vector<std::size_t> counts;
    std::size_t score = 0; //sum of coutns
    std::size_t totalTokens = 0;
    std::optional<float> similarity;  // cossim только в index
};

struct SearchOutcome {
    ProcessedQuery query;
    std::vector<SearchResult> results; 
};

class SearchEngine {
public:
    SearchEngine(const std::vector<Document>& documents,
                 const Tokenizer& tokenizer,
                 const SpellChecker& spellChecker);

    ProcessedQuery processQuery(const std::string& query) const;

    // Статистика по одному документу
    SearchResult analyze(const Document& document,
                         const std::vector<std::string>& tokens) const;

    SearchOutcome search(
        const std::string& query,
        std::size_t topK = std::numeric_limits<std::size_t>::max()) const;

private:
    const std::vector<Document>& documents_;
    const Tokenizer& tokenizer_;
    const SpellChecker& spellChecker_;
};
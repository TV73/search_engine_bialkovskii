#include "search_engine.hpp"

#include <algorithm>
#include <unordered_set>

SearchEngine::SearchEngine(const std::vector<Document>& documents,
                           const Tokenizer& tokenizer,
                           const SpellChecker& spellChecker)
    : documents_(documents), tokenizer_(tokenizer), spellChecker_(spellChecker) {}

ProcessedQuery SearchEngine::processQuery(const std::string& query) const {
    ProcessedQuery processed;
    std::unordered_set<std::string> seenOriginal;
    std::unordered_set<std::string> seenResult;

    for (const auto& word : tokenizer_.tokenize(query)) {
        if (!seenOriginal.insert(word).second) continue;

        const std::string fixed = spellChecker_.suggest(word);
        if (fixed.empty()) {
            processed.messages.push_back("excluded: " + word);
            continue;
        }
        if (fixed != word) {
            processed.messages.push_back("corrected: " + word + " -> " + fixed);
        }
        if (seenResult.insert(fixed).second) {
            processed.tokens.push_back(fixed);
        } //milq & milc -> milk
    }
    return processed;
}

SearchResult SearchEngine::analyze(const Document& document,
                                   const std::vector<std::string>& tokens) const { //токены запросовские
    const auto words = tokenizer_.tokenize(document.content);

    SearchResult result;
    result.document = document;
    result.totalTokens = words.size();

    for (const auto& token : tokens) {
        const auto count = static_cast<std::size_t>(
            std::count(words.begin(), words.end(), token));
        result.counts.push_back(count);
        result.score += count;
    }
    return result;
}

SearchOutcome SearchEngine::search(const std::string& query, std::size_t topK) const {
    SearchOutcome outcome;
    outcome.query = processQuery(query);

    for (const auto& document : documents_) {
        SearchResult result = analyze(document, outcome.query.tokens);
        if (result.score > 0) {
            outcome.results.push_back(std::move(result));
        }
    }

    std::stable_sort(outcome.results.begin(), outcome.results.end(),
                     [](const SearchResult& a, const SearchResult& b) {
                         return a.score > b.score;
                     }); //stable для детерминированности

    if (outcome.results.size() > topK) {
        outcome.results.resize(topK);
    }
    return outcome;
}
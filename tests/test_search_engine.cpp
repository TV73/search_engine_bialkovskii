#include "search_engine.hpp"

#include <cassert>
#include <vector>

int main() {
    const std::vector<Document> documents{
        {"a.csv", "first", "dog cat"},
        {"a.csv", "cat", "no matches here"},
        {"a.csv", "third", "cat cat milk"},
    };
    const Tokenizer tokenizer;
    SpellChecker checker;
    for (const auto& document : documents) {
        for (const auto& word : tokenizer.tokenize(document.content)) {
            checker.addWord(word);
        }
    }
    const SearchEngine engine(documents, tokenizer, checker);

    const auto outcome = engine.search("Cat cat milc");
    assert(outcome.query.tokens.size() == 2);    // cat, milk
    assert(outcome.query.messages.size() == 1);  // milc -> milk
    assert(outcome.results.size() == 2);         // заголовок не учитывается
    assert(outcome.results[0].document.title == "third");
    assert(outcome.results[0].score == 3);
    assert(outcome.results[0].totalTokens == 3);

    assert(engine.search("cat", 1).results.size() == 1);
}

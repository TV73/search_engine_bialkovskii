#include "cli.hpp"
#include "document_reader.hpp"
#include "embedding.hpp"
#include "index_store.hpp"
#include "result_printer.hpp"
#include "search_engine.hpp"

#include <exception>
#include <iostream>
#include <iterator>

namespace {

void fillDictionary(SpellChecker& checker, const Tokenizer& tokenizer,
                    const std::vector<Document>& documents) {
    for (const auto& document : documents) {
        for (const auto& word : tokenizer.tokenize(document.content)) {
            checker.addWord(word);
        }
    }
}

void runDocsMode(const CliOptions& options) {
    std::vector<Document> documents;
    for (const auto& path : options.docs) {
        auto part = chooseyourReader(path)->read(path);
        documents.insert(documents.end(),
                         std::make_move_iterator(part.begin()),
                         std::make_move_iterator(part.end()));
    }

    const Tokenizer tokenizer;
    SpellChecker checker;
    fillDictionary(checker, tokenizer, documents);

    const SearchEngine engine(documents, tokenizer, checker);
    const SearchOutcome outcome = engine.search(options.query, options.topK);
    ResultPrinter().print(outcome.query, outcome.results);
}

void runIndexMode(const CliOptions& options) {
    const IndexStore store(options.index);

    if (!options.dump.empty()) {
        store.dump(options.dump);
    }
    if (!options.hasQuery) {
        return;
    }

    const Tokenizer tokenizer;
    SpellChecker checker;
    fillDictionary(checker, tokenizer, store.documents());

    const SearchEngine engine(store.documents(), tokenizer, checker);
    const ProcessedQuery query = engine.processQuery(options.query);

    std::vector<SearchResult> results;
    if (!query.tokens.empty()) {
        for (const auto& neighbor : store.nearest(makeEmbedding(query.tokens), options.topK)) {
            SearchResult result = engine.analyze(store.documents()[neighbor.document], query.tokens);
            result.similarity = neighbor.similarity;
            results.push_back(std::move(result));
        }
    }
    ResultPrinter().print(query, results);
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        const CliOptions options = CLI().parseArgs(argc, argv);
        if (options.help) {
            CLI().printHelp();
        } else if (options.index.empty()) {
            runDocsMode(options);
        } else {
            runIndexMode(options);
        }
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}

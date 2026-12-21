#include "result_printer.hpp"

#include <filesystem>
#include <iomanip>

void ResultPrinter::print(const ProcessedQuery& query,
                          const std::vector<SearchResult>& results,
                          std::ostream& out) const {
    for (const auto& message : query.messages) {
        out << message << '\n';
    }

    if (results.empty()) {
        out << "Ничего не нашлось.Wompwomp\n";
        return;
    }

    std::size_t place = 1;
    for (const auto& result : results) {
        const std::filesystem::path file(result.document.file);
        out << place++ << ". " << file.filename().string()
            << " - \"" << result.document.title << "\"\n";

        out << "   ";
        for (std::size_t i = 0; i < query.tokens.size(); ++i) {
            if (i > 0) out << ", ";
            out << query.tokens[i] << ": " << result.counts[i];
        }
        out << '\n';

        const double percent = result.totalTokens == 0
            ? 0.0
            : 100.0 * result.score / result.totalTokens;

        out << "   total: " << result.score << " of " << result.totalTokens
            << " tokens (" << std::fixed << std::setprecision(2) << percent << "%)\n";

        if (result.similarity) {
            out << "   similarity: " << std::setprecision(4) << *result.similarity << '\n';
        }
    }
}
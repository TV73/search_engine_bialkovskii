#include "result_printer.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    ProcessedQuery query;
    query.tokens = {"cat"};

    SearchResult result;
    result.document = Document("data/pets.csv", "Walk", "");
    result.counts = {1};
    result.score = 1;
    result.totalTokens = 15;

    std::ostringstream out;
    ResultPrinter().print(query, {result}, out);
    const std::string text = out.str();

    assert(text.find("pets.csv - \"Walk\"") != std::string::npos);
    assert(text.find("cat: 1") != std::string::npos);
    assert(text.find("1 of 15 tokens (6.67%)") != std::string::npos);
}

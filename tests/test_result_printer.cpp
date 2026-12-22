#undef NDEBUG
#include "result_printer.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    ProcessedQuery query;
    query.tokens = {"cat", "milk"};
    query.messages = {"corrected: milc -> milk"};

    SearchResult result;
    result.document = Document("data/pets.csv", "Walk", "");
    result.counts = {1, 0};
    result.score = 1;
    result.totalTokens = 15;
    result.similarity = 0.5f;

    std::ostringstream out;
    ResultPrinter().print(query, {result}, out);
    const std::string text = out.str();

    assert(text.find("corrected: milc -> milk") < text.find("pets.csv"));
    assert(text.find("pets.csv - \"Walk\"") != std::string::npos);
    assert(text.find("data/") == std::string::npos);
    assert(text.find("cat: 1, milk: 0") != std::string::npos);
    assert(text.find("total: 1 of 15 tokens (6.67%)") != std::string::npos);
    assert(text.find("similarity: 0.5000") != std::string::npos);

    SearchResult empty;
    empty.document = Document("a.csv", "Empty", "");
    empty.counts = {0, 0};
    std::ostringstream out2;
    ResultPrinter().print(query, {empty}, out2);
    assert(out2.str().find("0 of 0 tokens (0.00%)") != std::string::npos);
}
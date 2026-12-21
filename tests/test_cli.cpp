#include "cli.hpp"

#include <cassert>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> args{"search", "--docs", "a.csv", "b.json",
                                  "--query", "cat", "--top", "2"};
    std::vector<char*> argv;
    for (auto& arg : args) {
        argv.push_back(arg.data());
    }

    const auto options = CLI().parseArgs(static_cast<int>(argv.size()), argv.data());
    assert(options.docs.size() == 2);
    assert(options.query == "cat");
    assert(options.topK == 2);
}

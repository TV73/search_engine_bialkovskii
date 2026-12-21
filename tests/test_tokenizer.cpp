#include "tokenizer.hpp"

#include <cassert>
#include <string>
#include <vector>

int main() {
    const Tokenizer tokenizer;
    using Tokens = std::vector<std::string>;

    assert((tokenizer.tokenize("Self-defined, isn't it?") ==
            Tokens{"self", "defined", "isnt", "it"}));
    assert((tokenizer.tokenize("CAT cat's 42") == Tokens{"cat", "cats", "42"}));
    assert(tokenizer.tokenize(" .,!?- ").empty());
}

#include "tokenizer.hpp"
#include <cctype>
std::vector<std::string> Tokenizer::tokenize(const std::string& text) const {
    std::vector<std::string> tokens;
    std::string daWord;
    for (unsigned char c : text) {
        if (std::isalnum(c)) {
            daWord += static_cast<char>(std::tolower(c));
        }
        else if (c == '\'') { //with all my life i hate that this is the apostrophe ooo where is the mistake
            continue;
        }
        else {
            if (daWord != "") {
                tokens.push_back(daWord);
                daWord = "";
            }
        }
    }
    if (daWord != "") {
        tokens.push_back(daWord);
    }
    return tokens;
}
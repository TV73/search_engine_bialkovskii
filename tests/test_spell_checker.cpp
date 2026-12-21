#include "spell_checker.hpp"

#include <cassert>

int main() {
    SpellChecker checker;
    checker.addWord("milk", 3);
    checker.addWord("mild");
    checker.addWord("sitting");

    assert(checker.contains("milk"));
    assert(checker.suggest("milk") == "milk");
    assert(checker.suggest("milc") == "milk");  // побеждает более частое
    assert(checker.suggest("kitten").empty());  // расстояние 3
}

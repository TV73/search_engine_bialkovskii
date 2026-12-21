#include "spell_checker.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>


namespace {

std::string normalizeWord(const std::string& word) { //essentially lower
    std::string result;

    for (unsigned char c : word) {
        result += static_cast<char>(std::tolower(c));
    }

    return result;
}

}



void SpellChecker::addWord(const std::string& word, std::size_t frequency) {
    std::string normalized = normalizeWord(word);

    if (normalized.empty() || frequency == 0) {
        return;
    }

    // очев
    dictionary[normalized] += frequency;
}





bool SpellChecker::contains(const std::string& word) const {

    std::string normalized = normalizeWord(word);

    return dictionary.find(normalized) != dictionary.end();
    //isin
}


std::size_t SpellChecker::levenshteinDistance(const std::string& first, const std::string& second) const {

    const std::size_t n = first.size();
    const std::size_t m = second.size();

    if (n == 0) {
        return m;
    }


    if (m == 0) {
        return n;
    }

    std::vector<std::size_t> previous(m + 1);
    std::vector<std::size_t> current(m + 1);

    //названия строк - то слово, для которого мы ищем соседей. Столбцы - словарные
    for (std::size_t j = 0; j <= m; ++j) {
        previous[j] = j;
    }

    for (std::size_t i = 1; i <= n; ++i) {
        current[0] = i;

        for (std::size_t j = 1; j <= m; ++j) {

            std::size_t cost =
                (first[i - 1] == second[j - 1]) ? 0 : 1;

            std::size_t deletion = previous[j] + 1;

            std::size_t insertion = current[j - 1] + 1;

            std::size_t substitution = previous[j - 1] + cost;

            current[j] = std::min({
                deletion,
                insertion,
                substitution
            });
        }

        previous.swap(current);
    }

    return previous[m];
}



std::string SpellChecker::suggest(const std::string& word, std::size_t maxDistance) const {

    std::string normalized = normalizeWord(word);
    if (contains(normalized)) {
        return normalized;
    }

    std::string bestWord;


    std::size_t bestDistance = maxDistance + 1;

    std::size_t bestFrequency = 0;

    // метод перебора
    for (const auto& entry : dictionary) {

        const std::string& candidate = entry.first;
        std::size_t frequency = entry.second;

        std::size_t lengthDifference = candidate.size() > normalized.size() ? candidate.size() - normalized.size(): normalized.size() - candidate.size();
        //чтобы с супердлинами не страдать
        if (lengthDifference > maxDistance) {
            continue;
        }

       const std::size_t distance = levenshteinDistance(normalized, candidate);
        if (distance > maxDistance) {
            continue;
        }

        const bool better =
            distance < bestDistance ||
            (distance == bestDistance && frequency > bestFrequency) ||
            (distance == bestDistance && frequency == bestFrequency && candidate < bestWord);

        if (better) {
            bestDistance = distance;
            bestFrequency = frequency;
            bestWord = candidate;
        }
    }

    return bestWord;
}



#pragma once

#include "search_engine.hpp"

#include <iostream>
#include <vector>

class ResultPrinter {
public:
    void print(const ProcessedQuery& query,
               const std::vector<SearchResult>& results,
               std::ostream& out = std::cout) const;
};
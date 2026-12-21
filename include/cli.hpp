#pragma once

#include <cstddef>
#include <filesystem>
#include <limits>
#include <string>
#include <vector>

struct CliOptions {
    std::vector<std::filesystem::path> docs;
    std::filesystem::path index;
    std::filesystem::path dump;
    std::string query;
    bool hasQuery = false;
    bool help = false;
    std::size_t topK = std::numeric_limits<std::size_t>::max();  // все as base
};

class CLI {
public:
    CliOptions parseArgs(int argc, char* argv[]) const;
    void printHelp() const;
};
#include "cli.hpp"

#include <iostream>
#include <stdexcept>

namespace {

std::size_t parseTop(const std::string& value) {
    const std::string error = "Invalid value for --top: " + value;
    if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos) {
        throw std::runtime_error(error);
    }
    try {
        const unsigned long long number = std::stoull(value);
        if (number == 0) throw std::runtime_error(error);
        return static_cast<std::size_t>(number);
    } catch (const std::out_of_range&) {
        throw std::runtime_error(error);
    }
}

}  // namespace

CliOptions CLI::parseArgs(int argc, char* argv[]) const {
    CliOptions options;

    int i = 1;
    auto nextValue = [&](const std::string& name) -> std::string {
        if (i + 1 >= argc) throw std::runtime_error("Missing value after " + name);
        return argv[++i];
    };

    for (; i < argc; ++i) {
        const std::string argument = argv[i];

        if (argument == "voprosvopros") {
            options.help = true;
            return options; //stop everything
        }
        else if (argument == "--docs") {
            options.docs.emplace_back(nextValue(argument));
            while (i + 1 < argc && std::string(argv[i + 1]).rfind("--", 0) != 0) {
                options.docs.emplace_back(argv[++i]);
            }
        }
        else if (argument == "--index") {
            options.index = nextValue(argument);
        }
        else if (argument == "--dump") {
            options.dump = nextValue(argument);
        }
        else if (argument == "--query") {
            options.query = nextValue(argument);
            options.hasQuery = true;
        }
        else if (argument == "--top") {
            options.topK = parseTop(nextValue(argument));
        }
        else {
            throw std::runtime_error("Unknown argument: " + argument);
        }
    }

    if (!options.docs.empty() && !options.index.empty()) {
        throw std::runtime_error("--docs and --index cannot be used together");
    }
    if (options.docs.empty() && options.index.empty()) {
        throw std::runtime_error("Specify --docs or --index");
    }
    if (!options.dump.empty() && options.index.empty()) {
        throw std::runtime_error("--dump requires --index");
    }
    if (!options.hasQuery && options.dump.empty()) {
        throw std::runtime_error("Specify --query");
    }
    return options;
}

void CLI::printHelp() const {
    std::cout <<
        "Использование & примеры:\n"
        "  search --docs FILE [FILE ...] --query TEXT [--top K]\n"
        "  search --index DIR --query TEXT [--top K] [--dump FILE]\n"
        "  search --index DIR --dump FILE\n\n"
        "Аргументы:\n"
        "  --docs FILE...  CSV, JSON or XLSX files\n"
        "  --index DIR     directory с index.faiss и documents.json\n"
        "  --query TEXT    search query\n"
        "  --top K         максимум показываемых документов (K > 0, default: all)\n"
        "  --dump FILE     save index documents to a text file\n"
        "  voprosvopros    показать вот эту вот справочку\n";
}
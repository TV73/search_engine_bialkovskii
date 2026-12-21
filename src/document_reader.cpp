#include "document_reader.hpp"

#include <nlohmann/json.hpp>
#include <OpenXLSX.hpp>

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

using json = nlohmann::json;

namespace {
std::string toLower(const std::string& word) {
    std::string result;

    for (unsigned char c : word) {
        result += static_cast<char>(std::tolower(c));
    }

    return result;
}


// Читает одну CSV-запись: она может занимать несколько строк,
// если внутри кавычек есть перенос.
bool readCsvRecord(std::istream& input, std::string& record) {
    if (!std::getline(input, record)) {
        return false;
    }

    std::string next;
    while (std::count(record.begin(), record.end(), '"') % 2 != 0 &&
           std::getline(input, next)) {
        record += '\n' + next;
    }

    if (!record.empty() && record.back() == '\r') {
        record.pop_back();
    }
    return true;
}

std::vector<std::string> parseCsvLine(const std::string& line) {
    std::vector<std::string> values;
    std::string value;
    bool insideQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];

        if (c == '"') {
            if (insideQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                value += '"';
                ++i;
            } else {
                insideQuotes = !insideQuotes;
            }
        } else if (c == ',' && !insideQuotes) {
            values.push_back(value);
            value.clear();
        } else {
            value += c;
        }
    }

    if (insideQuotes) {
        throw std::runtime_error("Факап кавычек csv");
    }

    values.push_back(value);
    return values;
}

std::string cellText(const OpenXLSX::XLCellValue& value) {
    using OpenXLSX::XLValueType;

    switch (value.type()) {
        case XLValueType::String:
            return value.get<std::string>();
        case XLValueType::Integer:
            return std::to_string(value.get<std::int64_t>());
        case XLValueType::Float:
            return std::to_string(value.get<double>());
        default:
            return "";
    }
}

} // namespace


std::vector<Document> JsonReader::read(const std::filesystem::path& path) const {
    std::ifstream input(path);
    if (!input.is_open()) {
        throw std::runtime_error("Не удалось открыть файл " + path.string());
    }

    json data;
    try {
        input >> data;
    } catch (const json::parse_error& error) {
        throw std::runtime_error("Ошибка разбора JSON " + path.string() + ": " + error.what());
    }

    if (!data.is_array()) {
        throw std::runtime_error("JSON: в корне должен быть массив: " + path.string());
    }

    std::vector<Document> documents;

    for (const auto& item : data) {
        if (!item.is_object() || !item.contains("title") || !item.contains("content")) {
            throw std::runtime_error("JSON: нет полей title и content: " + path.string());
        }
        if (!item["title"].is_string() || !item["content"].is_string()) {
            throw std::runtime_error("JSON: title и content должны быть строками: " + path.string());
        }

        documents.emplace_back(path.string(),
                               item["title"].get<std::string>(),
                               item["content"].get<std::string>());
    }

    return documents;
}


std::vector<Document> CsvReader::read(const std::filesystem::path& path) const {
    std::ifstream input(path);
    if (!input.is_open()) {
        throw std::runtime_error("Не удалось открыть файл " + path.string());
    }

    std::string line;
    if (!readCsvRecord(input, line)) {
        throw std::runtime_error("CSV по пути " + path.string() + " пуст");
    }

    const std::vector<std::string> columns = parseCsvLine(line);

    int titleIndex = -1;
    int contentIndex = -1;

    for (std::size_t i = 0; i < columns.size(); ++i) {
        const std::string header = toLower(columns[i]);
        if (header == "title") {
            titleIndex = static_cast<int>(i);
        }
        if (header == "content") {
            contentIndex = static_cast<int>(i);
        }
    }

    if (titleIndex == -1 || contentIndex == -1) {
        throw std::runtime_error("CSV: нет колонок title и content: " + path.string());
    } //it would lowkey be cool to use variable types to determine edgecases, but unfortunately title, not id:(

    std::vector<Document> documents;

    while (readCsvRecord(input, line)) {
        if (line.empty()) {
            continue;
        }

        const std::vector<std::string> values = parseCsvLine(line);

        if (titleIndex >= static_cast<int>(values.size()) ||
            contentIndex >= static_cast<int>(values.size())) {
            throw std::runtime_error("CSV: в строке не хватает колонок: " + path.string());
        }

        documents.emplace_back(path.string(), values[titleIndex], values[contentIndex]);
    }

    return documents;
}


std::vector<Document> ExcelReader::read(const std::filesystem::path& path) const {
    if (!std::filesystem::is_regular_file(path)) {
        throw std::runtime_error("Не удалось открыть файл " + path.string());
    }

    OpenXLSX::XLDocument workbook;
    workbook.open(path.string());

    const auto names = workbook.workbook().worksheetNames();
    auto sheet = workbook.workbook().worksheet(names.at(0));

    std::vector<Document> documents;
    int titleIndex = -1;
    int contentIndex = -1;
    bool isHeader = true;

    for (auto& row : sheet.rows()) {
        const std::vector<OpenXLSX::XLCellValue> values = row.values();

        if (isHeader) {
            for (std::size_t i = 0; i < values.size(); ++i) {
                const std::string header = toLower(cellText(values[i]));
                if (header == "title") {
                    titleIndex = static_cast<int>(i);
                }
                if (header == "content") {
                    contentIndex = static_cast<int>(i);
                }
            }
            if (titleIndex == -1 || contentIndex == -1) {
                break;
            }
            isHeader = false;
            continue;
        }

        auto textAt = [&values](int index) {
            return index < static_cast<int>(values.size()) ? cellText(values[index])
                                                           : std::string();
        };

        const std::string title = textAt(titleIndex);
        const std::string content = textAt(contentIndex);

        if (title.empty() && content.empty()) {
            continue;
        }

        documents.emplace_back(path.string(), title, content);
    }

    if (titleIndex == -1 || contentIndex == -1) {
        throw std::runtime_error("Excel: нет колонок title и content: " + path.string());
    }

    return documents;
}


std::unique_ptr<DocumentReader> chooseyourReader(const std::filesystem::path& path) {
    const std::string extension = toLower(path.extension().string());

    if (extension == ".json") {
        return std::make_unique<JsonReader>();
    }
    if (extension == ".csv") {
        return std::make_unique<CsvReader>();
    }
    if (extension == ".xlsx") {
        return std::make_unique<ExcelReader>();
    }

    throw std::runtime_error("Такого в тз не было - расширение: " + path.string());
}
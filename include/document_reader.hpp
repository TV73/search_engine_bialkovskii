
#pragma once

#include "document.hpp"

#include <filesystem>
#include <memory>
#include <vector>

class DocumentReader {
public:
    virtual ~DocumentReader() = default;
    virtual std::vector<Document> read(const std::filesystem::path& path) const = 0;
};

class JsonReader : public DocumentReader {
public:
    std::vector<Document> read(const std::filesystem::path& path) const override;
};

class CsvReader : public DocumentReader {
public:
    std::vector<Document> read(const std::filesystem::path& path) const override;
};

class ExcelReader : public DocumentReader {
public:
    std::vector<Document> read(const std::filesystem::path& path) const override;
};

std::unique_ptr<DocumentReader> chooseyourReader(const std::filesystem::path& path);

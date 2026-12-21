#pragma once
#include <string>


struct Document {
    // имя файла
    std::string file;

    // заголовок документа
    std::string title;

    // текст документа
    std::string content;

    Document();

    Document(
        const std::string& file,
        const std::string& title,
        const std::string& content
    );
};
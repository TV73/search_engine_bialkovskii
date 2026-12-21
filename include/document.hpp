#pragma once
#include <string>


struct Document {
    // Имя файла, из которого получен документ
    std::string file;

    // Заголовок документа
    std::string title;

    // Основной текст документа
    std::string content;

    // Конструктор без параметров
    Document();

    // Конструктор с параметрами
    Document(
        const std::string& file,
        const std::string& title,
        const std::string& content
    );
};
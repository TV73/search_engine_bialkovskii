search-engine

Консольный поисковик по документам. Читает документы из файлов .json, .csv, .xlsx, находит самые релевантные запросу и показывает статистику по словам запроса. Умеет также искать по эмбеддингу запроса (~~bagofwords via hash).

- Сборка

Нужны: компилятор C++17, CMake 3.15+, git, BLAS и OpenMP (для FAISS).

- Базовое

sudo apt install build-essential cmake git libopenblas-dev libomp-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

Зависимости (OpenXLSX, nlohmann/json, FAISS) скачиваются автоматически.

- Обычный режим (поиск по файлам)

./build/apps/search --docs data/pets.csv data/pets.json data/pets.xlsx --query "cat milk" --top 2

- Режим с эмбеддингами (индекс FAISS)

./build/apps/search --index data/index --query "cat" --top 3

- Выгрузить документы индекса в текстовый файл:

./build/apps/search --index data/index --dump dump.txt

- Справка

./build/apps/search voprosvopros

- Аргументы

--docs FILE [FILE ...]	файлы с документами (один или несколько)
--query "TEXT"	поисковый запрос
--top K	показать не больше K документов (K > 0), по умолчанию все
--index DIR	каталог с индексом FAISS (index.faiss и documents.json)
--dump FILE	выгрузить документы индекса в файл (только вместе с --index)
voprosvopros	показать справку

Нельзя одновременно указывать --docs и --index. Без --query можно запускать только --index вместе с --dump.

При ошибке программа печатает ошибку и завершается с кодом 1.

- Тесты, комманды

cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
ctest --test-dir build-debug --output-on-failure

Тесты собираются только в Debug-сборке.

- Форматы входных файлов

Во всех форматах документ это пара title (название) и content (текст). В одном файле несколько документов. Порядок колонок и полей любой, лишние игнорируются.

- Как устроены форматы файлов?

.csv: первая строка: колонки title и content; каждая следующая строка это документ; значения с запятыми заключаются в двойные кавычки
.xlsx: первый лист; первая строка: колонки title и content; каждая следующая строка это документ
.json: в корне массив объектов с полями title и content

 - Как добавить новый формат?

В include/document_reader.hpp объявить класс <FormatReader>Reader, наследник DocumentReader, с методом read.
В src/document_reader.cpp собственно реализовать куфаук & read: он читает файл и возвращает std::vector<Document> (у каждого документа заполнены путь к файлу, title и content). При проблемах с файлом бросать std::runtime_error для consistency.
В функции chooseyourReader (src/document_reader.cpp) добавить ветку if для нового расширения, возвращающую std::make_unique<<FormatReader>Reader>().

Код поиска, спеллчекера и вывода менять не нужно.

- Как построить тестовый индекс?

Индекс строит скрипт make_index.py (Python, нужны пакеты faiss-cpu и numpy):

Установить зависимости: pip install faiss-cpu numpy.
Запустить скрипт из корня репозитория: python3 make_index.py.
Скрипт читает data/pets.json, строит вектор для каждого документа по правилу из задания (токены, признаки слов и триграмм, хэш FNV-1a, L2-нормировка) и записывает в data/index/ два файла: index.faiss (векторы с id) и documents.json (поля id, file, title, content).

- Проверка с нуля
cd /tmp
rm -rf search-engine-check
git clone https://github.com/TV73/search_engine_bialkovskii.git search-engine-check
cd search-engine-check

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
./build/apps/search --docs data/pets.csv data/pets.json data/pets.xlsx --query "cat milk" --top 2
./build/apps/search --index data/index --query "cat" --top 3
./build/apps/search --help

cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug -j4
ctest --test-dir build-debug --output-on-failure

cd ~/projects/search-engine
pwd
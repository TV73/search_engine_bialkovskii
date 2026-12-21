cmake_minimum_required(VERSION 3.15)
project(search_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

if(MSVC)
    set(PROJECT_WARNINGS /W4 /utf-8)
else()
    set(PROJECT_WARNINGS -Wall -Wextra)
endif()

include(FetchContent)

set(OPENXLSX_CREATE_DOCS OFF)
set(OPENXLSX_BUILD_SAMPLES OFF)
set(OPENXLSX_BUILD_TESTS OFF)
FetchContent_Declare(OpenXLSX
    GIT_REPOSITORY https://github.com/troldal/OpenXLSX.git
    GIT_TAG c1220f3e0dc570f96fae456e69ac2eb13aa65f4d)
FetchContent_Declare(json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3)
set(FAISS_ENABLE_GPU OFF)
set(FAISS_ENABLE_PYTHON OFF)
set(FAISS_ENABLE_EXTRAS OFF)
set(BUILD_TESTING OFF)
FetchContent_Declare(faiss
    GIT_REPOSITORY https://github.com/facebookresearch/faiss.git
    GIT_TAG v1.8.0
    SOURCE_DIR ${CMAKE_BINARY_DIR}/_deps/faiss)
FetchContent_MakeAvailable(OpenXLSX json faiss)

add_library(search_lib
    src/cli.cpp
    src/document.cpp
    src/document_reader.cpp
    src/embedding.cpp
    src/index_store.cpp
    src/result_printer.cpp
    src/search_engine.cpp
    src/spell_checker.cpp
    src/tokenizer.cpp
)
target_include_directories(search_lib PUBLIC include)
target_link_libraries(search_lib PRIVATE OpenXLSX::OpenXLSX nlohmann_json::nlohmann_json faiss)
target_include_directories(search_lib SYSTEM PRIVATE ${CMAKE_BINARY_DIR}/_deps)
target_compile_options(search_lib PRIVATE ${PROJECT_WARNINGS})

add_executable(search apps/main.cpp)
target_link_libraries(search PRIVATE search_lib)
target_compile_options(search PRIVATE ${PROJECT_WARNINGS})
set_target_properties(search PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/apps)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    enable_testing()
    file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/test_*.cpp)
    foreach(source ${TEST_SOURCES})
        get_filename_component(name ${source} NAME_WE)
        add_executable(${name} ${source})
        target_link_libraries(${name} PRIVATE search_lib)
        target_compile_options(${name} PRIVATE ${PROJECT_WARNINGS})
        add_test(NAME ${name} COMMAND ${name})
    endforeach()
endif()

cmake_minimum_required(VERSION 3.12)

project(
    labwork11
    VERSION 1.0
    DESCRIPTION "Simple Full-Text Search Engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)


add_subdirectory(indexing)
add_subdirectory(search_engine)
add_subdirectory(bin)


enable_testing()
add_subdirectory(tests)
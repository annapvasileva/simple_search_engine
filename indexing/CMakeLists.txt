add_library(indexing_lib indexing.cpp)

target_link_libraries(indexing_lib PRIVATE search_engine_lib)

target_include_directories(indexing_lib PUBLIC ${PROJECT_SOURCE_DIR})


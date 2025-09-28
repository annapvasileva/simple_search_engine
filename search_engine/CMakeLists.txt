add_library(search_engine_lib search_engine.cpp)

target_link_libraries(search_engine_lib PRIVATE indexing_lib)

target_include_directories(search_engine_lib PUBLIC ${PROJECT_SOURCE_DIR})

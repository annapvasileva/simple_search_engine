add_executable(indexing main1.cpp)
add_executable(search_engine main2.cpp)

target_link_libraries(indexing PRIVATE indexing_lib search_engine_lib)
target_link_libraries(search_engine PRIVATE search_engine_lib indexing_lib)
target_include_directories(indexing PUBLIC ${PROJECT_SOURCE_DIR})
target_include_directories(search_engine PUBLIC ${PROJECT_SOURCE_DIR})
#include <iostream>
#include <vector>
#include <string>

#include <gtest/gtest.h>

#include "indexing/indexing.h"
#include "search_engine/search_engine.h"

TEST(IndexingTestSuite, SmokeTest) {
    Indexing::Index ind;
    ind.IndexDirectory();
}

TEST(IndexingTestSuite, FailTest) {
    Indexing::Index ind;
    ASSERT_ANY_THROW(ind.IndexDirectory("no_such_directory"));
}

TEST(SearchTestSuite, SmokeTest) {
    Search::FTSearch search_e;
    Search::Response r;
    search_e.Find(r, "add");
}

TEST(SearchTestSuite, FailTest) {
    ASSERT_DEATH(Search::FTSearch search_e("no_such_directory"), "No index file found. Prepare the index for requested directory before requesting.\n");
}

TEST(SearchTestSuite, ValidTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    Search::Response r;
    search_e.Find(r, "enable_testing");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 2);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\test.cpp");
    ASSERT_EQ(docs[1], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\CMakeLists.txt");
}

TEST(SearchTestSuite, AndTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    Search::Response r;
    search_e.Find(r, "enable_testing AND add_executable");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 2);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\test.cpp");
    ASSERT_EQ(docs[1], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\CMakeLists.txt");
}

TEST(SearchTestSuite, And2Test) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "project_source_dir AND add_executable");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\CMakeLists.txt");
}

TEST(SearchTestSuite, UppercaseQueryTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "PROJECT_SOURCE_DIR AND adD_executable");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\CMakeLists.txt");
}

TEST(SearchTestSuite, LowercaseAndTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "PROJECT_SOURCE_DIR and adD_exEcutable");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\CMakeLists.txt");
}

TEST(SearchTestSuite, OrTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "PROJECT_SOURCE_DIR OR FTSearch");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 2);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\main2.cpp");
    ASSERT_EQ(docs[1], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\CMakeLists.txt");
}

TEST(SearchTestSuite, OrAndTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "(PROJECT_SOURCE_DIR OR FTSearch) and string");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\main2.cpp");
}

TEST(SearchTestSuite, AndOrTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "(PROJECT_SOURCE_DIR AND FTSearch) or string");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\main2.cpp");
}

TEST(SearchTestSuite, MultipleAndTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "FTSearch and string and find");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\main2.cpp");
}

TEST(SearchTestSuite, UnnecessaryBracketsTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "(FTSearch and string) and find");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\main2.cpp");
}

TEST(SearchTestSuite, MultipleBracketsTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin");
    Search::Response r;
    search_e.Find(r, "(FTSearch or add_executable) and (find or string)");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 1);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\bin\\main2.cpp");
}

TEST(SearchTestSuite, HarryPotterTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    Search::Response r;
    search_e.Find(r, "Dursley AND director");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 2);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\HarryPotterSorcerersStone.txt");
    ASSERT_EQ(docs[1], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\test.cpp");
}

TEST(SearchTestSuite, BibleTest) {
    Indexing::Index ind("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    ind.IndexDirectory();
    Search::FTSearch search_e("D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests");
    Search::Response r;
    search_e.Find(r, "God AND Moses OR add_executable");

    std::vector<std::string> docs = r.GetDocs();
    ASSERT_EQ(docs.size(), 3);
    ASSERT_EQ(docs[0], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\Bible.txt");
    ASSERT_EQ(docs[1], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\test.cpp");
    ASSERT_EQ(docs[2], "D:\\itmo\\labs\\Programming\\labwork11-annapvasileva\\tests\\CMakeLists.txt");
}

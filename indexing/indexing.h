#pragma once

#include <stdint.h>

#include <iostream>
#include <filesystem>
#include <map>
#include <list>

#include "search_engine/search_engine.h"

const int32_t kNumberOfWordsInBytes = 8;
const int32_t kWordLengthInBytes = 1;
const int32_t kNumberOfFilesInBytes = 2;
const int32_t kPathInBytes = 2;
const int32_t kNumberOfLinesInBytes = 4;
const int32_t kLineInBytes = 4;
const int32_t kByteInBits = 8;


namespace fs = std::filesystem;

namespace Indexing {

class Index {
public:
    friend class Search::FTSearch;

    Index();
    Index(const std::string& dir_path);

    void IndexDirectory(const std::string& dir_path = "");
private:
    std::map<std::string, std::map<std::string, std::list<int32_t> > > index_;
    std::string root_directory_path_ = "D:\\itmo\\labs\\Programming";

    void IndexSubDirectory(const fs::path& cur_dir);
    void IndexFile(const std::string& filename);

    void SaveIndex();
    bool IsWordSymbol(char ch);
    bool IsWord(const std::string& word);

    std::string GenerateFilename();
};

}
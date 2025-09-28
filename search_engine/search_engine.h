#pragma once

#include <stdint.h>

#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <list>
#include <memory>
#include <set>

namespace Search {

const double kK1 = 1.67f;
const double kB = 0.5f;

class Response;

class FTSearch {
public:
    FTSearch(const std::string& dir_path = "D:\\itmo\\labs\\Programming");
    void Find(Response& r, const std::string& query);
    void ChangeDir(const std::string& dir_path);
private:
    std::map<std::string, std::map<std::string, std::list<int32_t> > > index_;
    std::map<std::string, int32_t> words_num_; // number of words in each file
    std::string root_directory_path_ = "D:\\itmo\\labs\\Programming";
    double avgdl_;

    void ParseQuery(std::string q, std::vector<std::string>& res);
    void ParseIndex();
};

class Response {
public:
    friend class FTSearch;

    Response();
    void Display();
    void Clear();
    const std::vector<std::string>& GetDocs();
private:
    std::vector<std::string> docs_;
    std::map<std::string, std::set<uint64_t> > lines_of_docs_;
};
}
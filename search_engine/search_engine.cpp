#include "search_engine.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stack>
#include <queue>
#include <algorithm>
#include <set>
#include <utility>
#include <cmath>

#include "indexing/indexing.h"

Search::FTSearch::FTSearch(const std::string &dir_path) {
    if (!dir_path.empty() && dir_path != "-") {
        root_directory_path_ = dir_path;
    }

    ParseIndex();
}

void Search::FTSearch::Find(Response& r, const std::string &query) {
    r.Clear();

    std::vector<std::string> parsed_query;
    ParseQuery(query, parsed_query);

    std::stack<std::string> st;
    std::queue<std::string> q;
    for (const auto& word : parsed_query) {
        if (word == "(") {
            st.push(word);
        } else if (word == "AND" || word == "OR") {
            if (st.empty() || st.top() == "(") {
                st.push(word);
                continue;
            } else if (st.top() == "OR" && word == "AND") {
                st.push(word);
                continue;
            }

            while (!st.empty() && !((st.top() == "OR" && word == "AND" || st.top() == "("))) {
                q.push(st.top());
                st.pop();
            }
            st.push(word);
        } else if (word == ")") {
            while(st.top() != "(") {
                if (st.empty()) {
                    std::cerr << "Incorrect format of the query\n";
                    exit(1);
                }
                q.push(st.top());
                st.pop();
            }
            st.pop();
        } else {
            q.push(word);
        }
    }

    while (!st.empty()) {
        q.push(st.top());
        st.pop();
    }

    std::set<std::string> valid_docs;
    std::set<std::string> result;
    std::vector<std::string> query_words;
    bool first_time = true;
    while (!q.empty()) {
        if (q.front() == "AND") {
            if (first_time) {
                std::string first = st.top();
                st.pop();
                first_time = false;
                for (const auto& w : index_[first]) {
                    valid_docs.insert(w.first);
                }
            }
            std::string second = st.top();
            st.pop();

            for (const auto& w : index_[second]) {
                if (valid_docs.contains(w.first)) {
                    result.insert(w.first);
                }
            }
            
            valid_docs = std::move(result);
            result.clear();
        } else if (q.front() == "OR") {
            if (first_time) {
                std::string first = st.top();
                st.pop();
                first_time = false;
                for (const auto& w : index_[first]) {
                    valid_docs.insert(w.first);
                }
            }
            std::string second = st.top();
            st.pop();
            for (const auto& w : index_[second]) {
                valid_docs.insert(w.first);
            }
        } else {
            st.push(q.front());
            if (first_time && q.size() == 1) {
                first_time = false;
                for (const auto& w : index_[q.front()]) {
                    valid_docs.insert(w.first);
                }
            }
            query_words.push_back(q.front());
        }
        q.pop();
    }

    std::set<std::pair<double, std::string> > ranged_docs;
    std::map<std::string, std::set<uint64_t> > lines_of_docs;
    double score;
    double tf_idf;
    for (const auto& doc : valid_docs) {
        score = 0;
        
        for (auto& word : query_words) {
            if (!index_[word].contains(doc)) {
                continue;
            }
            lines_of_docs[doc].insert(index_[word][doc].cbegin(), index_[word][doc].cend());
            double f = index_[word][doc].size();
            double D = words_num_.size();
            double n_q_i = index_[word].size();
            tf_idf = f / words_num_[doc] * std::log((D - n_q_i + 0.5f) / (n_q_i + 0.5f) + 1.0f);
            score += tf_idf * (f * (kK1 + 1.0f)) / (f + kK1 * (1 - kB + kB * double(words_num_[doc]) / avgdl_));
        }
        ranged_docs.insert(std::make_pair(score, doc));
    }

    for (const auto& doc : ranged_docs) {
        r.docs_.push_back(doc.second);
    }
    r.lines_of_docs_ = std::move(lines_of_docs);
}

void Search::FTSearch::ChangeDir(const std::string &dir_path) {
    root_directory_path_ = dir_path;
    index_.clear();

    ParseIndex();
}

void Search::FTSearch::ParseQuery(std::string q, std::vector<std::string>& res) {
    std::stringstream ss(q);
    for (std::string word; std::getline(ss, word, ' ');) {
        if (word == "AND" || word == "OR") {
            res.push_back(word);
            continue;
        } else if (word == "and" || word == "or") {
            if (res.empty()
                || res[res.size() - 1] == "AND"
                || res[res.size() - 1] == "OR") {
                res.push_back(word);
                continue;
            }
            std::transform(word.begin(), word.end(), word.begin(), [](unsigned char ch){return toupper(ch);});
            res.push_back(word);
            continue;
        }
        if (word[0] == '(') {
            res.push_back("(");
            word.erase(word.begin());
        }
        if (word[word.size() - 1] == ')') {
            word.erase(word.end() - 1);
            std::transform(word.begin(), word.end(), word.begin(), [](unsigned char ch){return tolower(ch);});
            res.push_back(word);
            res.push_back(")");
        } else {
            std::transform(word.begin(), word.end(), word.begin(), [](unsigned char ch){return tolower(ch);});
            res.push_back(word);
        }
    }
}

void Search::FTSearch::ParseIndex() {
    Indexing::Index ind(root_directory_path_);
    std::string filename = ind.GenerateFilename();

    std::ifstream index_file;
    index_file.open(filename, std::ios::binary);

    if (!index_file.good()) {
        std::cerr << "No index file found. Prepare the index for requested directory before requesting.\n";
        exit(1);
    }

    std::size_t words_amount = 0;
    uint8_t* byte = new uint8_t[1];
    for (int32_t i = 0; i < kNumberOfWordsInBytes; ++i) {
        index_file.read(reinterpret_cast<char*>(byte), 1);
        words_amount += uint64_t(byte[0]) << (kByteInBits * i);
    }
    
    for (int32_t i = 0; i < words_amount; ++i) {
        int32_t cur_word_length = 0;
        for (int32_t j = 0; j < kWordLengthInBytes; ++j) {
            index_file.read(reinterpret_cast<char*>(byte), 1);
            cur_word_length += uint64_t(byte[0]) << (kByteInBits * j);
        }
        
        char* cur_word = new char[cur_word_length + 1];
        index_file.read(cur_word, cur_word_length);
        cur_word[cur_word_length] = '\0';
        
        int32_t number_of_files = 0;
        for (int32_t j = 0; j < kNumberOfFilesInBytes; ++j) {
            index_file.read(reinterpret_cast<char*>(byte), 1);
            number_of_files += uint64_t(byte[0]) << (kByteInBits * j);
        }
        
        for (int j = 0; j < number_of_files; ++j) {
            int32_t path_length = 0;
            for (int32_t k = 0; k < kPathInBytes; ++k) {
                index_file.read(reinterpret_cast<char*>(byte), 1);
                path_length += uint64_t(byte[0]) << (kByteInBits * k);
            }
            
            char* cur_path = new char[path_length + 1];
            index_file.read(cur_path, path_length);
            cur_path[path_length] = '\0';
            
            int32_t number_of_lines = 0;
            for (int32_t k = 0; k < kNumberOfLinesInBytes; ++k) {
                index_file.read(reinterpret_cast<char*>(byte), 1);
                number_of_lines += uint64_t(byte[0]) << (kByteInBits * k);
            }

            for (int32_t k = 0; k < number_of_lines; ++k) {
                uint32_t cur_number = 0;
                for (int32_t l = 0; l < kLineInBytes; ++l) {
                    index_file.read(reinterpret_cast<char*>(byte), 1);
                    cur_number += uint32_t(byte[0]) << (kByteInBits * l);
                }
                
                index_[cur_word][cur_path].push_back(cur_number);
            }

            delete[] cur_path;
        }


        delete[] cur_word;
    }
    
    delete[] byte;

    for (auto& word : index_) { 
        for (auto& doc : word.second) {
            words_num_[doc.first] += doc.second.size();
        }
    }

    for (auto& word : words_num_) {
        avgdl_ += word.second;
    }
    avgdl_ /= words_num_.size();
}

Search::Response::Response() = default;

void Search::Response::Display() {
    std::cout << "Matches were found in " << docs_.size() << " documents";
    if (docs_.size()) {
        std::cout << ":\n";
    } else {
        std::cout << ".\n";

        return;
    }

    int32_t i = 1;
    for (const auto& doc : docs_) {
        std::cout << i << ".\n";
        std::cout << "\tFile name: " << doc << "\n";
        std::cout << "\tLines: ";
        for (auto num : lines_of_docs_[doc]) {
            std::cout << num << " ";
        }
        std::cout << "\n";
        ++i;
    }
}

void Search::Response::Clear() {
    docs_.clear();
    lines_of_docs_.clear();
}

const std::vector<std::string>& Search::Response::GetDocs() {
    return docs_;
}

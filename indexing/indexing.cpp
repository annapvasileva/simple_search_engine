#include "indexing.h"

#include <filesystem>
#include <fstream>
#include <cctype>
#include <algorithm>

namespace fs = std::filesystem;

Indexing::Index::Index() = default;

Indexing::Index::Index(const std::string &dir_path)
    : root_directory_path_(dir_path)
{}

void Indexing::Index::IndexDirectory(const std::string &dir_path) {
    if (!dir_path.empty()) {
        root_directory_path_ = dir_path;
    }

    IndexSubDirectory(root_directory_path_);
    SaveIndex();
}

void Indexing::Index::IndexSubDirectory(const fs::path &cur_dir) {
    for (const auto& entry : fs::directory_iterator(cur_dir)) {
        std::string object_name = entry.path().filename().string();
        if (entry.is_directory()) {
            if (object_name[0] == '.' || object_name == "build") {
                continue;
            }
            IndexSubDirectory(entry);
        } else if (entry.is_regular_file() && !object_name.ends_with("_index.bin")) {
            IndexFile(entry.path().string());
        } else {
            std::cerr << "Failed to determine this object\'s category: " << object_name << "\n";
            exit(1);
        }
    }
}

void Indexing::Index::IndexFile(const std::string &filename) {
    std::ifstream file;
    file.open(filename);

    if (!file.good()) {
        std::cerr << "Failed to open file " << filename << "\n";
        exit(1);
    }

    int32_t cur_line = 1;
    for (std::string line; std::getline(file, line, '\n'); ++cur_line) {
        std::string word;
        for (char ch : line) {
            if (IsWordSymbol(ch)) {
                word.push_back(tolower(ch));
            } else if (!word.empty() && IsWord(word)) {
                index_[word][filename].push_back(cur_line);
                word.clear();
            } else {
                word.clear();
            }
        }
        if (!word.empty() && IsWord(word)) {
            index_[word][filename].push_back(cur_line);
        }
    }

}

void Indexing::Index::SaveIndex() {
    std::string filename = GenerateFilename();
    std::ofstream output;
    output.open(filename, std::ios::binary);

    // (little endian)
    std::size_t num_of_words = index_.size();
    uint8_t* num_of_words_in_bytes = new uint8_t[kNumberOfWordsInBytes];
    for (int32_t i = 0; i < kNumberOfWordsInBytes; ++i) {
        num_of_words_in_bytes[i] = num_of_words & ((1 << kByteInBits) - 1);
        num_of_words >>= kByteInBits;
    }
    output.write(reinterpret_cast<char*>(num_of_words_in_bytes), kNumberOfWordsInBytes);

    uint8_t* word_in_bytes = new uint8_t[kWordLengthInBytes];
    uint8_t* num_of_files_in_bytes = new uint8_t[kNumberOfFilesInBytes];
    uint8_t* path_in_bytes = new uint8_t[kPathInBytes];
    uint8_t* line_number_in_bytes = new uint8_t[kNumberOfLinesInBytes];
    uint8_t* number = new uint8_t[kLineInBytes];
    for (const auto & word : index_) {
        std::size_t cur_word_length = word.first.size();
        for (int32_t i = 0; i < kWordLengthInBytes; ++i) {
            word_in_bytes[i] = cur_word_length & ((1 << kByteInBits) - 1);
            cur_word_length >>= kByteInBits;
        }
        output.write(reinterpret_cast<char*>(word_in_bytes), kWordLengthInBytes);
        output.write(word.first.c_str(), word.first.size());

        uint32_t num_of_files = word.second.size();
        for (int32_t i = 0; i < kNumberOfFilesInBytes; ++i) {
            num_of_files_in_bytes[i] = num_of_files & ((1 << kByteInBits) - 1);
            num_of_files >>= kByteInBits;
        }
        output.write(reinterpret_cast<char*>(num_of_files_in_bytes), kNumberOfFilesInBytes);

        for (const auto& file : word.second) {
            uint32_t path_length = file.first.size();
            for (int32_t i = 0; i < kPathInBytes; ++i) {
                path_in_bytes[i] = path_length & ((1 << kByteInBits) - 1);
                path_length >>= kByteInBits;
            }
            output.write(reinterpret_cast<char*>(path_in_bytes), kPathInBytes);
            output.write(file.first.c_str(), file.first.size());

            std::size_t number_of_lines = file.second.size();
            for (int32_t i = 0; i < kNumberOfLinesInBytes; ++i) {
                line_number_in_bytes[i] = number_of_lines & ((1 << kByteInBits) - 1);
                number_of_lines >>= kByteInBits;
            }
            output.write(reinterpret_cast<char*>(line_number_in_bytes), kNumberOfLinesInBytes);

            for (uint32_t num : file.second) {
                uint32_t copy_num = num;
                for (int32_t i = 0; i < kLineInBytes; ++i) {
                    number[i] = copy_num & ((1 << kByteInBits) - 1);
                    copy_num >>= kByteInBits;
                }
                output.write(reinterpret_cast<char*>(number), kLineInBytes);
            }
        }
    }

    delete[] num_of_words_in_bytes;
    delete[] word_in_bytes;
    delete[] num_of_files_in_bytes;
    delete[] path_in_bytes;
    delete[] line_number_in_bytes;
}

bool Indexing::Index::IsWordSymbol(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_' || (ch >= '0' && ch <= '9');
}

bool Indexing::Index::IsWord(const std::string &word) {
    if (std::all_of(word.begin(), word.end(), ::isdigit) || word.empty()) {
        return false;
    }

    if (std::all_of(word.begin(), word.end(), [](char ch) {return ch == '_';})) {
        return false;
    }

    if (word[0] >= '0' && word[0] <= '9') {
        return false;
    }

    return true;
}

std::string Indexing::Index::GenerateFilename() {
    std::string filename = "";
    for (int32_t i = 0; i < root_directory_path_.size(); ++i) {
        if (root_directory_path_[i] == '\\') {
            filename.push_back('_');
        } else if (root_directory_path_[i] == ':') {
            filename.push_back('c');
        } else {
            filename.push_back(root_directory_path_[i]);
        }
    }
    filename += "_index.bin";

    return filename;
}

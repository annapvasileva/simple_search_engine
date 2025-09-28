#include <iostream>

#include "indexing/indexing.h"

int main(int argc, char** argv) {
    if (argc > 2) {
        std::cerr << "Too many arguments. Indexing takes at most one argument: directory or file path\n";
        
        return 1;
    }
    if (argc == 1) {
        Indexing::Index index;
        index.IndexDirectory();
    } else {
        Indexing::Index index(argv[1]);
        index.IndexDirectory();
    }
}
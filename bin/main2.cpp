#include <iostream>
#include <string>

#include "search_engine/search_engine.h"

int main(int argc, char** argv) {
    std::cout << "Enter the path to the search directory (or type \'-\' to use the default one): ";
    std::string dir_path;
    std::cin >> dir_path;
    std::cin.ignore(1);

    Search::FTSearch search_e = Search::FTSearch(dir_path);
    
    std::string req;
    Search::Response r;
    while (true) {
        std::cout << "Enter your request (to exit type \"q\"): ";
        std::getline(std::cin, req);
        if (req == "q") {
            break;
        }
        search_e.Find(r, req);
        r.Display();
    }
}
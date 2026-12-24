#include <iostream>
#include "inverted_index.hpp"

int main() {
    InvertedIndex index;

    index.addDocument(0, "int main return");
    index.addDocument(1, "int sum return");
    index.addDocument(2, "void print sum");

    std::string query;

    std::cout << "Enter search token: ";
    std::cin >> query;

    auto results = index.search(query);

    if (results.empty()) {
        std::cout << "No matching documents found\n";
    }
    else {
        std::cout << "Matching documents: ";

        for (int id : results) {
            std::cout << id << " ";
        }

        std::cout << std::endl;
    }

    return 0;
}
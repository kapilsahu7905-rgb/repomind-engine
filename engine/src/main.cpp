#include "inverted_index.hpp"
#include <iomanip>
#include <iostream>

int main(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "ranked";
    if (argc > 2 || (mode != "ranked" && mode != "and" && mode != "or")) {
        std::cerr << "Usage: repomind [ranked|and|or]\n";
        return 1;
    }
    InvertedIndex index;
    index.addDocument(0, "int main return");
    index.addDocument(1, "int sum return");
    index.addDocument(2, "void print sum");

    std::string query;
    std::cout << "Enter query: ";
    if (!std::getline(std::cin, query)) return 0;
    if (mode == "ranked") {
        auto hits = index.searchRanked(query);
        if (hits.empty()) std::cout << "No matching documents found\n";
        for (auto hit : hits)
            std::cout << "Document " << hit.docId << "  score "
                      << std::fixed << std::setprecision(6) << hit.score << '\n';
    } else {
        auto ids = mode == "and" ? index.searchAND(query) : index.searchOR(query);
        if (ids.empty()) std::cout << "No matching documents found\n";
        for (int id : ids) std::cout << "Document " << id << '\n';
    }
}

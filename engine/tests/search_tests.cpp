#include "inverted_index.hpp"
#include "tokenizer.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>

#define CHECK(expr) do { if (!(expr)) { std::cerr << "Failed: " #expr "\n"; return 1; } } while (false)

bool same(std::vector<int> ids, const std::vector<int>& expected) {
    std::sort(ids.begin(), ids.end());
    return ids == expected;
}

int main() {
    CHECK(tokenize(" x_1;; 42") == std::vector<std::string>({"x_1", "42"}));
    InvertedIndex idx;
    CHECK(idx.searchRanked("x").empty());
    CHECK(idx.idf("x") == 0);
    idx.addDocument(0, "int sum return");
    idx.addDocument(1, "int sum sum sum return");
    idx.addDocument(2, "void print sum sum");
    CHECK(same(idx.search("sum"), {0, 1, 2}));
    CHECK(same(idx.searchAND("int sum"), {0, 1}));
    CHECK(same(idx.searchOR("int print"), {0, 1, 2}));
    CHECK(idx.searchAND("int missing").empty());
    CHECK(idx.searchAND("").empty());
    CHECK(idx.searchRanked(";;").empty());
    CHECK(idx.tf("sum", 1) == 0.6);
    CHECK(idx.tf("sum", 99) == 0);
    CHECK(idx.idf("sum") == 1);
    CHECK(std::abs(idx.idf("print") - (1 + std::log(2.0))) < 1e-12);
    auto hits = idx.searchRanked("sum sum missing");
    CHECK(hits.size() == 3 && hits[0].docId == 1 && hits[1].docId == 2 && hits[2].docId == 0);
    CHECK(hits[0].score == 0.6);
    hits = idx.searchRanked("sum print");
    CHECK(hits.size() == 3 && hits[0].docId == 2);
    CHECK(std::abs(hits[0].score - (0.5 + 0.25 * (1 + std::log(2.0)))) < 1e-12);
    idx.addDocument(2, "int sum return");
    CHECK(idx.search("print").empty());
    hits = idx.searchRanked("sum");
    CHECK(hits.size() == 3 && hits[1].docId == 0 && hits[2].docId == 2);
    idx.addDocument(1, "");
    CHECK(idx.tf("sum", 1) == 0);
    CHECK(same(idx.search("sum"), {0, 2}));
}

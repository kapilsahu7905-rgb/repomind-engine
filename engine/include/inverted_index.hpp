#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <cstddef>

struct SearchResult {
    int docId;
    double score;
};

class InvertedIndex {
private:
    std::unordered_map<std::string, std::unordered_map<int, std::size_t>> index;
    std::unordered_map<int, std::size_t> lengths;

public:
    void addDocument(int docId, const std::string& text);

    std::vector<int> search(const std::string& token) const;

    std::vector<int> searchOR(const std::string& query) const;

    std::vector<int> searchAND(const std::string& query) const;
    double tf(const std::string& token, int docId) const;
    double idf(const std::string& token) const;
    std::vector<SearchResult> searchRanked(const std::string& query) const;
};
#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class InvertedIndex {
private:
    std::unordered_map<std::string, std::unordered_set<int>> index;

public:
    void addDocument(int docId, const std::string& text);

    std::vector<int> search(const std::string& token) const;

    std::vector<int> searchOR(const std::string& query) const;

    std::vector<int> searchAND(const std::string& query) const;
};
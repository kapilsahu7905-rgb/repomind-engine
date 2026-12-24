#include "inverted_index.hpp"
#include "tokenizer.hpp"

void InvertedIndex::addDocument(int docId, const std::string& text) {
    std::vector<std::string> tokens = tokenize(text);

    for (const auto& token : tokens) {
        index[token].insert(docId);
    }
}

std::vector<int> InvertedIndex::search(const std::string& token) const {
    auto it = index.find(token);

    if (it == index.end()) {
        return {};
    }

    return std::vector<int>(it->second.begin(), it->second.end());
}

std::vector<int> InvertedIndex::searchOR(const std::string& query) const {
    auto tokens = tokenize(query);

    std::unordered_set<int> results;

    for (const auto& token : tokens) {
        auto documents = search(token);

        for (int id : documents) {
            results.insert(id);
        }
    }

    return std::vector<int>(results.begin(), results.end());
}

std::vector<int> InvertedIndex::searchAND(const std::string& query) const {
    auto tokens = tokenize(query);

    if (tokens.empty()) {
        return {};
    }

    auto first = search(tokens[0]);

    std::unordered_set<int> results(first.begin(), first.end());

    for (int i = 1; i < tokens.size(); i++) {
        auto documents = search(tokens[i]);

        std::unordered_set<int> intersection;

        for (int id : documents) {
            if (results.find(id) != results.end()) {
                intersection.insert(id);
            }
        }

        results = std::move(intersection);

        if (results.empty()) {
            return {};
        }
    }

    return std::vector<int>(results.begin(), results.end());
}
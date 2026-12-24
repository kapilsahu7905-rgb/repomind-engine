#include "inverted_index.hpp"
#include "tokenizer.hpp"
#include <algorithm>
#include <cmath>
#include <utility>
#include <unordered_set>

void InvertedIndex::addDocument(int docId, const std::string& text) {
    std::vector<std::string> tokens = tokenize(text);
    if (lengths.count(docId)) {
        for (auto it = index.begin(); it != index.end();) {
            it->second.erase(docId);
            if (it->second.empty()) it = index.erase(it);
            else ++it;
        }
    }
    lengths[docId] = tokens.size();

    for (const auto& token : tokens) {
        ++index[token][docId];
    }
}

std::vector<int> InvertedIndex::search(const std::string& token) const {
    auto it = index.find(token);

    if (it == index.end()) {
        return {};
    }

    std::vector<int> ids;
    for (const auto& entry : it->second) ids.push_back(entry.first);
    return ids;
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

    for (std::size_t i = 1; i < tokens.size(); i++) {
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

double InvertedIndex::tf(const std::string& token, int docId) const {
    auto term = index.find(token);
    if (term == index.end()) return 0.0;
    auto doc = term->second.find(docId);
    if (doc == term->second.end()) return 0.0;
    return static_cast<double>(doc->second) / lengths.at(docId);
}

double InvertedIndex::idf(const std::string& token) const {
    auto term = index.find(token);
    if (term == index.end()) return 0.0;
    // Smoothing keeps terms shared by all documents searchable.
    return 1.0 + std::log((1.0 + lengths.size()) / (1.0 + term->second.size()));
}

std::vector<SearchResult> InvertedIndex::searchRanked(const std::string& query) const {
    std::unordered_set<std::string> seen;
    std::unordered_map<int, double> scores;
    for (const auto& token : tokenize(query)) {
        if (!seen.insert(token).second) continue;
        auto term = index.find(token);
        if (term == index.end()) continue;
        const double weight = idf(token);
        for (const auto& [id, count] : term->second) {
            scores[id] += weight * (static_cast<double>(count) / lengths.at(id));
        }
    }
    std::vector<SearchResult> results;
    for (const auto& [id, score] : scores) results.push_back({id, score});
    std::sort(results.begin(), results.end(), [](const auto& a, const auto& b) {
        if (a.score == b.score) return a.docId < b.docId;
        return a.score > b.score;
    });
    return results;
}

#include "tokenizer.hpp"
#include <cctype>

std::vector<std::string> tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::string current = "";

    for (unsigned char ch : text) {
        if (std::isalnum(ch) || ch == '_') {
            current += ch;
        }
        else if (!current.empty()) {
            tokens.push_back(current);
            current.clear();
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}
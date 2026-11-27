#include "mathlang/lexer.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace mathlang {
namespace {

const std::vector<std::string> keywords = {"ADD", "SUB", "MUL", "DIV", "PRINT", "ANS"};
const std::vector<char> operators = {'=', '+', '-', '*', '/'};

} // namespace

bool isKeyword(const std::string& word) {
    return std::find(keywords.begin(), keywords.end(), word) != keywords.end();
}

bool isOperator(const std::string& word) {
    return word.length() == 1 &&
           std::find(operators.begin(), operators.end(), word[0]) != operators.end();
}

bool isInteger(const std::string& word) {
    return !word.empty() &&
           std::all_of(word.begin(), word.end(), ::isdigit);
}

bool isDecimal(const std::string& word) {
    const int dotCount = static_cast<int>(std::count(word.begin(), word.end(), '.'));
    if (dotCount != 1) return false;

    for (char c : word) {
        if (!std::isdigit(c) && c != '.') return false;
    }
    return true;
}

TokenType getTokenType(const std::string& word) {
    if (isKeyword(word)) return TokenType::Keyword;
    else if (isInteger(word)) return TokenType::Integer;
    else if (isDecimal(word)) return TokenType::Decimal;
    else if (isOperator(word)) return TokenType::Operator;
    else if (std::isalpha(word[0])) return TokenType::Identifier;
    else return TokenType::Other;
}

std::string tokenLabel(TokenType type) {
    switch (type) {
        case TokenType::Keyword: return "keyword";
        case TokenType::Identifier: return "identifier";
        case TokenType::Integer: return "integer";
        case TokenType::Decimal: return "decimal number";
        case TokenType::Operator: return "operator";
        default: return "other";
    }
}

std::vector<std::string> tokenize(const std::string& line) {
    std::stringstream stream(line);
    std::vector<std::string> tokens;
    std::string word;

    while (stream >> word) {
        tokens.push_back(word);
    }

    return tokens;
}

} // namespace mathlang

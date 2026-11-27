#pragma once

#include <string>
#include <vector>

namespace mathlang {

enum class TokenType {
    Keyword,
    Identifier,
    Integer,
    Decimal,
    Operator,
    Other
};

bool isKeyword(const std::string& word);
bool isOperator(const std::string& word);
bool isInteger(const std::string& word);
bool isDecimal(const std::string& word);
TokenType getTokenType(const std::string& word);
std::string tokenLabel(TokenType type);
std::vector<std::string> tokenize(const std::string& line);

} // namespace mathlang

#include "mathlang/interpreter.hpp"

#include <iomanip>
#include <iostream>

#include "mathlang/lexer.hpp"

namespace mathlang {

void Interpreter::execute(const std::vector<std::string> &statements) {

	for (const auto &statement : statements) {
		executeStatement(statement);
	}

	std::cout << "\nOUTPUT RESULT\n";
	printResults(statements);
}

void Interpreter::executeStatement(const std::string &statement) {
	const std::vector<std::string> tokens = tokenize(statement);
	if (tokens.empty())
		return;

	// Assignment
	if (tokens.size() == 3 &&
		getTokenType(tokens[0]) == TokenType::Identifier && tokens[1] == "=" &&
		(isInteger(tokens[2]) || isDecimal(tokens[2]) || tokens[2] == "ANS")) {

		const double value = (tokens[2] == "ANS") ? ans_ : std::stod(tokens[2]);
		variables_[tokens[0]] = value;
	}
	// Operation (ADD, SUB, etc.)
	else if (tokens.size() == 3 && isKeyword(tokens[0]) &&
			 getTokenType(tokens[1]) == TokenType::Identifier &&
			 getTokenType(tokens[2]) == TokenType::Identifier) {

		const std::string &op = tokens[0];
		const double a = variables_[tokens[1]];
		const double b = variables_[tokens[2]];

		if (op == "ADD")
			ans_ = a + b;
		else if (op == "SUB")
			ans_ = a - b;
		else if (op == "MUL")
			ans_ = a * b;
		else if (op == "DIV")
			ans_ = (b != 0) ? a / b : 0;
	}
	// Print
	else if (tokens.size() == 2 && tokens[0] == "PRINT" &&
			 getTokenType(tokens[1]) == TokenType::Identifier) {
		return;
	} else {
		std::cerr << "Error: Invalid statement: " << statement << "\n";
	}
}

void Interpreter::printResults(
	const std::vector<std::string> &statements) const {
	for (const auto &statement : statements) {
		const std::vector<std::string> tokens = tokenize(statement);
		if (tokens.empty())
			continue;

		if (tokens[0] == "PRINT" && tokens.size() == 2) {
			const std::string &varName = tokens[1];
			const auto variable = variables_.find(varName);

			if (variable != variables_.end()) {
				const double value = variable->second;
				if (value == static_cast<int>(value))
					std::cout << static_cast<int>(value) << "\n";
				else
					std::cout << std::fixed << std::setprecision(2) << value
							  << "\n";
			} else {
				std::cout << "0\n";
			}
		}
	}
}

} // namespace mathlang

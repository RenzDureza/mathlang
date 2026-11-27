#include "mathlang/compiler.hpp"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "mathlang/interpreter.hpp"

namespace mathlang {

int compileFile(const std::string &inputPath) {
	std::ifstream inputFile(inputPath);

	if (!inputFile) {
		std::cerr << "Error: Could not open " << inputPath << "\n";
		return 1;
	}

	std::vector<std::string> statements;
	std::string line;

	// Read lines from the file
	while (std::getline(inputFile, line)) {
		if (line == "End Input Code")
			break;
		if (!line.empty())
			statements.push_back(line);
	}

	Interpreter interpreter;
	interpreter.execute(statements);
	return 0;
}

} // namespace mathlang

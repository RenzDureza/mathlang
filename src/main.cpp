#include <iostream>

#include "mathlang/compiler.hpp"

int main(int argc, char *argv[]) {
	if (argc != 2) {
		std::cerr << "Usage: mathlang <input-file>\n";
		return 2;
	}

	return mathlang::compileFile(argv[1]);
}

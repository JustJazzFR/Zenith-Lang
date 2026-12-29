// ________ ________
// |       \|       \|‾‾‾‾‾‾‾||‾‾‾|     |‾‾‾‾‾‾‾‾||‾‾‾‾‾‾‾‾||‾‾‾‾‾‾‾‾‾‾|    / \
// |   |   ||    ___||       ||   |     |   |‾‾‾‾ |  |‾‾‾‾‾ ‾‾‾‾|  |‾‾‾    |   |
// |    ___||   |    |   |   ||   |     |    ‾‾‾‾||  |          |  |       | | |
// |   |	|   |	 |       ||   |__|‾||   |==== |  |_____     |  |       | | |
// |   |	|   |    |       |\        /|________||________|    |__|       | | |
// ‾‾‾‾‾    ‾‾‾‾‾    ‾‾‾‾‾‾‾‾‾ ‾‾‾‾‾‾‾‾                                    | | |
// 		|‾‾‾‾‾‾‾‾‾‾||‾‾‾‾‾‾‾‾‾||‾‾\  |‾||‾‾||‾‾‾‾‾‾‾‾‾‾||‾‾|   |‾‾|        | | |
// 	    ‾‾‾‾‾‾‾/  / |   |‾‾‾‾‾ |   \ | ||  |‾‾‾‾|  |‾‾‾ |  |___|  |        | | |
//  		/  /    |    ‾‾‾‾‾||    \| ||  |    |  |    |         |     ===========
//       /  /_____  |   |‾‾‾‾‾ |  |\ \ ||  |    |  |    |  |‾‾‾|  |         |||
//     |__________| |____=====||__| \__||__|    |__|    |__|   |__|         \ /
//
//
// Copyright © 2026 JustJazzFR. All rights reserved.
// 
// This WHOLE project is distributed under both MIT and Apache 2.0 licenses.
// Modify and distribute to your leisure, just follow the license you choose to
// adhere to. Feel free to contribute in any way under the licenses.
//
// This software is distributed AS IS with no warranties attached at all.


//another test
#include <iostream>
#include <sstream>
#include <fstream>
#include "../../src/parsing/headers/zthLexer.hpp"
#include "../../src/parsing/headers/zthParser.hpp"

int main(int argc, char* argv[]) {
	if(argc < 2){ std::cerr << "Usage: zenith <filename.zth>" << std::endl; return 1; }

	std::ifstream zthFile(argv[1]);
	if(!zthFile.is_open()) {
		std::cerr << "Failed to open file: " << argv[1] << "(Either the file doesn't exist or something bad has happened)" << std::endl;
		return 1;
	}
	std::string file = argv[1];
	if(!zenith::isZth(file)) {
		std::cerr << "Invalid file extension: " << file << ". Expected <filename.zth>" << std::endl;
		return 1;
	}


	std::stringstream buf;
	buf << zthFile.rdbuf();
	std::string zenithSourceCode = buf.str();
	//the test...
	auto zthTokens = zenith::tokenize(zenithSourceCode);
	zenith::ZthParser zthParser(zthTokens);
	auto trees = zthParser.parsePrgm();
	for(auto tree : trees) {
		zenith::printAST(tree);
		std::cout << "----\n";
	}
}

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

// LEXER IMPL. ofc, for tokenizations.
// Code (for coding ahh)
// Written by @JustJazzFR

#include "../headers/zthLexer.hpp"
#include <iostream>
#include <unordered_set>
#include <cctype>

//Tokenize the source code :D
std::vector<zenith::Token> zenith::tokenize(const std::string& source) {
	std::vector<Token> tokens;
	int i = 0;
	while(i < source.length()) {
		char c = source[i];
		if(isspace(c)) {
			i++;
			continue;
		}
		//comments
		if (c == '/' && i + 1 < source.length() && source[i + 1] == '/') {
            i += 2;
            while (i < source.length() && source[i] != '\n') i++;
            continue;
        }
		// Block comments: /* ... */
        if (c == '/' && i + 1 < source.size() && source[i + 1] == '*') {
            i += 2;
            while (i + 1 < source.length() && !(source[i] == '*' && source[i + 1] == '/')) {
                i++;
            }
            if (i + 1 < source.length()) i += 2;
            continue;
        }

		//KEYWORDS/IDENTIFIERS
		if(isalpha(c) || c == '_') {
			std::string word;

			while(i < source.length() && (isalnum(static_cast<unsigned char>(source[i])) || source[i] == '_')) {
				word += source[i];
				i++;
			}

			if(isKeyword(word)) {
				tokens.push_back({KEYWORD, word});
			} else if (word == "nil") {
				tokens.push_back({NILVALUE, word});
			} else {
				tokens.push_back({IDENTIFIER, word});
			}

			continue;
		}

		//NUMBERS
		if(isdigit(c)) {
			std::string num;
			bool is_a_float = false;

			while(i < source.length()) {
				char cur = source[i];
				if(std::isdigit(static_cast<unsigned char>(cur))) {
					num += cur;
					i++;
				} else if(cur == '.' && !is_a_float) {
					is_a_float = true;
					num += cur;
					i++;
				} else {
					break;
				}

			}

			tokens.push_back({NUMBER, num});
			continue;
		}

		//STRINGS
		if(c == '"') {
			i++;
			std::string str;

			while(i < source.length() && source[i] != '"') {
				str += source[i];
				i++;
			}
			i++;
			tokens.push_back({STRING, str});
			continue;
		}
		//multi character operatrs
		if(i + 1 < source.length()) {
			std::string op = source.substr(i, 2);
			if(ops2.find(op) != ops2.end()) {
				tokens.push_back({OPERATOR, op});
				i += 2;
				continue;
			}
		}
		//single character operators
		if(ops1.find(c) != ops1.end()) {
			tokens.push_back({OPERATOR, std::string(1, c)});
			i++;
			continue;
		}

		//SYMBOLS
		if(symbols.find(c) != symbols.end()) {
			tokens.push_back({SYMBOL, std::string(1, c)});
			i++;
			continue;
		}

		//unknown character
		std::cerr << "Unknown character: " << c << std::endl;
		i++;

	}

	tokens.push_back({END, ""});
	return tokens;
}
//Tokens to strings
std::string zenith::tokenToString(TokenType t) {
	switch(t) {
		case IDENTIFIER: return "IDENTIFIER";
		case NUMBER: return "NUMBER";
		case STRING: return "STRING";
		case KEYWORD: return "KEYWORD";
		case OPERATOR: return "OPERATOR";
		case NILVALUE: return "NILVALUE";
		case SYMBOL: return "SYMBOL";
		case END: return "END";
		default: return "UNKNOWN";
	}
}
//print tokens
void zenith::printTokens(const std::vector<zenith::Token>& tokens) {
	for(const auto& t : tokens) {
		std::cout << "Type: " << tokenToString(t.type) << " | Value: " << t.value << std::endl;
	}
}
//chek if keyword
bool zenith::isKeyword(const std::string& word) {
    return keywords.find(word) != keywords.end()? true : false;
}
//check for .zth file extension
bool zenith::isZth(const std::string& file) {
	if(file.length() < 4) return false;
	return file.substr(file.length() - 7) == ".zenith";
}

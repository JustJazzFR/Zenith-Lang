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


// THE lexer header file. This is ofc responsible for tokenizations.
#pragma once

#include <string>
#include <vector>
#include <unordered_set>

namespace zenith {
	//Token types
	enum TokenType {
		IDENTIFIER,
		NUMBER,
		KEYWORD,
		SYMBOL,
		OPERATOR,
		STRING,
		NILVALUE,
		END
	};

	//token
	struct Token {
		TokenType type;
		std::string value;
	};

	//Zenith Keywords
	const std::unordered_set<std::string> keywords = { //unordered set cuz has find function.
		"struct", "fnt", "pub", "priv", "ret", "emit", "enum", "union",
		"end", "linked", "extern", "test", "catch", "clear", "in", "deferred",
		"catch", "if", "elif", "else", "for", "while", "do", "req",
		"new", "inherits", "defl", "switch", "case", "interface",//defl stands for default btw
		"end", "break", "skip", "to", "pkg", "nil", "free", "linkable"
	};
	//operators
	const std::unordered_set<std::string> ops2 = {
		"->", "=>", "&&", "||", "==", "+=", "-=", "*=", "/=",
		"!=", ">=", "<=", "++", "--", "~>", "!!", ">>", "<<", "::"
	};
	const std::unordered_set<char> ops1 = {
		'+', '-', '*', '/', '=', ':', '@', '<', '>', '!', '$', '%', '&', '~', '^', '#'
	};
	//symbols
	const std::unordered_set<char> symbols = {
		'(', ')', '[', ']', ';', ',', '|', '{', '}'
	};
	//check if keyword
	bool isKeyword(const std::string& word);
	//Tokenization
	std::vector<Token> tokenize(const std::string& source);
	//Tokens to strings
	std::string tokenToString(TokenType t);
	//print tokens
	void printTokens(const std::vector<Token>& tokens);
	//check for .zth file extension
	bool isZth(const std::string& file);
}

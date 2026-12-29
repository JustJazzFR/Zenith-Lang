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


//parser header file
#pragma once

#include <string>
#include <vector>
#include "zthLexer.hpp"

namespace zenith {
	enum DeclType {
		STACK_VAL__,
		HEAP_VAL__,
		PTR_VAL__,
		ZEROED_VAL__,
		NIL_VAL__,
	};

	enum CVA { // contiguous variable assignment types (::)
		STRUCT_T__,
		UNION_T__,
		ENUM_T__,
		ANON_STRUCT_T__,
	};
	// nodes
	struct Expr {
		virtual ~Expr() = default;
	};

	struct NumExpr : Expr {
		std::string value;
		NumExpr(const std::string& val);
	};

	struct VarExpr : Expr {
		std::string name;
		VarExpr(const std::string& n);
	};

	struct AssignExpr : Expr {
		std::string op;
		Expr* target;
		Expr* value;

		AssignExpr(const std::string& o, Expr* t, Expr* v);
	};

	struct BinExpr : Expr { //binary expressions
		std::string op;
		Expr* left;
		Expr* right;

		BinExpr(const std::string& o, Expr* l, Expr* r);
	};

	// struct VarAssignExpr : Expr {
	// 	std::string name;
	// 	std::string op;
	// 	Expr* value;
	// 	VarAssignExpr(const std::string& n, const std::string& o, Expr* v);
	// };

	struct MemberExpr : Expr {
		Expr* obj; //parent struct
		std::vector<std::string> modifiers;
		std::string member;

		MemberExpr(Expr* o, const std::vector<std::string>& ms, const std::string& m);
	};

	struct FunctionCallExpr : Expr {
		Expr* callsite;
		std::vector<Expr*> args;

		FunctionCallExpr(Expr* c, const std::vector<Expr*>& a);
	};

	struct FunctionDeclExpr : Expr {
		std::string name;
		std::vector<Expr*> params;
		Expr* rettype;
		
		FunctionDeclExpr(const std::string& n, const std::vector<Expr*>& p, Expr* r);
	};

	struct IndxExpr : Expr {
		Expr* arr;
		Expr* indx;

		IndxExpr(Expr* a, Expr* i);
	};

	struct VarDeclExpr : Expr {
		std::string name;
		std::string type;
		Expr* value;
		DeclType kind;
		VarDeclExpr(const std::string& n, const std::string& t, Expr* v, DeclType k);
	};

	struct UnaryExpr : Expr {
	    std::string op;
		Expr* operand;

		UnaryExpr(const std::string& op, Expr* o);
	};

	struct ModifierExpr : Expr {
		std::string name;
		std::vector<Expr*> args;

		ModifierExpr(const std::string& n, const std::vector<Expr*>& a);
	};
	
	class ZthParser {
		std::vector<Token> tokens_;
		size_t pos_ = 0;
	public:
		// constructor
		ZthParser(const std::vector<Token>& t);

		//checker stuf aaaa
		Token& current();
		void next(size_t offset);
		//precedence
		int getPrec(const std::string& op);
		//peeking & checks
		Token& peek(size_t offset = 1);
		bool check4decl();
		//parsing
		Expr* parseGeneric();
		Expr* parseStatement();
		Expr* parseBinRHS(int exprPrec, Expr* left);
		Expr* parseExpr();
		Expr* parseAssign();
		std::string parseType();
		Expr* parseVarAssign();
		Expr* parsePostfix();
		Expr* parseUnary();
		Expr* parseVarDecl();
		Expr* parseModifer();
		std::vector<Expr*> parsePrgm();
	};

	void printAST(Expr* expr, int indent = 0);
}

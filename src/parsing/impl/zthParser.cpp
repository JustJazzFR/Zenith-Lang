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

// PARSER IMPL
// Written by @JustJazzFR

#include "../headers/zthParser.hpp"
#include "../headers/zthLexer.hpp"
#include <iostream>
#include <string>
#include <vector>

//node constructors
// also make the smart pointer types these: Strong<T> (unique), Co<T> (shared) Weak<T> (weak) w idea tho right? admit the idea is tuff.
zenith::NumExpr::NumExpr(const std::string& val) : value(val) {}
zenith::VarExpr::VarExpr(const std::string& n) : name(n) {}
zenith::AssignExpr::AssignExpr(const std::string& o, Expr* t, Expr* v) : op(o), target(t), value(v) {}
zenith::BinExpr::BinExpr(const std::string& o, Expr* l, Expr* r) : op(o), left(l), right(r) {}
// zenith::VarAssignExpr::VarAssignExpr(const std::string& n, const std::string& o, Expr* v) : name(n), op(o), value(v) {}
zenith::VarDeclExpr::VarDeclExpr(const std::string& n, const std::string& t, Expr* v, DeclType k) : name(n), type(t), value(v) , kind(k) {}
zenith::MemberExpr::MemberExpr(Expr* o, const std::vector<std::string>& ms, const std::string& m) : obj(o), modifiers(ms), member(m) {}
zenith::FunctionCallExpr::FunctionCallExpr(Expr* c, const std::vector<Expr*>& a) : callsite(c), args(a) {}
zenith::FunctionDeclExpr::FunctionDeclExpr(const std::string& n, const std::vector<Expr*>& p, Expr* r) : name(n), params(p), rettype(r) {}
zenith::IndxExpr::IndxExpr(Expr* a, Expr* i) : arr(a), indx(i) {};
zenith::UnaryExpr::UnaryExpr(const std::string& op, Expr* o) : op(op), operand(o) {}
zenith::ModifierExpr::ModifierExpr(const std::string& n, const std::vector<Expr*>& a) : name(n), args(a) {}

//parser constructor
zenith::ZthParser::ZthParser(const std::vector<Token>& t) : tokens_(t) {}
//parser functions
zenith::Token& zenith::ZthParser::current() {
	if(pos_ >= tokens_.size()) return tokens_.back();
	return tokens_[pos_];
}
//next
void zenith::ZthParser::next(size_t offset) { if(pos_ + offset < tokens_.size()) pos_ += offset; }

int zenith::ZthParser::getPrec(const std::string& op) { //get precedence, helps determine order
	if (op == "||") return 1;
   	if (op == "&&") return 2;
   	if (op == "==" || op == "!=") return 3;
   	if (op == "<" || op == ">" || op == "<=" || op == ">=") return 4;
   	if (op == "+" || op == "-") return 5;
   	if (op == "*" || op == "/" || op == "%") return 6;
   	return -1;
}
// peek helper to look ahead w/out consuming tokens
zenith::Token& zenith::ZthParser::peek(size_t offset) {
	if(pos_ + offset >= tokens_.size()) return tokens_.back();
	return tokens_[pos_ + offset];
}
//check if the expression is a variable declaration or a < or > expression
bool zenith::ZthParser::check4decl() {
	if(current().type != IDENTIFIER) return false;
	if(!(peek().type == OPERATOR && peek().value == "<")) return false;

	size_t save = pos_;
	next(2);

	std::string type = parseType();
	if(type.empty()) {
		pos_ = save;
		return false;
	}

	if(!(current().type == OPERATOR && current().value == ">")) {
		pos_ = save;
		return false;
	}
	next(1);

	bool result = (
		current().type == OPERATOR && (
			current().value == "=" || current().value == "->" || current().value == "=>"
		)
	) || (
		current().type == SYMBOL && (
			current().value == ";" || current().value == ","
		)
	);

	pos_ = save;
	return result;
}

// ----------- PARSING ----------- //
// ----------- PARSING ----------- //
// ----------- PARSING ----------- //

// parse numbers and variables, and some expressions, sounds pretty generic right?
zenith::Expr* zenith::ZthParser::parseGeneric() {
	Token& tok = current();

	if(tok.type == NUMBER) {
		next(1);
		return new NumExpr(tok.value);
	}
	if(tok.type == IDENTIFIER) {
		next(1);
		return new VarExpr(tok.value);
	}
	if(tok.type == SYMBOL && tok.value == "(") {
		next(1);
		Expr* expr = parseExpr();

		if(current().type == SYMBOL && current().value == ")") {
			next(1);
		} else {
			std::cout << "Expected ')' after expression. Got: " << current().value << std::endl;
			return nullptr;
		}
		return expr;
	}
	std::cerr << "Unexpected token: " << tok.value << std::endl;
	return nullptr;
}

zenith::Expr* zenith::ZthParser::parseStatement() {
	if(check4decl())
		return parseVarDecl();
	return parseAssign();
}
std::string zenith::ZthParser::parseType() {
    std::string type;

    //infer type
    if(current().type == OPERATOR && current().value == "?") {
        next(1);
        return "?"; // inferred type is literally '?', lilke '?' is the type.
    }

    // base type
    if (current().type == IDENTIFIER || current().type == KEYWORD) {
        type = current().value;
        next(1);
    } else {
        std::cerr << "Expected type name. Got: " << current().value << std::endl;
        return "";
    }
    //Generic args
    if(current().type == OPERATOR && current().value == "<") {
    	next(1);
    	type += "<";

     	for(;;) {
      		std::string generic = parseType();
        	if(generic.empty()) return "";
         	type += generic;

          	if(current().type == SYMBOL && current().value == ",") {
           		type += ",";
             	next(1);
              	continue;
           	}
           	break;
        }
      	if(current().type != OPERATOR || current().value != ">") {
       		std::cerr << "Error: expected '>' in type declaration.";
         	return "";
       	}
       	type += ">";
        next(1);
    }
    // handle pointers: *, **, ***
    while (current().type == OPERATOR && current().value == "*") {
        type += "*";
        next(1);
    }

    // handle arrays: []
    if (current().type == SYMBOL && current().value == "[") {
        next(1);
        if (current().type == SYMBOL && current().value == "]") {
            type += "[]";
            next(1);
        } else {
            std::cerr << "Expected ']' in array type declaration\n";
            return "";
        }
    }

    return type;
}
//parse variable declaration
zenith::Expr* zenith::ZthParser::parseVarDecl() {
	if(current().type != IDENTIFIER) return nullptr;

	std::string name = current().value;
	next(1);

	if(!(current().type == OPERATOR && current().value == "<")) return nullptr;
	next(1);

	std::string type = parseType();
	if(type.empty()) return nullptr;

	if(!(current().type == OPERATOR && current().value == ">")) {
		std::cerr << "Expected '>' after type in variable declaration" << std::endl;
		return nullptr;
	}
	next(1);

	if(current().type == OPERATOR && current().value == "=") {
		next(1);
		Expr* value = parseExpr();
		if(!value) return nullptr;

		return new VarDeclExpr(name, type, value, STACK_VAL__);
	} else if(current().type == OPERATOR && current().value == "->") {
		next(1);
		Expr* value = parseExpr();
		if(!value) return nullptr;

		return new VarDeclExpr(name, type, value, PTR_VAL__);
	} else if(current().type == OPERATOR && current().value == "=>") {
		next(1);
		Expr* value = parseExpr();
		if(!value) return nullptr;

		return new VarDeclExpr(name, type, value, HEAP_VAL__);
	} else if(current().type == SYMBOL && current().value == ";") {
		return new VarDeclExpr(name, type, nullptr, ZEROED_VAL__); // zeroed out by default unless nil
	}
	return nullptr;
}

//parse binary right-hand side
zenith::Expr* zenith::ZthParser::parseBinRHS(int exprPrec, Expr* left) {
	while(true) {
		if(current().type != OPERATOR) return left;

		std::string op = current().value;
		int tokPrec = getPrec(op);
		if(tokPrec < exprPrec) return left;
		next(1);

		Expr* right = parseUnary();
		if(!right) return nullptr;

		if(current().type == OPERATOR) {
			int nxtPrec = getPrec(current().value);
			if(tokPrec < nxtPrec) {
				right = parseBinRHS(tokPrec + 1, right);
					if(!right) return nullptr;
			}
		}
		left = new BinExpr(op, left, right);
	}
}
//parse expression
zenith::Expr* zenith::ZthParser::parseExpr() {
	Expr* left = parseUnary();
	if(!left) return nullptr;

	return parseBinRHS(0, left);
}
//assignment
zenith::Expr* zenith::ZthParser::parseAssign() {
	Expr* tgt = parseExpr();
	if(!tgt) return nullptr;

	if(current().type == OPERATOR && (
		current().value == "=" ||
		current().value == "->" ||
		current().value == "=>" ))
	{
		std::string op = current().value;
		next(1);

		Expr* value = parseAssign();
		if(!value) return nullptr;

		return new AssignExpr(op, tgt, value);
	}
	return tgt;
}
//variable assgignment (maybe uncomment, idk)
// zenith::Expr* zenith::ZthParser::parseVarAssign() {
// 	if(current().type != IDENTIFIER) return nullptr;
// 	std::string name = current().value;
// 	next();
//
// 	if(!(current().type == OPERATOR && current().value == "<")) return nullptr;
// 	next();
//
// 	std::string type = parseType();
// 	if(type.empty()) return nullptr;
//
// 	if(!(current().type == OPERATOR && current().value == ">")) {
// 		std::cerr << "Expected '>' after type, got " << current().value << std::endl;
// 		return nullptr;
// 	}
// 	next();
//
// 	Expr* value = nullptr;
// 	if(current().type == OPERATOR && current().value == "=") {
// 		next();
// 		value = parseExpr();
// 	}
//
// 	return new VarAssignExpr(name, type, value);
// }

zenith::Expr* zenith::ZthParser::parsePostfix(){
    Expr* expr = parseGeneric();
    if(!expr) return nullptr;

    for(;;) {
        // MEMBER ACCESS PARSING YESSSAH!
        if(current().type == OPERATOR && current().value == ":") {
            next(1);
            // CHECK FOR MODIFIERS (the $ thingy)
        	std::vector<std::string> modifiers; //could be empty.
            while(current().type == OPERATOR && current().value == "$") {
            	next(1);
				
				if(current().type != IDENTIFIER) {
					std::cerr << "Expected modifier name (prefixed with $). Got: " << current().value << std::endl;
					return nullptr;
				}
				modifiers.push_back(current().value);
				next(1);
            }
            if(current().type != IDENTIFIER) {
                std::cerr << "Expected member identifier or modifier. Got: " << current().value << std::endl;
                return nullptr;
            }
            std::string member = current().value; // should just be empty string if modifier doesn't carry value
			next(1);

            expr = new MemberExpr(expr, modifiers, member);
        } else if(current().type == SYMBOL && current().value == "[") { // ARRAY INDEXING.
            next(1);

            Expr* index = parseExpr();
            if(!index) return nullptr;

            if(current().type != SYMBOL || current().value != "]") {
                std::cerr << "Expected a ']' in array indexing. Got: " << current().value << std::endl;
                return nullptr;
            }
            next(1);

            expr = new IndxExpr(expr, index);
        } else if(current().type == SYMBOL && current().value == "(") { // FUNCTION CALLING
            next(1);

            std::vector<Expr*> args;

            while(!(current().type == SYMBOL && current().value == ")")) {
                Expr* arg = parseExpr();
                if(!arg) return nullptr;

                args.push_back(arg);

                if(current().type == SYMBOL && current().value == ",")
                    next(1);
                else
                    break;
            }

            if(current().type != SYMBOL || current().value != ")") {
                std::cerr << "Expected closing ) in function call. Got: " << current().value << std::endl;
                return nullptr;
            }

            next(1);
            expr = new FunctionCallExpr(expr, args);
        } else {
            break;
        }
    }
    return expr;
}

zenith::Expr* zenith::ZthParser::parseUnary() {
    if(current().type == OPERATOR) {
        std::string op = current().value;
        if(op == "*" ||
           op == "@" ||
           op == "!" ||
           op == "-" ||
           op == "++" ||
           op == "--" ||
           op == "+"
        ) {
            next(1);
            Expr* operand = parseUnary();
            if(!operand) return nullptr;

            return new UnaryExpr(op, operand);
        }
    }
    return parsePostfix();
}

zenith::Expr* zenith::ZthParser::parseModifer() {
	if(current().type != OPERATOR || current().value != "$") {
		std::cerr << "Expected prefixing '$' in modifier declaration. Got: "
				  << current().value << std::endl;
		return nullptr;
	}
	next(1);

	if(current().type != IDENTIFIER) {
		std::cerr << "Expected identifer after '$' near: "
			      << current().value << std::endl;
		return nullptr;
	}
	std::string name = current().value;
	next(1);

	std::vector<Expr*> args; // optional params, could be $mod or $mod(params)

	if(current().type == SYMBOL && current().value == "(") {
		next(1);

		while(!(current().type == SYMBOL && current().value == ")")) {
			Expr* arg = parseExpr();
			if(!arg) return nullptr;

			args.push_back(arg);

			if(current().type == SYMBOL && current().value == ",") {
				next(1);
			} else break;
		}

		if(current().type != SYMBOL || current().value != ")") {
			std::cerr << "Expected ')' after modifier arguments. Got: "
				      << current().value << std::endl;
			return nullptr;
		}
		next(1);
	}
	return new ModifierExpr(name, args);
	// if the modifier has no params, the param vector stays empty, so its just $mod,
	// else its $mod(params).
	// very nice.
}

std::vector<zenith::Expr*> zenith::ZthParser::parsePrgm() {
	std::vector<Expr*> statements;

	while(current().type != END) {
		Expr* stmt = parseStatement();
		if(!stmt) {
			std::cerr << "Failed to parse statement near token: " << current().value << std::endl;
			break;
		}

		statements.push_back(stmt);

		if(current().type == SYMBOL && current().value == ";") {
			next(1);
		} else if(current().type != END) {
			std::cerr << "Expected ';' after statement, got " << current().value << std::endl;
			break;
		}
	}
	return statements;
}

void zenith::printAST(zenith::Expr* expr, int indent) {
	std::string pad(indent, ' ');

	if(auto num = dynamic_cast<NumExpr*>(expr)) {
		std::cout << pad << "Number: " << num->value << "\n";
	} else if(auto var = dynamic_cast<VarExpr*>(expr)) {
		std::cout << pad << "Variable: " << var->name << "\n";
	} else if(auto bin = dynamic_cast<BinExpr*>(expr)) {
		std::cout << pad << "Binary: " << bin->op << "\n";
		printAST(bin->left, indent + 2);
		printAST(bin->right, indent + 2);
	} else if(auto assign = dynamic_cast<AssignExpr*>(expr)) {
		std::cout << pad << "Assignment: " << assign->op << "\n";
		printAST(assign->value, indent + 2);
	// } else if(auto varAssign = dynamic_cast<VarAssignExpr*>(expr)) {
	// 	std::cout << pad << "Variable Assignment: " << varAssign->name << "\n";
	// 	printAST(varAssign->value, indent + 2);
	}
}

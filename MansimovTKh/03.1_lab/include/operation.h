#ifndef OPERATION_H
#define OPERATION_H
#include "token.h"

class Operation : public Token {
private:
	int priority;
	bool unary;
public:
	Operation(const string& value, bool unary=false) : Token(value, TokenType::Operation), unary(unary) {
		if (unary) this->priority = 4;
		else if (value == "*" || value == "/") this->priority = 3;
		else if (value == "+" || value == "-") this->priority = 2;
		else if (value == "(") this->priority = 1;
		else this->priority = 0;
	}

	int getPriority() const { return this->priority; }
	bool isUnary() const { return unary; }
};


#endif
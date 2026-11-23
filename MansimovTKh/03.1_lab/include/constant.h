#ifndef _CONSTANT_H_
#define _CONSTANT_H_

#include "token.h"

class Constant : public Token {
private:
	double number;
public:
	Constant(const string& value) : Token(value, TokenType::Constant) {
		this->number = stod(value);
	}

	double getNumber() const { return this->number; }
};


#endif

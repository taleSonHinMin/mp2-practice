#ifndef TOKEN_H
#define TOKEN_H
#include <iostream>
#include <string>

using namespace std;

enum class TokenType {
	Operand, 
	Operation,
	Constant
};

class Token {
protected:
	string value;
	TokenType type;
public:
	Token(const string& value, TokenType type) : value(value), type(type) {}
	virtual ~Token() = 0;

	string getValue() const { return this->value; }
	TokenType getTokenType() const { return this->type; }
};

inline Token::~Token() 
{
}

#endif
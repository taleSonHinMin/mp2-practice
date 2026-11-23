#ifndef _OPERAND_H_
#define _OPERAND_H_
#include "token.h"

class Operand : public Token {
public:
	Operand(const string& value) : Token(value, TokenType::Operand) {}
};

#endif
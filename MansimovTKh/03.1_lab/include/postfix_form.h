#ifndef POSTFIX_FORM_H
#define POSTFIX_FORM_H
#include <iostream>
#include <vector>
#include <string.h>
#include <sstream>

#include "stack.h"
#include "token.h"
#include "operation.h"
#include "operand.h"
#include "constant.h"

using namespace std;

class PostfixForm {
private:
	string expression;
	string postfixExpression;
	vector<unique_ptr<Token>> tokens;

	void tokenizer();
	void toPostfix();


public:
	PostfixForm(const string& exp);

	string getPostfix() const { return this->postfixExpression; }

	void setOperands(vector<pair<string, double>>& operands);
	double calculate(const vector<pair<string, double>>& operands) const;

	void printTokens() const;
};


#endif
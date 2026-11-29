#ifndef _POSTFIX_FORM_
#define _POSTFIX_FORM_
#include <iostream>
#include <vector>
#include <string.h>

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

	void setOperands(vector<pair<char, double>>& operands);
	double calculate(const vector<pair<char, double>>& operands);

};


#endif
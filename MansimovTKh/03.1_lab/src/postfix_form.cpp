#include "postfix_form.h"


void PostfixForm::tokenizer() {
	size_t i = 0;
	bool expectOperand = true;
	int brackets = 0;

	while (i < this->expression.size()) {
		char c = expression[i];

		if (c >= 'A' && c <= 'Z') {
			if (!expectOperand) 
				throw invalid_argument("Unexpected operand");

			size_t j = i + 1;
			while (j < expression.size() &&
				expression[j] >= '0' && expression[j] <= '9') {

				++j;
			}
			string operand = expression.substr(i, j - i);
			this->tokens.push_back(make_unique<Operand>(operand));

			expectOperand = false;
			i = j;
			continue;
		}
		if (c >= '0' && c <= '9') {
			if (!expectOperand)
				throw invalid_argument("Unexpected constant");

			size_t j = i;
			bool hasDot = false;
			while (j < expression.size() &&
				((expression[j] >= '0' && expression[j] <= '9') ||
				expression[j] == '.')) {

				if (expression[j] == '.') {
					if (hasDot) throw invalid_argument("Invalid constant: X.X.X");

					hasDot = true;
				}
				++j;
			}
			if (expression[j - 1] == '.') throw invalid_argument("Invalid constant: X.");

			string constant = expression.substr(i, j - i);
			this->tokens.push_back(make_unique<Constant>(constant));

			expectOperand = false;
			i = j;
			continue;
		}
		if (c == '(') {
			if (!expectOperand)
				throw invalid_argument("Unexpected '('");

			this->tokens.push_back(make_unique<Operation>("("));

			++brackets;
			++i;
			continue;
		}
		if (c == ')') {
			if (expectOperand || brackets == 0)
				throw invalid_argument("Unexpected ')'");

			this->tokens.push_back(make_unique<Operation>(")"));
			--brackets;
			++i;
			continue;
		}
		if (c == '+' || c == '-' || c == '*' || c == '/') {
			bool unary = false;

			if (c == '-' && expectOperand) {
				unary = true;
			}
			else if (expectOperand) {
				throw invalid_argument("Unexpected operation");
			}

			this->tokens.push_back(make_unique<Operation>(string(1, c), unary));

			expectOperand = true;
			++i;
			continue;
		}
		if (c == ' ') {
			++i;
			continue;
		}
		throw invalid_argument("Invalid character");
	}
	if (expectOperand)
		throw invalid_argument("Incomplete expression");

	if (brackets != 0)
		throw invalid_argument("Unclosed brackets");
}

void PostfixForm::toPostfix(){
	size_t size = this->expression.size();
	Stack<Token*> stack1(size);
	Stack<Token*> stack2(size);

	for (const auto& token : this->tokens) {
		if (token->getTokenType() == TokenType::Operand) stack1.push(token.get());
		else if (token->getValue() == "(") stack2.push(token.get());
		else if (token->getValue() == ")") {
			while (1) {
				if (stack2.isEmpty()) throw invalid_argument("Incorrect expression");

				if (stack2.Top()->getValue() == "(") { stack2.pop(); break; }

				stack1.push(stack2.Top());
				stack2.pop();
			}
		}
		else if (token->getValue() == "*" || token->getValue() == "/" ||
			token->getValue() == "+" || token->getValue() == "-") {
			Operation* current_operation = static_cast<Operation*>(token.get());
			while (!stack2.isEmpty() && 
				stack2.Top()->getValue()!="(") {

				Operation* top = static_cast<Operation*>(stack2.Top());

				if (current_operation->isUnary() || current_operation->getPriority() > top->getPriority()) {
					break;
				}


				stack1.push(stack2.Top());
				stack2.pop();
			}
			stack2.push(token.get());
		}
	}
}
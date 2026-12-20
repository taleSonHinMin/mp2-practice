#include "postfix_form.h"


void PostfixForm::printTokens() const {
	cout << "Tokens for expression: \"" << this->expression << "\"\n";
	cout << "Count: " << this->tokens.size() << "\n";

	size_t index = 0;
	for (const auto& token : this->tokens) {
		cout << "  [" << index++ << "] ";

		switch (token->getTokenType()) {
		case TokenType::Operand:
			cout << "Operand  : \"" << token->getValue() << "\"";
			break;

		case TokenType::Constant:
			cout << "Constant : \"" << token->getValue() << "\"";
			break;

		case TokenType::Operation: {
			const Operation* op = static_cast<const Operation*>(token.get());
			cout << "Operation: \"" << token->getValue() << "\""
				<< " (priority=" << op->getPriority()
				<< ", unary=" << (op->isUnary() ? "true" : "false") << ")";
			break;
		}

		default:
			cout << "Unknown  : \"" << token->getValue() << "\"";
			break;
		}

		cout << "\n";
	}

	cout << "Postfix: \"" << this->postfixExpression << "\"\n";
}

bool PostfixForm::tokenizeOperand(size_t& i, bool& expectOperand) {
	char c = this->expression[i];

	if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) return false;

	if (!expectOperand)
		throw invalid_argument("Unexpected operand");

	size_t j = i + 1;
	while (j < this->expression.size() &&
		((this->expression[j] >= 'A' && this->expression[j] <= 'Z') ||
			(this->expression[j] >= 'a' && this->expression[j] <= 'z') ||
			(this->expression[j] >= '0' && this->expression[j] <= '9'))) {
		++j;
	}
	string operand = this->expression.substr(i, j - i);
	this->tokens.push_back(make_unique<Operand>(operand));

	expectOperand = false;
	i = j;
	return true;
}

bool PostfixForm::tokenizeConstant(size_t& i, bool& expectOperand) {
	char c = this->expression[i];

	if (!(c >= '0' && c <= '9')) return false;

	if (!expectOperand)
		throw invalid_argument("Unexpected constant");

	size_t j = i;
	bool hasDot = false;
	while (j < this->expression.size() &&
		((this->expression[j] >= '0' && this->expression[j] <= '9') ||
			this->expression[j] == '.')) {
		if (this->expression[j] == '.') {
			if (hasDot) throw invalid_argument("Invalid constant: X.X.X");
			hasDot = true;
		}
		++j;
	}
	if (this->expression[j - 1] == '.')
		throw invalid_argument("Invalid constant: X.");

	string constant = this->expression.substr(i, j - i);
	this->tokens.push_back(make_unique<Constant>(constantFormat(constant)));

	expectOperand = false;
	i = j;
	return true;
}

bool PostfixForm::tokenizeOpenBracket(size_t& i, bool& expectOperand, int& brackets) {
	if (this->expression[i] != '(') return false;

	if (!expectOperand)
		throw invalid_argument("Unexpected '('");

	this->tokens.push_back(make_unique<Operation>("("));
	++brackets;
	++i;
	return true;
}

bool PostfixForm::tokenizeCloseBracket(size_t& i, bool expectOperand, int& brackets)
{
	if (this->expression[i] != ')') return false;

	if (expectOperand || brackets == 0)
		throw invalid_argument("Unexpected ')'");

	this->tokens.push_back(make_unique<Operation>(")"));
	--brackets;
	++i;
	return true;
}

bool PostfixForm::tokenizeOperation(size_t& i, bool& expectOperand)
{
	char c = this->expression[i];

	if (!(c == '+' || c == '-' || c == '*' || c == '/')) return false;

	if (c == '-' && expectOperand) 
	{
		size_t j = i + 1;

		if (j < expression.size() &&
			((expression[j] >= '0' && expression[j] <= '9') || expression[j] == '.'))
		{
			bool hasDot = false;
			size_t start = i;
			++j;
			while (j < expression.size() &&
				((expression[j] >= '0' && expression[j] <= '9') || expression[j] == '.'))
			{
				if (expression[j] == '.') {
					if (hasDot) throw invalid_argument("Invalid constant: X.X.X");
					hasDot = true;
				}
				++j;
			}
			if (expression[j - 1] == '.') throw invalid_argument("Invalid constant: X.");

			string constant = expression.substr(start, j - start); 
			this->tokens.push_back(make_unique<Constant>(constantFormat(constant)));

			expectOperand = false;
			i = j;
			return true;
		}
		this->tokens.push_back(make_unique<Operation>("-", true));
		expectOperand = true;
		++i;
		return true;

	}
	if (expectOperand) {
		throw invalid_argument("Unexpected operation");
	}

	this->tokens.push_back(make_unique<Operation>(string(1, c), false));

	expectOperand = true;
	++i;
	return true;
}


void PostfixForm::tokenizer() {
	size_t i = 0;
	bool expectOperand = true;
	int brackets = 0;

	while (i < this->expression.size()) {
		char c = expression[i];

		if (tokenizeOperand(i, expectOperand))
		{
			continue;
		}
		if (tokenizeConstant(i, expectOperand))
		{
			continue;
		}
		if (tokenizeOpenBracket(i, expectOperand, brackets))
		{
			continue;
		}
		if (tokenizeCloseBracket(i, expectOperand, brackets))
		{
			continue;
		}
		if (tokenizeOperation(i, expectOperand))
		{
			continue;
		}
		if (c == ' ') 
		{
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
		if (token->getTokenType() == TokenType::Operand ||
			token->getTokenType() == TokenType::Constant)
		{
			stack1.push(token.get());
		}
		else if (token->getValue() == "(")
		{
			stack2.push(token.get());
		}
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
		else {
			throw invalid_argument("Invalid character");
		}
	}
	while(!stack2.isEmpty()) {
		if (stack2.Top()->getValue() == "(") throw invalid_argument("Invalid expression");

		stack1.push(stack2.Top());
		stack2.pop();
	}

	Token** tokens = new Token* [stack1.size()];

	size_t i = 0;
	while (!stack1.isEmpty()) {
		tokens[i] = stack1.Top();
		stack1.pop();
		++i;
	}

	string postfix_exp;
	for (size_t j = i; j > 0; j--) 
	{
		Token* token = tokens[j - 1];

		if (token->getTokenType() == TokenType::Operation &&
			static_cast<Operation*>(token)->isUnary()) {
			postfix_exp += "u-";
		}
		else {
			postfix_exp += token->getValue();
		}
		if (j > 1)
			postfix_exp += " ";
	}
	delete[] tokens;

	this->postfixExpression = postfix_exp;
}

PostfixForm::PostfixForm(const string& exp) : expression(exp){
	tokenizer();
	toPostfix();
}

void PostfixForm::setOperands(vector<pair<string, double>>& operands) {
	for (const auto& token : this->tokens) {
		if (token.get()->getTokenType() == TokenType::Operand) {
			double double_value;
			string input;
			bool dublicate = false;

			for (const pair<string, double>& operand : operands) {
				if (operand.first == token.get()->getValue()) {
					dublicate = true;
					break;
				}
			}

			if (dublicate) continue;

			while (true) 
			{
				cout << "Set a value for operand " << token.get()->getValue() << ": ";

				if (!getline(cin, input))
					throw runtime_error("Input error");

				istringstream iss(input);
				char extra;

				if ((iss >> double_value) && !(iss >> extra)) break;

				cout << "Invalid input\n";
			}
			operands.push_back({ token.get()->getValue(), double_value });
		}
	}
}

double PostfixForm::calculate(const vector<pair<string, double>>& operands) const {
	size_t size = this->postfixExpression.size();
	if (size == 0) throw invalid_argument("the expression is empty");

	Stack<double> stack(size);

	istringstream iss(this->postfixExpression);
	string token;

	while(iss >> token) {
		if (token == "u-") {
			if (stack.isEmpty())
				throw invalid_argument("Invalid postfix expression");

			double value = stack.Top();
			stack.pop();

			stack.push(-value);
		}
		else if (token == "+" || token == "-" ||
			token == "*" || token == "/")
		{
			if (stack.isEmpty())
				throw invalid_argument("Incorrect postfix expression");

			double op1 = stack.Top();
			stack.pop();

			if (stack.isEmpty())
				throw invalid_argument("Incorrect postfix expression");

			double op2 = stack.Top();
			stack.pop();

			if (token=="+") { stack.push(op2 + op1); }
			else if (token == "-") 
			{
				stack.push(op2 - op1); 
			}
			else if (token == "*") { stack.push(op2 * op1); }
			else if (token == "/") 
			{
				if (op1 == 0.0) throw invalid_argument("Division by zero");
				stack.push(op2 / op1);
			}
		}
		else {
			bool found = false;
			if ((token[0] >= '0' && token[0] <= '9') || 
				(token[0]=='-' && token.size()>1 && 
					token[1]>='0' && token[1]<='9'))
			{
				double constant = stod(token);
				stack.push(constant);
			}
			else {
				for (const pair<string, double>& operand : operands)
				{
					if (token == operand.first) {
						stack.push(operand.second);
						found = true;
						break;
					}
				}
				if (!found) throw invalid_argument("Operand value not found");
			}
		}
	}
	if (stack.isEmpty())
		throw invalid_argument("Incorrect postfix expression");

	double result = stack.Top();
	stack.pop();

	if (!stack.isEmpty())
		throw invalid_argument("Incorrect postfix expression");

	return result;
	
}
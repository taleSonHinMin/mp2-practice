#include "postfix_form.h"

int main()
{
    string expression;

    cout << "Enter an arithmetic expression: ";
    getline(cin, expression);

    try
    {
        PostfixForm pf(expression);

        cout << "Postfix expression: " << pf.getPostfix() << endl;
        pf.printTokens();
        vector<pair<string, double>> operands;
        pf.setOperands(operands);

        double result = pf.calculate(operands);
        cout << "Result: " << result << endl;

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}




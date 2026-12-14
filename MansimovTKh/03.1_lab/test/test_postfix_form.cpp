#include "postfix_form.h" 
#include <gtest.h>

TEST(Postfix_Form, throws_when_tokenize_expression_with_not_enough_operand) {
	ASSERT_ANY_THROW(PostfixForm pf("A+C+"));
}
TEST(Postfix_Form, throws_when_tokenize_expression_with_not_enough_operation) {
	ASSERT_ANY_THROW(PostfixForm pf("ABC+D"));
}
TEST(Postfix_Form, converts_expression_with_constants) {
	PostfixForm pf("X1+2.5*X2");
	EXPECT_EQ("X1 2.5 X2 * +", pf.getPostfix());
}
TEST(Postfix_Form, converts_expression_with_only_constants) {
	PostfixForm pf("1.0+2.5*2.0");
	EXPECT_EQ("1.0 2.5 2.0 * +", pf.getPostfix());
}
TEST(Postfix_Form, converts_unary_minus) {
	PostfixForm pf("-X1");
	EXPECT_EQ("X1 u-", pf.getPostfix());
}
TEST(Postfix_Form, converts_unary_minus_constant_as_negative_constant) {
	PostfixForm pf("-2");
	EXPECT_EQ("-2", pf.getPostfix());
}


TEST(Postfix_Form, can_create_simple_postfix_expresion) {
	string exp = "X1+X2";
	PostfixForm pf(exp);
	EXPECT_EQ("X1 X2 +", pf.getPostfix());
}
TEST(Postfix_Form, converts_single_operand) {
	string exp = "X12";
	PostfixForm pf(exp);
	EXPECT_EQ("X12", pf.getPostfix());
}
TEST(Postfix_Form, can_create_postfix_expresion_with_correct_priority) {
	string exp = "X - Y * Z";
	PostfixForm pf(exp);
	EXPECT_EQ("X Y Z * -", pf.getPostfix());
}
TEST(Postfix_Form, converts_expression_with_bracket_correctly) {
	string exp = "(X1-X2)*X3";
	PostfixForm pf(exp);
	EXPECT_EQ("X1 X2 - X3 *", pf.getPostfix());
}
TEST(Postfix_Form, converts_expression_with_double_bracket_correctly) {
	string exp = "((X1-X2))*X3";
	PostfixForm pf(exp);
	EXPECT_EQ("X1 X2 - X3 *", pf.getPostfix());
}
TEST(Postfix_Form, can_create_complex_postfix_expresion) {
	string exp2 = "((X1+X2)*(X3-X4))";
	PostfixForm pf2(exp2);
	EXPECT_EQ("X1 X2 + X3 X4 - *", pf2.getPostfix());
}
TEST(Postfix_Form, can_create_postfix_expression_with_extra_spaces) {
	string exp = "    X  +  Y    ";
	PostfixForm pf(exp);

	EXPECT_EQ("X Y +", pf.getPostfix());
}
TEST(Postfix_Form, throws_when_create_postfix_expression_from_empty_stroke) {
	string exp = "";
	ASSERT_ANY_THROW(PostfixForm pf(exp));
}
TEST(Postfix_Form, throws_when_empty_postfix_expression_from_stroke_full_of_spaces) {
	string exp = "     ";

	ASSERT_ANY_THROW(PostfixForm pf(exp));
}
TEST(Postfix_Form, test1)
{
	PostfixForm expr = "AAa1+BBB2";

	EXPECT_EQ(expr.getPostfix(), "AAa1 BBB2 +");
}
TEST(Postfix_Form, test2)
{
	PostfixForm expr = "-AAa1+BBB2";

	EXPECT_EQ(expr.getPostfix(), "AAa1 u- BBB2 +");
}
TEST(Postfix_Form, test3)
{
	PostfixForm expr = "(-AAa1+1)+BBB2";

	EXPECT_EQ(expr.getPostfix(), "AAa1 u- 1.0 + BBB2 +"); // 1.0 ?
}
TEST(Postfix_Form, test4)
{
	PostfixForm expr = "AAa1+(-BBB2-1)*c";

	EXPECT_EQ(expr.getPostfix(), "AAa1 BBB2 u- 1.0 - c * +"); // 1.0 ?
}



TEST(Postfix_Form, throws_when_create_postfix_expression_with_invalid_count_of_bracket) {
	string exp2 = ")(A+B(";
	ASSERT_ANY_THROW(PostfixForm pf2(exp2));
}
TEST(Postfix_Form, throws_when_create_postfix_expression_from_lower_case_stroke) {
	string exp2 = "a+b";
	ASSERT_ANY_THROW(PostfixForm pf2(exp2));
}
TEST(Postfix_Form, throws_when_create_postfix_expression_with_special_charecter) {
	string exp1 = "%+b*C";

	ASSERT_ANY_THROW(PostfixForm pf1(exp1));
}


TEST(Postfix_Form, throws_when_constant_has_two_dots) {
	ASSERT_ANY_THROW(PostfixForm pf("2.5.3+X1"));
}
TEST(Postfix_Form, throws_when_constant_ends_with_dot) {
	ASSERT_ANY_THROW(PostfixForm pf("2.+X1"));
}
TEST(Postfix_Form, throws_when_two_operands_without_operation) {
	ASSERT_ANY_THROW(PostfixForm pf("X1 X2"));
}


TEST(Postfix_Form, can_calculate_sum) {
	PostfixForm pf("X1+X2");
	vector<pair<string, double>> operands = {
		{"X1", 8.0},
		{"X2", 2.0}
	};
	EXPECT_DOUBLE_EQ(10.0, pf.calculate(operands));
}
TEST(Postfix_Form, can_calculate_diff) {
	PostfixForm pf1("X-Y");
	vector<pair<string, double>> operands = {
		{"X", 8.0},
		{"Y", 2.0}
	};
	EXPECT_DOUBLE_EQ(6.0, pf1.calculate(operands));
}
TEST(Postfix_Form, can_calculate_mul) {
	PostfixForm pf2("A*B");
	vector<pair<string, double>> operands = {
		{"A", 8.0},
		{"B", 2.0}
	};
	EXPECT_DOUBLE_EQ(16.0, pf2.calculate(operands));
}
TEST(Postfix_Form, can_calculate_div) {
	PostfixForm pf3("A/B");
	vector<pair<string, double>> operands = {
		{"A", 8.0},
		{"B", 2.0}
	};
	EXPECT_DOUBLE_EQ(4.0, pf3.calculate(operands));
}
TEST(Postfix_Form, can_calculate_expression_with_constants) {
	PostfixForm pf("X1+2.5*X2");
	vector<pair<string, double>> operands = {
		{"X1", 8.0},
		{"X2", 2.0}
	};
	EXPECT_EQ(13.0, pf.calculate(operands));
}
TEST(Postfix_Form, calculate_expression_with_only_constants) {
	PostfixForm pf("1.0+2.5*2.0");
	vector<pair<string, double>> operands;
	EXPECT_EQ(6.0, pf.calculate(operands));
}
TEST(Postfix_Form, can_calculate_unary_minus) {
	PostfixForm pf("-X1+X2");
	vector<pair<string, double>> operands = {
		{"X1", 1.0},
		{"X2", 1.0}
	};
	EXPECT_EQ(0, pf.calculate(operands));
}
TEST(Postfix_Form, can_calculate_unary_minus_with_multiplication) {
	PostfixForm pf("X1*(-X2)");

	vector<pair<string, double>> operands = {
		{"X1", 4.0},
		{"X2", 3.0}
	};
	EXPECT_DOUBLE_EQ(-12.0, pf.calculate(operands));
}
TEST(Postfix_Form, can_calculate_unary_minus_before_brackets) {
	PostfixForm pf("-(X1+X2)");

	vector<pair<string, double>> operands = {
		{"X1", 3.0},
		{"X2", 2.0}
	};

	EXPECT_DOUBLE_EQ(-5.0, pf.calculate(operands));
}



TEST(Postfix_Form, can_calculate_complex_arithmetic_expressions) {
	PostfixForm pf1("((A+B+C)*(D-E-F))/(G-H/I)");
	vector<pair<string, double>> operands2 = {
		{"A", 12.0},
		{"B", 5.0},
		{"C", 3.0},
		{"D", 8.0},
		{"E", 2.0},
		{"F", 7.0},
		{"G", 4.0},
		{"H", 6.0},
		{"I", 9.0},
	};
	EXPECT_DOUBLE_EQ(-6.0, pf1.calculate(operands2));
}
TEST(Postfix_Form, throws_when_division_by_zero) {
	PostfixForm pf("(A+C)/B");
	vector<pair<string, double>> operands = {
		{"A", 1.0},
		{"B", 0.0},
		{"C", 4.0}
	};
	ASSERT_ANY_THROW(pf.calculate(operands));
}
TEST(Postfix_Form, throws_when_calculate_expression_with_missing_operand) {
	PostfixForm pf("(A+C)/B+D");
	vector<pair<string, double>> operands = {
		{"A", 1.0},
		{"B", 2.0},
	};
	ASSERT_ANY_THROW(pf.calculate(operands));
}


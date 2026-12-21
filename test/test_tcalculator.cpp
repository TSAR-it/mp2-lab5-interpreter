#include "tcalculator.h"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(Calculator, remembers_assignment)
{
  TCalculator calc;
  calc.Execute("a=5");

  EXPECT_DOUBLE_EQ(6, calc.Execute("a+1"));
}

TEST(Calculator, reads_old_value_during_reassignment)
{
  TCalculator calc;
  calc.Execute("a = 5");
  calc.Execute("a = a + 1");

  EXPECT_DOUBLE_EQ(6, calc.Execute("a"));
}

TEST(Calculator, combines_several_variables)
{
  TCalculator calc;
  calc.Execute("a=5");
  calc.Execute("b=a+3");

  EXPECT_DOUBLE_EQ(26, calc.Execute("c = (a+b)*2"));
}

TEST(Calculator, zero_is_a_defined_value)
{
  TCalculator calc;
  calc.Execute("z = 0");

  EXPECT_DOUBLE_EQ(0, calc.Execute("z"));
}

TEST(Calculator, has_separate_slots_for_all_letters)
{
  TCalculator calc;
  for (char name = 'a'; name <= 'z'; ++name)
    calc.Execute(std::string(1, name) + "=" + std::to_string(name - 'a'));

  for (char name = 'a'; name <= 'z'; ++name)
    EXPECT_DOUBLE_EQ(name - 'a', calc.Execute(std::string(1, name)));
}

TEST(Calculator, instances_do_not_share_variables)
{
  TCalculator first, second;
  first.Execute("a=1");

  EXPECT_THROW(second.Execute("a"), std::invalid_argument);
}

TEST(Calculator, division_error_preserves_old_value)
{
  TCalculator calc;
  calc.Execute("a=7");

  EXPECT_THROW(calc.Execute("a=4/(3-3)"), std::domain_error);
  EXPECT_DOUBLE_EQ(7, calc.Execute("a"));
}

TEST(Calculator, invalid_assignment_does_not_define_variable)
{
  TCalculator calc;

  EXPECT_THROW(calc.Execute("a=(3+2"), std::invalid_argument);
  EXPECT_THROW(calc.Execute("a"), std::invalid_argument);
}

TEST(Calculator, grows_both_stacks)
{
  TCalculator calc;
  std::string expression;
  for (int i = 0; i < 1000; ++i)
    expression += "1+(";
  expression += "1" + std::string(1000, ')');

  EXPECT_DOUBLE_EQ(1001, calc.Execute(expression));
}

TEST(Calculator, multiplication_first)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(14, calc.Execute("2+3*4"));
}

TEST(Calculator, parentheses_first)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(20, calc.Execute("(2+3)*4"));
}

TEST(Calculator, nested_parentheses)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(10, calc.Execute("((4+1)*(7-3))/2"));
}

TEST(Calculator, left_associative_subtraction)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(4, calc.Execute("10-4-2"));
}

TEST(Calculator, left_associative_division)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(2, calc.Execute("12/3/2"));
}

TEST(Calculator, division_is_floating_point)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(0.25, calc.Execute("1/4"));
}

TEST(Calculator, right_associative_power)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(512, calc.Execute("2^3^2"));
}

TEST(Calculator, negative_exponent)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(0.125, calc.Execute("2^-3"));
}

TEST(Calculator, power_before_sign)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(-4, calc.Execute("-2^2"));
}

TEST(Calculator, negative_base)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(4, calc.Execute("(-2)^2"));
}

TEST(Calculator, negative_group)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(-20, calc.Execute("-(2+3)*4"));
}

TEST(Calculator, unary_after_binary)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(-8, calc.Execute("4*-2"));
}

TEST(Calculator, multiple_signs)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(5, calc.Execute("--2 - -3"));
}

TEST(Calculator, unary_plus)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(-1, calc.Execute("+(2-3)"));
}

TEST(Calculator, fractional_numbers)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(1.75, calc.Execute(" .5 + 1.25 "));
}

TEST(Calculator, scientific_notation)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(25, calc.Execute("1.25e2 / 5"));
}

TEST(Calculator, rejects_empty_input)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute(""), std::invalid_argument);
}

TEST(Calculator, rejects_only_spaces)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("   "), std::invalid_argument);
}

TEST(Calculator, rejects_empty_group)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("()"), std::invalid_argument);
}

TEST(Calculator, rejects_extra_closing)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("1+2)"), std::invalid_argument);
}

TEST(Calculator, rejects_missing_closing)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("((3)"), std::invalid_argument);
}

TEST(Calculator, rejects_missing_operand)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("3+"), std::invalid_argument);
}

TEST(Calculator, rejects_missing_operator)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("1 2"), std::invalid_argument);
}

TEST(Calculator, rejects_implicit_product)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("2(3)"), std::invalid_argument);
}

TEST(Calculator, rejects_two_groups)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("(2)(3)"), std::invalid_argument);
}

TEST(Calculator, rejects_invalid_operator)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("1~2"), std::invalid_argument);
}

TEST(Calculator, rejects_two_operators)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("1+*2"), std::invalid_argument);
}

TEST(Calculator, rejects_invalid_number)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("1.2.3"), std::invalid_argument);
}

TEST(Calculator, rejects_incomplete_exponent)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("1e+"), std::invalid_argument);
}

TEST(Calculator, rejects_uppercase)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("A=1"), std::invalid_argument);
}

TEST(Calculator, rejects_long_name)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("abc=3"), std::invalid_argument);
}

TEST(Calculator, rejects_missing_name)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("=2"), std::invalid_argument);
}

TEST(Calculator, rejects_missing_value)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("a="), std::invalid_argument);
}

TEST(Calculator, rejects_chained_assignment)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("a=b=1"), std::invalid_argument);
}

TEST(Calculator, rejects_assignment_in_expression)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("1+(a=2)"), std::invalid_argument);
}

TEST(Calculator, rejects_unknown_variable)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("x+1"), std::invalid_argument);
}

TEST(Calculator, rejects_negative_root)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("(-1)^0.5"), std::domain_error);
}

TEST(Calculator, rejects_overflow)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("10^9999"), std::domain_error);
}

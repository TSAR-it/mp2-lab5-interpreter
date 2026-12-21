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

TEST(Calculator, has_separate_slots_for_allowed_letters)
{
  TCalculator calc;
  const std::string names = "abcdfghijklmnopqrstuvwxyz";
  for (char name : names)
    calc.Execute(std::string(1, name) + "=" + std::to_string(name - 'a'));

  for (char name : names)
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

TEST(Calculator, coefficient_before_group)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(36, calc.Execute("9(3+1)"));
}

TEST(Calculator, multiplies_adjacent_groups)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(25, calc.Execute("(2+3)(4+1)"));
}

TEST(Calculator, variable_before_group)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");
  EXPECT_DOUBLE_EQ(8, calc.Execute("a(b+1)"));
}

TEST(Calculator, implicit_group_product_respects_power_and_spaces)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(18, calc.Execute("2 (1+2)^2"));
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

TEST(Calculator, coefficient)
{
  TCalculator calc;
  calc.Execute("a=2");

  EXPECT_DOUBLE_EQ(6, calc.Execute("3a"));
}

TEST(Calculator, variable_product)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");

  EXPECT_DOUBLE_EQ(6, calc.Execute("ab"));
}

TEST(Calculator, variable_exponent)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");

  EXPECT_DOUBLE_EQ(8, calc.Execute("a^b"));
}

TEST(Calculator, implicit_product_after_power)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");

  EXPECT_DOUBLE_EQ(12, calc.Execute("a^2b"));
}

TEST(Calculator, power_before_implicit_product)
{
  TCalculator calc;
  calc.Execute("a=2");

  EXPECT_DOUBLE_EQ(12, calc.Execute("3a^2"));
}

TEST(Calculator, chain_of_products)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");

  EXPECT_DOUBLE_EQ(-36, calc.Execute("-2ab^2"));
}

TEST(Calculator, same_priority_as_explicit_multiplication)
{
  TCalculator calc;
  calc.Execute("a=2");

  EXPECT_DOUBLE_EQ(8, calc.Execute("12/3a"));
}

TEST(Calculator, fractional_coefficient)
{
  TCalculator calc;
  calc.Execute("a=2");

  EXPECT_DOUBLE_EQ(2.5, calc.Execute("1.25a"));
}

TEST(Calculator, product_after_group)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");

  EXPECT_DOUBLE_EQ(10, calc.Execute("(a+b)a"));
}

TEST(Calculator, assignment_with_implicit_product)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");

  EXPECT_DOUBLE_EQ(12, calc.Execute("a = 3a + ab"));
}

TEST(Calculator, spaced_product)
{
  TCalculator calc;
  calc.Execute("a=2");
  calc.Execute("b=3");

  EXPECT_DOUBLE_EQ(18, calc.Execute("3 a b"));
}

TEST(Calculator, rejects_assignment_to_e)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("e = 4"), std::invalid_argument);
}

TEST(Calculator, rejects_e_as_a_variable)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("3*e"), std::invalid_argument);
}

TEST(Calculator, rejects_missing_scientific_exponent)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("3e"), std::invalid_argument);
}

TEST(Calculator, accepts_scientific_notation_with_both_cases)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(300.03, calc.Execute("3e2 + 3E-2"));
}

TEST(Calculator, rejects_missing_exponent)
{
  TCalculator calc;
  calc.Execute("a=2");

  EXPECT_THROW(calc.Execute("a^"), std::invalid_argument);
}

TEST(Calculator, undefined_factor_does_not_change_assignment)
{
  TCalculator calc;
  calc.Execute("a=2");

  EXPECT_THROW(calc.Execute("a=ab"), std::invalid_argument);
  EXPECT_DOUBLE_EQ(2, calc.Execute("a"));
}

TEST(Calculator, whitespace_preserves_operand_state)
{
  TCalculator calc;
  EXPECT_DOUBLE_EQ(-6, calc.Execute("  2*  -\t ( 3)"));
}

TEST(Calculator, whitespace_preserves_operator_state)
{
  TCalculator calc;
  calc.Execute("a = 4");
  EXPECT_DOUBLE_EQ(14, calc.Execute("3 \t a  + 2  "));
}

TEST(Calculator, accepts_spaces_around_assignment_prefix)
{
  TCalculator calc;
  calc.Execute("  a \t = 7");
  EXPECT_DOUBLE_EQ(7, calc.Execute("  a  "));
}

TEST(Calculator, rejects_assignment_after_unary_plus)
{
  TCalculator calc;
  EXPECT_THROW(calc.Execute("+a=2"), std::invalid_argument);
}

TEST(Calculator, misplaced_assignment_keeps_previous_value)
{
  TCalculator calc;
  calc.Execute("a=5");
  EXPECT_THROW(calc.Execute("a + 1 = 7"), std::invalid_argument);
  EXPECT_DOUBLE_EQ(5, calc.Execute("a"));
}

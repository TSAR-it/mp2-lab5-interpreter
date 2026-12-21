#include "tcalculator.h"
#include "tstack.h"

#include <cmath>
#include <charconv>
#include <stdexcept>
#include <string_view>

namespace
{
  enum class State
  {
    ExpectOperand,
    ExpectOperator
  };

  bool IsVariable(char symbol)
  {
    return symbol >= 'a' && symbol <= 'z' && symbol != 'e';
  }

  int Priority(char operation)
  {
    switch (operation)
    {
    case '+': case '-': return 1;
    case '*': case '/': return 2;
    case '~': return 3; // внутреннее обозначение унарного минуса
    case '^': return 4;
    default: return 0;
    }
  }

  void Apply(char operation, TStack<double>& numbers)
  {
    // Правый операнд попал в стек последним.
    double right = numbers.Pop();
    if (operation == '~')
    {
      numbers.Push(-right);
      return;
    }

    double left = numbers.Pop();
    double result;
    switch (operation)
    {
    case '+': result = left + right; break;
    case '-': result = left - right; break;
    case '*': result = left * right; break;
    case '/':
      if (right == 0)
        throw std::domain_error("Деление на ноль");
      result = left / right;
      break;
    case '^': result = std::pow(left, right); break;
    default: throw std::invalid_argument("Неизвестная операция");
    }

    if (!std::isfinite(result))
      throw std::domain_error("Результат не является конечным вещественным числом");
    numbers.Push(result);
  }
}

double TCalculator::Execute(const std::string& expression)
{
  constexpr std::string_view spaces = " \t\n\r\f\v";
  size_t pos = 0;
  char name = 0;
  size_t equal = expression.find('=');
  if (equal != std::string::npos)
  {
    pos = expression.find_first_not_of(spaces);
    name = expression[pos];
    if (!IsVariable(name) || expression.find_first_not_of(spaces, pos + 1) != equal)
      throw std::invalid_argument("Слева от = должна быть одна буква от a до z, кроме e");
    pos = equal + 1;
  }

  TStack<double> numbers;
  TStack<char> operations;
  State state = State::ExpectOperand;
  while (pos < expression.size())
  {
    char symbol = expression[pos];
    if (symbol == 'e' || symbol == 'E')
      throw std::invalid_argument("Буква e допустима только в научной записи числа");
    // Петля в обоих состояниях: читаем один пробельный символ, сохраняя state.
    if (spaces.find(symbol) != std::string_view::npos)
    {
      ++pos;
      continue;
    }

    // Для 3a и 3(a+1) сначала обрабатываем '*', оставляя символ на следующий шаг.
    if (state == State::ExpectOperator && (IsVariable(symbol) || symbol == '('))
      symbol = '*';
    else
      ++pos;

    if (state == State::ExpectOperand)
    {
      if (symbol == '(' || symbol == '-' || symbol == '+')
      {
        // Унарный плюс не меняет значение. После знака всё ещё ждём операнд.
        if (symbol != '+')
          operations.Push(symbol == '-' ? '~' : '(');
        continue;
      }

      if (IsVariable(symbol))
      {
        int index = symbol - 'a';
        if (!initialized[index])
          throw std::invalid_argument(std::string("Не определена переменная ") + symbol);
        numbers.Push(variables[index]);
      }
      else if ((symbol >= '0' && symbol <= '9') || symbol == '.')
      {
        // Считываем число целиком, включая показатель степени в записи 3e-2.
        const char* begin = expression.data() + pos - 1;
        const char* end = expression.data() + expression.size();
        double number;
        auto parsed = std::from_chars(begin, end, number);
        if (parsed.ec != std::errc{})
          throw std::invalid_argument("Некорректное число");
        pos = parsed.ptr - expression.data();
        numbers.Push(number);
      }
      else
        throw std::invalid_argument("Ожидалось число, переменная или открывающая скобка");

      state = State::ExpectOperator;
    }
    else if (symbol == ')')
    {
      while (!operations.IsEmpty() && operations.Top() != '(')
        Apply(operations.Pop(), numbers);
      if (operations.IsEmpty())
        throw std::invalid_argument("Лишняя закрывающая скобка");
      operations.Pop();
    }
    else
    {
      if (Priority(symbol) == 0 || symbol == '~')
        throw std::invalid_argument("Ожидалась операция или закрывающая скобка");

      // При равном приоритете только степень вычисляется справа налево.
      while (!operations.IsEmpty())
      {
        int top = Priority(operations.Top());
        if (top < Priority(symbol) || (top == Priority(symbol) && symbol == '^'))
          break;
        Apply(operations.Pop(), numbers);
      }
      operations.Push(symbol);
      state = State::ExpectOperand;
    }
  }

  if (state == State::ExpectOperand)
    throw std::invalid_argument("Не хватает операнда");

  while (!operations.IsEmpty())
  {
    char operation = operations.Pop();
    if (operation == '(')
      throw std::invalid_argument("Не закрыта скобка");
    Apply(operation, numbers);
  }

  // При ошибке старое значение остаётся в памяти калькулятора.
  double result = numbers.Pop();
  if (name != 0)
  {
    variables[name - 'a'] = result;
    initialized[name - 'a'] = true;
  }
  return result;
}

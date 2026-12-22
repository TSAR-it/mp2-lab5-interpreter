#include "tcalculator.h"

#include <exception>
#include <iomanip>
#include <iostream>

int main()
{
  TCalculator calculator;
  std::string line;
  std::cout << "Введите выражение или присваивание (например, a = 5). Выход — exit.\n";
  std::cout << std::setprecision(15);
  while (std::cout << "> " && std::getline(std::cin, line))
  {
    if (line == "exit")
      break;
    if (line.empty())
      continue;

    try
    {
      std::cout << calculator.Execute(line) << '\n';
    }
    catch (const std::exception& error)
    {
      std::cout << "Ошибка: " << error.what() << '\n';
    }
  }
}

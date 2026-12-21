#ifndef TCALCULATOR_H
#define TCALCULATOR_H

#include <string>

class TCalculator
{
private:
  // Индекс равен name - 'a'. Ячейка для e не используется.
  double variables[26]{};
  // Нулевое значение и отсутствие присваивания различаем по этому флагу.
  bool initialized[26]{};

public:
  // Выполняет одну команду. Переменные сохраняются между вызовами.
  double Execute(const std::string& expression);
};

#endif

#ifndef TCALCULATOR_H
#define TCALCULATOR_H

#include <string>

class TCalculator
{
private:
  double variables[26]{};
  bool initialized[26]{};

public:
  double Execute(const std::string& expression);
};

#endif

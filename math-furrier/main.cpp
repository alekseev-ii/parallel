#include <cmath>

#include "Furrier.h"

extern const long double PI;
extern const long double PI_;

long double f(long double x)
{
  if (x < 1) {
    return std::exp(x-1);
  }
  return 2 * std::log(x);
}


int main()
{
  Furrier furrier{f, -PI, PI, 12};
  furrier.count(12);
  furrier.count(24);
}
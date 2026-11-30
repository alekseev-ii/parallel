#ifndef APPROXED_H
#define APPROXED_H

#include <cstddef>
#include <vector>

#include "constants.h"

class Approxed
{
  public:
    Approxed(std::vector<long double> an, std::vector<long double> bn, size_t precision);

    long double operator()(long double x);

  private:
    std::vector<long double> an_, bn_;
    const size_t precision_;
};
#endif

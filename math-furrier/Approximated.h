#ifndef APPROXED_H
#define APPROXED_H

#include <cstddef>
#include <vector>

class Approximated
{
  public:
    Approximated(std::vector<long double> an, std::vector<long double> bn, size_t precision);

    long double operator()(long double t) const;

  private:
    std::vector<long double> an_, bn_;
    const size_t precision_;
};
#endif

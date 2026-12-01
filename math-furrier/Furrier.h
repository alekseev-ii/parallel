#ifndef FURRIER_H
#define FURRIER_H

#include <cstddef>
#include <functional>
#include <vector>

#include "Approximated.h"

class Furrier
{
  public:
    using Func = std::function< long double(long double) >;
    Furrier(Func  function, long double a, long double b, size_t threads);

    void count(size_t harmonics);
    long double approximated(long double x, size_t harmonics) const;

  private:
    size_t threads_;
    Func function_;
    long double a_, b_;
    std::vector<long double> countedA_, countedB_;
    size_t counted_ = 0;

    void countSeveralABn(size_t first, size_t last);
    void countABn(size_t n);
    long double simpson(const Func & f, size_t N) const;
};

#endif

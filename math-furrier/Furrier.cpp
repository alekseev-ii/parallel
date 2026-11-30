#include "Furrier.h"

#include <cmath>
#include <future>
#include <stdexcept>
#include <utility>

#include "constants.h"

Furrier::Furrier(Func function, double a, double b, size_t threads):
  function_(std::move(function)),
  a_(a),
  b_(b),
  threads_(threads)
{
  if (a >= b) {
    throw std::invalid_argument("a must be lesser then b");
  }
  countedA_ = std::vector< long double >(MAX_HARMONICS);
  countedB_ = std::vector< long double >(MAX_HARMONICS);
}

Approxed Furrier::count(size_t harmonics)
{
  if (harmonics <= counted_) {
    return {countedA_, countedB_, harmonics};
  }
  size_t ns_per_thread = (harmonics - counted_) / threads_;
  size_t remainder = (harmonics - counted_) / threads_;

}

void Furrier::countSeveralABn(size_t first, size_t last)
{
  for (size_t n = first; n < last; ++n) {
    countABn(n);
  }
}

void Furrier::countABn(size_t n)
{
  if (n <= counted_) {
    return;
  }
  if (n >= MAX_HARMONICS) {
    throw std::invalid_argument("n must be less then " + std::to_string(MAX_HARMONICS - 1));
  }
  if (n == 0) {
    countedA_[n] = PI_ * simpson(function_, N_PROP_N) / 2.0;
    return;
  }
  size_t N = n * N_PROP_N;
  auto f_cos = [n, this](double x)
  {
    return function_(x) * cos(static_cast< double >(n) * x);
  };
  auto f_sin = [n, this](double x)
  {
    return function_(x) * sin(static_cast< double >(n) * x);
  };

  countedA_[n] = simpson(f_cos, N);
  countedB_[n] = simpson(f_sin, N);
}

long double Furrier::simpson(const Func & f, const size_t N) const
{
  long double h = (b_ - a_) / N;
  long double sum = f(a_) + f(b_);
  for (size_t i = 1; i < N; i += 2) {
    sum += 4.0 * f(a_ + i * h);
  }
  for (size_t i = 2; i < N - 1; i += 2) {
    sum += 2.0 * f(a_ + i * h);
  }
  return sum * h / 3.0;
}

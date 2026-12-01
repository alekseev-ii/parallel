#include "Approximated.h"

#include <cmath>
#include <utility>

Approximated::Approximated(std::vector< long double > an, std::vector< long double > bn,
    size_t precision):
  an_(std::move(an)),
  bn_(std::move(bn)),
  precision_(std::min(precision, std::min(an_.size(), bn_.size())))
{ }

long double Approximated::operator()(long double t) const
{
  long double sum = an_[0] / 2.0;
  for (size_t i = 1; i < precision_; ++i) {
    sum += an_[i] * cos(static_cast< double >(i * t));
    sum += bn_[i] * sin(static_cast< double >(i * t));
  }
  return sum;
}

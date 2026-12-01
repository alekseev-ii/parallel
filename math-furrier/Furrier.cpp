#include "Furrier.h"

#include <cmath>
#include <future>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "global.h"

std::mutex mtx;

Furrier::Furrier(Func function, long double a, long double b, size_t threads):
  function_(std::move(function)),
  a_(a),
  b_(b),
  threads_(threads)
{
  if (a >= b) {
    throw std::invalid_argument("a must be lesser then b");
  }
  countedA_ = std::vector< long double >(MAX_HARMONICS, 0);
  countedB_ = std::vector< long double >(MAX_HARMONICS, 0);
}

void Furrier::count(size_t harmonics)
{
  if (harmonics <= counted_) {
    return;
  }
  size_t toCount = harmonics - counted_;
  size_t threads = std::min(threads_, toCount);
  size_t ns_per_thread = toCount / threads_;
  size_t remainder = toCount % threads_;
  std::vector< std::thread > tds;
  tds.reserve(threads);
  for (size_t i = counted_; i < harmonics; i += ns_per_thread + (i < remainder ? 1 : 0)) {
    unsigned long long many = i + ns_per_thread + (i < remainder ? 1 : 0);
    many = std::min(many, MAX_HARMONICS);
    tds.emplace_back(&Furrier::countSeveralABn, this, i, many);
  }

  for (auto & t: tds) {
    if (t.joinable()) {
      t.join();
    }
  }

  counted_ = harmonics;
}

long double Furrier::approximated(long double x, size_t harmonics) const
{
  long double sum = countedA_[0] / 2.0;
  for (size_t i = 1; i < std::min(harmonics, counted_); ++i) {
    sum += countedA_[i] * cos(static_cast< double >(i * x));
    sum += countedB_[i] * sin(static_cast< double >(i * x));
  }
  return sum;
}

void Furrier::countSeveralABn(size_t first, size_t last)
{
  for (size_t n = first; n < last; ++n) {
    countABn(n);
  }
}

void Furrier::countABn(size_t n)
{
  if (n < counted_) {
    return;
  }
  if (n >= MAX_HARMONICS) {
    throw std::invalid_argument("n must be less then " + std::to_string(MAX_HARMONICS - 1));
  }
  if (n == 0) {
    countedA_[n] = PI_ * simpson(function_, N_PROP_N);
    return;
  }
  size_t N = n * N_PROP_N;
  auto f_cosl = [n, this](long double x)
  {
    return function_(x) * cosl(static_cast< long double >(n) * x);
  };
  auto f_sinl = [n, this](long double x)
  {
    return function_(x) * sinl(static_cast< long double >(n) * x);
  };

  countedA_[n] = PI_ * simpson(f_cosl, N);
  countedB_[n] = PI_ * simpson(f_sinl, N);
}

long double Furrier::simpson(const Func & f, const size_t N) const
{
  long double h = (b_ - a_) / N;
  long double mostLeft = f(a_), mostRight = f(b_);
  long double sum = (std::isnan(mostLeft) ? 0 : mostLeft) + ((std::isnan(mostRight) ? 0 : mostRight));
  for (size_t i = 1; i < N; i += 2) {
    long double counted = f(a_ + i * h);
    if (!std::isnan(counted)) {
      sum += 4.0 * f(a_ + i * h);
    }
  }
  for (size_t i = 2; i < N - 1; i += 2) {
    long double counted = f(a_ + i * h);
    if (!std::isnan(counted)) {
      sum += 2.0 * f(a_ + i * h);
    }
  }
  return sum * h / 3.0;
}

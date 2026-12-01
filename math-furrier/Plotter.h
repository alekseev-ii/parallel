#pragma once
#define WITHOUT_NUMPY
#include "mathplotlib/matplotlibcpp.h"
#include <vector>
#include <map>
#include <string>
#include <functional>
#include <cmath>
#include <limits>
#include <sstream>
#include <iomanip>
#include <filesystem>

namespace plt = matplotlibcpp;

struct PlotParams
{
  double xmin = -10, xmax = 10;
  double ymin = -10, ymax = 10;
  double gridStepX = 1, gridStepY = 1;
  int width = 1000, height = 700, dpi = 100;
  int points = 4000;                    // точек на всю ширину [xmin; xmax]
  std::string title;
  std::string gridColor = "lightgray";
  std::string gridWidth = "0.8";
};

struct Curve
{
  std::function< long double(long double) > f;
  double from, to;
  std::string style = "r-";
};

class Plotter
{
  public:
    explicit Plotter(PlotParams p = {}):
      p_(std::move(p))
    { }

    template< class F >
    Plotter & add(F f, double from, double to, std::string style = "r-")
    {
      curves_.push_back({
        std::function< long double(long double) >(std::move(f)),
        from,
        to,
        std::move(style)
      });
      return *this;
    }

    void save(const std::string & file)
    {
      layout();
      auto dir = std::filesystem::path(file).parent_path();
      if (!dir.empty())
        std::filesystem::create_directories(dir);

      static bool backendSet = false;
      if (!backendSet) {
        plt::backend("Agg");
        backendSet = true;
      }

      plt::figure_size(p_.width, p_.height);
      plt::axis("off");
      plt::xlim(p_.xmin - mx_, p_.xmax + mx_);
      plt::ylim(p_.ymin - my_, p_.ymax + my_);

      drawGrid();
      drawAxes();
      drawLabels();
      for (const auto & c: curves_)
        drawCurve(c);

      if (!p_.title.empty())
        plt::title(p_.title);
      plt::save(file, p_.dpi);
      plt::close();
    }

  private:
    PlotParams p_;
    std::vector< Curve > curves_;
    double mx_ = 0, my_ = 0, ux_ = 1, uy_ = 1, ax_ = 0, ay_ = 0;
    bool zeroX_ = false, zeroY_ = false;

    void layout()
    {
      const double xr = p_.xmax - p_.xmin, yr = p_.ymax - p_.ymin;
      mx_ = 0.03 * xr;
      my_ = 0.03 * yr;                 // запас под стрелки и подписи
      ux_ = (xr + 2 * mx_) / p_.width;                   // единиц по x на пиксель
      uy_ = (yr + 2 * my_) / p_.height;                  // единиц по y на пиксель
      zeroX_ = p_.xmin <= 0 && p_.xmax >= 0;
      zeroY_ = p_.ymin <= 0 && p_.ymax >= 0;
      ax_ = zeroX_ ? 0.0 : p_.xmin;                      // где проходит ось Y
      ay_ = zeroY_ ? 0.0 : p_.ymin;                      // где проходит ось X
    }

    static std::vector< double > ticks(double lo, double hi, double step)
    {
      std::vector< double > t;
      for (long long k = (long long) std::ceil(lo / step - 1e-9); k * step <= hi + 1e-9; ++k)
        t.push_back(k * step);
      return t;
    }

    static std::string num(double v)
    {
      if (std::fabs(v) < 1e-12)
        v = 0;
      std::ostringstream s;
      s << std::setprecision(6) << v;
      return s.str();
    }

    static void seg(double x0, double y0, double x1, double y1, const std::string & fmt)
    {
      plt::plot(std::vector< double >{x0, x1}, std::vector< double >{y0, y1}, fmt);
    }

    void gridSeg(double x0, double y0, double x1, double y1) const
    {
      plt::plot(std::vector< double >{x0, x1}, std::vector< double >{y0, y1},
          std::map< std::string, std::string >{
            {"color", p_.gridColor},
            {"linewidth", p_.gridWidth}
          });
    }

    void drawGrid() const
    {
      for (double x: ticks(p_.xmin, p_.xmax, p_.gridStepX))
        gridSeg(x, p_.ymin, x, p_.ymax);
      for (double y: ticks(p_.ymin, p_.ymax, p_.gridStepY))
        gridSeg(p_.xmin, y, p_.xmax, y);
    }

    void drawAxes() const
    {
      seg(p_.xmin, ay_, p_.xmax, ay_, "k-");
      seg(ax_, p_.ymin, ax_, p_.ymax, "k-");
      plt::plot(std::vector< double >{p_.xmax}, std::vector< double >{ay_}, ">k");   // стрелки
      plt::plot(std::vector< double >{ax_}, std::vector< double >{p_.ymax}, "^k");
      plt::text(p_.xmax + 8 * ux_, ay_ - 18 * uy_, "x");
      plt::text(ax_ + 10 * ux_, p_.ymax + 4 * uy_, "y");
    }

    void drawLabels() const
    {
      for (double x: ticks(p_.xmin, p_.xmax, p_.gridStepX)) {
        seg(x, ay_ - 4 * uy_, x, ay_ + 4 * uy_, "k-");
        if (zeroX_ && zeroY_ && std::fabs(x) < 1e-9)
          continue;
        plt::text(x - 18 * ux_, ay_ - 17 * uy_, num(x));           // правее линии сетки
      }
      for (double y: ticks(p_.ymin, p_.ymax, p_.gridStepY)) {
        seg(ax_ - 4 * ux_, y, ax_ + 4 * ux_, y, "k-");
        if (zeroX_ && zeroY_ && std::fabs(y) < 1e-9)
          continue;
        std::string s = num(y);
        plt::text(ax_ - 8 * ux_ - 7 * ux_ * s.size(), y - 18 * uy_, s);  // выше линии сетки
      }
      if (zeroX_ && zeroY_)
        plt::text(-10 * ux_, -17 * uy_, "0");
    }

    void drawCurve(const Curve & c) const
    {
      const double nan = std::numeric_limits< double >::quiet_NaN();
      const double range = p_.ymax - p_.ymin;
      const int n = std::max(2,
          (int) std::lround(p_.points * (c.to - c.from) / (p_.xmax - p_.xmin)));

      std::vector< double > xs, ys;
      xs.reserve(n);
      ys.reserve(n);
      double prev = nan;
      for (int i = 0; i < n; ++i) {
        double x = c.from + (c.to - c.from) * i / (n - 1);
        auto y = static_cast< double >(c.f(x));
        if (!std::isfinite(y) || std::fabs(y) > 10 * range)
          y = nan;
        else if (std::isfinite(prev) && std::fabs(y - prev) > range) {
          xs.push_back(x);
          ys.push_back(nan);                    // разрыв (асимптота)
        }
        xs.push_back(x);
        ys.push_back(y);
        prev = y;
      }
      plt::plot(xs, ys, c.style);
    }
};

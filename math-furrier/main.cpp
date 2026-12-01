#include <cmath>

#include "Furrier.h"
#include "global.h"
#include "Plotter.h"

extern const long double PI;
extern const long double PI_;

long double f(long double x)
{
  if (x < 1.0 - 0.00001) {
    return std::exp(x - 1);
  }
  if (x > 1.0 + 0.00001) {
    return 2 * std::log(x);
  }
  return std::numeric_limits< double >::quiet_NaN();
}

int main()
{
  Furrier furrier{f, -PI, PI, 12};
  furrier.count(MAX_HARMONICS - 1ull);
  PlotParams p;
  p.xmin = -6;
  p.xmax = 6;
  p.ymin = -4;
  p.ymax = 4;
  for (size_t harmN = 1; harmN < MAX_HARMONICS - 1ull; ++harmN) {
    p.title = "harmonics: " + std::to_string(harmN);
    Plotter plotter(p);
    auto appr = [harmN, &furrier](long double x)
    {
      return furrier.approximated(x, harmN);
    };
    plotter.add(f, -PI, 1, "b-")
        .add(f, 1, PI, "b-")
        .add(appr, -6, 6);
    plotter.save("result/" + std::to_string(harmN) + ".png");
    std::cout << "Drawn for " << harmN << "\n";
  }
  p.title = "original function";
  Plotter plot(p);
  plot.add(f, -PI, 1, "b-")
      .add(f, 1, PI, "b-");
  plot.save("result/0.png");
  std::cout << "Drawn for original" << "\n";
}

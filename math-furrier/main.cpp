#include <cmath>

#include "Furrier.h"
#include "global.h"
#include "Plotter.h"

extern const long double PI;
extern const long double PI_;

const long double LEFT = -PI; // левая граница диапазона
const long double RIGHT = PI; // правая граница диапазона
const long double CENTER = 1; // точка разрыва

long double f(long double x) // здесь нужно описать вашу функцию
{
  if (LEFT <= x && x < CENTER) {
    return std::exp(x - 1);
  }
  if (CENTER <= x && x < RIGHT) {
    return 2 * std::log(x);
  }
  return std::numeric_limits< double >::quiet_NaN();
}

int main()
{
  Furrier furrier{f, LEFT, RIGHT, 12}; // 12 - количество потоков, можно изменить
  furrier.count(MAX_HARMONICS);
  PlotParams p;
  p.xmin = -6; // тут можно задать границы построения графика
  p.xmax = 6;
  p.ymin = -4;
  p.ymax = 4;
  for (size_t harmN = 1; harmN < MAX_HARMONICS; ++harmN) {
    p.title = "harmonics: " + std::to_string(harmN);
    Plotter plotter(p);
    auto appr = [harmN, &furrier](long double x)
    {
      return furrier.approximated(x, harmN);
    };
    plotter.add(f, LEFT, CENTER - 0.0001, "b-") // 0.0001 - отступ от точки разрыва,
        // иначе функция, рисующая график хватает значение соседнего диапазона и соединяет концы
        .add(f, CENTER + 0.0001, RIGHT, "b-")
        .add(appr, -6, 6);
    std::string strHarmN = std::to_string(harmN);
    if (strHarmN.size() < 3) {
      strHarmN.insert(0, 3 - strHarmN.size(), '0');
    }
    plotter.save("result/" + strHarmN + ".png");
    std::cout << "Draw for " << strHarmN << "\n";
  }
  p.title = "original function";
  Plotter plot(p);
  plot.add(f, LEFT, CENTER - 0.0001, "b-")
      .add(f, CENTER + 0.0001, RIGHT, "b-");
  plot.save("result/000.png");
  std::cout << "Draw original" << "\n";
}

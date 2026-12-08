#include "line.h"
#include "triangle.h"

#include <algorithm>
#include <cmath>

namespace {

double signed_area2(Point a, Point b, Point c) {
  return static_cast<double>(b.x - a.x) * (c.y - a.y) -
         static_cast<double>(b.y - a.y) * (c.x - a.x);
}

}  

void triangle(Point a, Point b, Point c, Image& img, Color color) {
  const double total_area = signed_area2(a, b, c);

  if (std::abs(total_area) <= ESP){
    return;
  }

  const int xmin = std::max(std::min({a.x, b.x, c.x}), 0);
  const int xmax = std::min(std::max({a.x, b.x, c.x}), img.width() - 1);
  
  const int ymin = std::max(std::min({a.y, b.y, c.y}), 0);
  const int ymax = std::min(std::max({a.y, b.y, c.y}), img.height() - 1);

  for (int y = ymin; y <= ymax; ++y) {
    for (int x = xmin; x <= xmax; ++x) {
      Point p(x, y);

      double alpha = signed_area2(p, b, c) / total_area;
      double betta = signed_area2(a, p, c) / total_area;
      double delta = signed_area2(a, b, p) / total_area;

      if (alpha >= 0 && betta >= 0 && delta >= 0) {
        img.set(x, y, color);
      }
    }
  }
  
}
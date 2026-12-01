#include "line.h"

#include <cstdlib>
#include <utility>

void line (int x0, int y0, int x1, int y1, Image& img, Color c) {
  int steep = std::abs(y1 - y0) > std::abs(x1 - x0);
  if (steep) {
    std::swap(x0, y0);
    std::swap(x1, y1);
  }

  if (x0 > x1) {
    std::swap(x0, x1);
    std::swap(y0, y1);
  }

  int deltax = std::abs(x1 - x0);
  int deltay = std::abs(y1 - y0);
  int ystep = y1 > y0 ? 1 : -1;
  int error = 0;
  
  int y = y0;
  for (int x = x0; x <= x1; ++x) {
    if (steep) img.set(y, x, c);
    else img.set(x, y, c);

    error += 2 * deltay;
    if (error > deltax) {
      y += ystep;
      error -= 2 * deltax;
    }
  }
}
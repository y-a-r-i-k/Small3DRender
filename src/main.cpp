#include "geometry/geometry.h"
#include "image/image.h"
#include "model/model.h"
#include "render/line.h"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

int g_failed = 0; 

void check(bool ok, const std::string& what) {
  std::cout << (ok ? "[OK]   " : "[FAIL] ") << what << "\n";
  if (!ok) {
    ++g_failed;
  }
}

// Квадрат size x size, corner — левый нижний угол
void fill_square(Image& img, Point corner, int size, Color c) {
  for (int y = corner.y; y < corner.y + size; ++y) {
    for (int x = corner.x; x < corner.x + size; ++x) {
      img.set(x, y, c);
    }
  }
}

void draw_triangle(Image& img, Point a, Point b, Point c, Color color) {
  line(a, b, img, color);
  line(b, c, img, color);
  line(c, a, img, color);
}

} 

int main() {
  // --- Шаг 1: Color ---
  std::cout << Color{} << "\n";
  std::cout << cRed << "\n";
  check(cRed == cRed, "cRed == cRed");
  check(!(cRed == cGreen), "cRed != cGreen");

  // --- Шаг 2: Image без файлов ---
  Image img(4, 3);
  check(img.width() == 4 && img.height() == 3, "size 4x3");
  check(img.get(0, 0) == Color{}, "default fill is Color{}");

  img.set(2, 1, cRed);  // индекс 1 * 4 + 2 = 6
  check(img.get(2, 1) == cRed, "get(2, 1) returns what set wrote");
  check(img.get(1, 2) == Color{}, "(1, 2) untouched (not transposed)");

  img.set(10, 10, cGreen);  // за границей — не должно упасть
  img.set(-1, 0, cGreen);
  img.set(4, 0, cGreen);    // x == W — тоже за границей
  check(img.get(10, 10) == Color{}, "get(10, 10) out of bounds -> Color{}");
  check(img.get(-1, 0) == Color{}, "get(-1, 0) out of bounds -> Color{}");

  Image copy = img;  // копия должна быть независимой
  copy.set(2, 1, cBlue);
  check(img.get(2, 1) == cRed && copy.get(2, 1) == cBlue, "copy is independent");

  img.clear(cWhite);
  check(img.get(0, 0) == cWhite && img.get(3, 2) == cWhite, "clear(cWhite)");

  // --- Шаг 3: write_tga, тест «три квадрата» ---
  Image frame(100, 100, cBlack);
  fill_square(frame, {10, 10}, 5, cRed);    // слева внизу
  fill_square(frame, {90, 10}, 5, cGreen);  // справа внизу
  fill_square(frame, {10, 90}, 5, cBlue);   // слева вверху
  check(frame.write_tga("squares.tga"), "write_tga(\"squares.tga\")");
  check(!frame.write_tga("nope/out.tga"), "write_tga to missing folder returns false");

  Image triangle(100, 100, cWhite);
  draw_triangle(triangle, {10, 10}, {10, 90}, {90, 10}, cBlack);
  check(triangle.write_tga("triangle.tga"), "triangle.write_tga(\"triangle.tga\")");

  // --- Point ---
  check(Point{3, 4} == Point{3, 4} && !(Point{3, 4} == Point{4, 3}), "Point ==");

  Image dot(10, 10);
  line({5, 5}, {5, 5}, dot, cRed);  // отрезок из одной точки
  check(dot.get(5, 5) == cRed, "line of zero length draws one pixel");

  // --- Model ---
  bool thrown = false;
  try {
    Model missing("no_such_file.obj");
  } catch (const std::runtime_error&) {
    thrown = true;
  }
  check(thrown, "Model(missing file) throws");

  std::cout << (g_failed == 0 ? "All checks passed\n" : "Some checks FAILED\n");
  return g_failed == 0 ? 0 : 1;
}
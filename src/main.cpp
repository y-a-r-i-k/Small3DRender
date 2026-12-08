#include "geometry/geometry.h"
#include "image/image.h"
#include "model/model.h"
#include "render/line.h"
#include "render/triangle.h"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void draw_triangle(Image& img, Point a, Point b, Point c, Color color) {
  line(a, b, img, color);
  line(b, c, img, color);
  line(c, a, img, color);
}

Point to_screen(const Vec3& v, int width, int height) {                 
  int x_screen = static_cast<int>((v.x + 1) * (width - 1) / 2 + 0.5);
  int y_screen = static_cast<int>((v.y + 1) * (height - 1) / 2 + 0.5);
  return {x_screen, y_screen};
}

void draw_wireframe(const std::string& model_path, const std::string& out_path) {
  Model model(model_path);
  std::cout << "Model: " << model.nverts() << " vertices, " << model.nfaces() << " faces\n";

  const int width = 800;
  const int height = 800;

  Image frame(width, height, cBlack);
  for (int f = 0; f < model.nfaces(); ++f) {
    Point a = to_screen(model.vert(f, 0), width, height);
    Point b = to_screen(model.vert(f, 1), width, height);
    Point c = to_screen(model.vert(f, 2), width, height);

    draw_triangle(frame, a, b, c, cWhite);
  }

  if (!frame.write_tga(out_path)) {
    throw std::runtime_error("Cannot write " + out_path);
  }
  std::cout << "Saved " << out_path << "\n";
}

void draw_flat(const std::string& model_path, const std::string& out_path) {
  Model model(model_path);
  std::cout << "Model: " << model.nverts() << " vertices, " << model.nfaces() << " faces\n";

  const int width = 800;
  const int height = 800;

  Image frame(width, height, cBlack);
  for (int f = 0; f < model.nfaces(); ++f) {
    Point a = to_screen(model.vert(f, 0), width, height);
    Point b = to_screen(model.vert(f, 1), width, height);
    Point c = to_screen(model.vert(f, 2), width, height);

    triangle(a, b, c, frame, random_color());
  }

  if (!frame.write_tga(out_path)) {
    throw std::runtime_error("Cannot write " + out_path);
  }
  std::cout << "Saved " << out_path << "\n";
}

} 

int main(int argc, char** argv) {
  std::string model_path = argc > 1 ? argv[1] : "../assets/african_head/african_head.obj";

  try {
    draw_wireframe(model_path, "../wire.tga");
  } catch (const std::runtime_error& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  try {
    draw_flat(model_path, "../wire_random_color.tga");
  } catch (const std::runtime_error& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
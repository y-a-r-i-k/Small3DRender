#include "geometry/geometry.h"
#include "image/image.h"
#include "model/model.h"
#include "render/line.h"
#include "render/triangle.h"
#include "render/renderer.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <cmath>

namespace {

void draw_triangle(Image& img, Point a, Point b, Point c, Color color) {
  line(a, b, img, color);
  line(b, c, img, color);
  line(c, a, img, color);
}

Point to_point(const Vec3& v) {
  return {static_cast<int>(v.x), static_cast<int>(v.y)};
}

Point to_screen2(const Vec3& v, int width, int height) {                 
  int x_screen = static_cast<int>((v.x + 1) * (width - 1) / 2 + 0.5);
  int y_screen = static_cast<int>((v.y + 1) * (height - 1) / 2 + 0.5);
  return {x_screen, y_screen};
}

Vec3 to_screen3(const Vec3& v, int width, int height) {
  double x_screen = std::round((v.x + 1) * (width - 1) / 2);
  double y_screen = std::round((v.y + 1) * (height - 1) / 2);
  return {x_screen, y_screen, v.z};
}

void draw_wireframe(const std::string& model_path, const std::string& out_path) {
  Model model(model_path);
  std::cout << "Model: " << model.nverts() << " vertices, " << model.nfaces() << " faces\n";

  const int width = 800;
  const int height = 800;

  Image frame(width, height, cBlack);
  for (int f = 0; f < model.nfaces(); ++f) {
    Point a = to_screen2(model.vert(f, 0), width, height);
    Point b = to_screen2(model.vert(f, 1), width, height);
    Point c = to_screen2(model.vert(f, 2), width, height);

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
    Point a = to_screen2(model.vert(f, 0), width, height);
    Point b = to_screen2(model.vert(f, 1), width, height);
    Point c = to_screen2(model.vert(f, 2), width, height);

    triangle(a, b, c, frame, random_color());
  }

  if (!frame.write_tga(out_path)) {
    throw std::runtime_error("Cannot write " + out_path);
  }
  std::cout << "Saved " << out_path << "\n";
}

void draw_lit(const std::string& model_path, const std::string& out_path) {
  Model model(model_path);
  std::cout << "Model: " << model.nverts() << " vertices, " << model.nfaces() << " faces\n";

  const int width = 800;
  const int height = 800;

  Renderer renderer(width, height, cBlack);
  renderer.clear(cBlack);

  const Vec3 light{0, 0, 1};

  for (int f = 0; f < model.nfaces(); ++f) {
    Vec3 v0 = model.vert(f, 0);
    Vec3 v1 = model.vert(f, 1);
    Vec3 v2 = model.vert(f, 2);

    Vec3 n = normalized(cross(v1 - v0, v2 - v0));

    double intensity = dot(n, light);

    if (intensity <= 0) {
      continue;
    }

    auto gray = static_cast<std::uint8_t>(255 * intensity);
    Color color{gray, gray, gray, 255};    
    
    Point a = to_screen3(model.vert(f, 0), width, height);
    Point b = to_screen3(model.vert(f, 1), width, height);
    Point c = to_screen3(model.vert(f, 2), width, height);

    if (signed_area2(to_point(a), to_point(b), to_point(c)) <= 0) {
      continue;
    }

    renderer.triangle(a, b, c, color);
  }

  if (!renderer.save(out_path)) {
    throw std::runtime_error("Cannot write " + out_path);
  }

  if (!renderer.save_depth("../depth.tga")) {
    throw std::runtime_error("Cannot write ../depth.tga");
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

  try {
    draw_lit(model_path, "../wire_gray.tga");
  } catch (const std::runtime_error& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
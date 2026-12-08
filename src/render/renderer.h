#pragma once

#include <string>
#include <vector>

#include "geometry/geometry.h"
#include "image/image.h"


class Renderer {
 public:
  Renderer(int width, int height);

  int width() const;
  int height() const;

  void clear(Color background);

  void triangle(const Vec3& a, const Vec3& b, const Vec3& c, Color color);

  const Image& image() const;

  bool save(const std::string& path) const;

  bool save_depth(const std::string& path) const;

 private:
  std::size_t index(int x, int y) const;

  Image frame_;
  std::vector<double> zbuffer_;
};
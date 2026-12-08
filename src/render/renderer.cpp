#include "renderer.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace {

constexpr double cFar = -std::numeric_limits<double>::infinity();

constexpr double cEsp = 1e-9;

}  // namespace

Renderer::Renderer(int width, int height)
    : frame_(width, height, cBlack),
      zbuffer_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), cFar) {}

int Renderer::width() const { return frame_.width(); }

int Renderer::height() const { return frame_.height(); }

void Renderer::clear(Color background) {
  frame_.clear(background);
  std::fill(zbuffer_.begin(), zbuffer_.end(), cFar);
}

std::size_t Renderer::index(int x, int y) const {
  return static_cast<std::size_t>(y) * static_cast<std::size_t>(width()) +
         static_cast<std::size_t>(x);
}

void Renderer::triangle(const Vec3& a, const Vec3& b, const Vec3& c, Color color) {
  const Point pa{static_cast<int>(a.x), static_cast<int>(a.y)};
  const Point pb{static_cast<int>(b.x), static_cast<int>(b.y)};
  const Point pc{static_cast<int>(c.x), static_cast<int>(c.y)};

  const double total_area = signed_area2(pa, pb, pc);
  if (std::abs(total_area) < cEsp) {
    return;
  }

  const int xmin = std::max(std::min({pa.x, pb.x, pc.x}), 0);
  const int xmax = std::min(std::max({pa.x, pb.x, pc.x}), width() - 1);
  const int ymin = std::max(std::min({pa.y, pb.y, pc.y}), 0);
  const int ymax = std::min(std::max({pa.y, pb.y, pc.y}), height() - 1);

  for (int y = ymin; y <= ymax; ++y) {
    for (int x = xmin; x <= xmax; ++x) {
      const Point p{x, y};
      const double alpha = signed_area2(p, pb, pc) / total_area;
      const double beta = signed_area2(pa, p, pc) / total_area;
      const double gamma = signed_area2(pa, pb, p) / total_area;

      if (alpha < 0 || beta < 0 || gamma < 0) {
        continue;
      }

      const double z = alpha * a.z + beta * b.z + gamma * c.z;

      const std::size_t i = index(x, y);
      if (z > zbuffer_[i]) {
        zbuffer_[i] = z;
        frame_.set(x, y, color);
      }
    }
  }
}

const Image& Renderer::image() const { return frame_; }

bool Renderer::save(const std::string& path) const { return frame_.write_tga(path); }

bool Renderer::save_depth(const std::string& path) const {
  double zmin = std::numeric_limits<double>::infinity();
  double zmax = -std::numeric_limits<double>::infinity();
  for (double z : zbuffer_) {
    if (!std::isinf(z)) {
      zmin = std::min(zmin, z);
      zmax = std::max(zmax, z);
    }
  }

  Image depth(width(), height(), cBlack);
  const double range = zmax - zmin;
  if (range > 0) {
    for (int y = 0; y < height(); ++y) {
      for (int x = 0; x < width(); ++x) {
        const double z = zbuffer_[index(x, y)];
        if (std::isinf(z)) {
          continue;
        }
        const auto gray = static_cast<std::uint8_t>(255 * (z - zmin) / range);
        depth.set(x, y, {gray, gray, gray, 255});
      }
    }
  }
  return depth.write_tga(path);
}
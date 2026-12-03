#pragma once

#include <string>
#include <vector>

#include "geometry/geometry.h"

class Model {
 public:
  Model() = default;
  // Бросает std::runtime_error, если файл не открылся
  explicit Model(const std::string& path);

  // Возвращает false, если файл не открылся (модель при этом не меняется)
  bool load(const std::string& path);

  int nverts() const;
  int nfaces() const;

  Vec3 vert(int i) const;
  Vec3 vert(int face, int nthvert) const;
  Vec2 uv(int face, int nthvert) const;
  Vec3 normal(int face, int nthvert) const;

  bool has_uv() const;
  bool has_normals() const;

 private:
  std::vector<Vec3> verts_;
  std::vector<Vec2> uvs_;
  std::vector<Vec3> norms_;
  // по 3 индекса на грань, уже с 0; -1 — индекса нет
  std::vector<int> face_vert_;
  std::vector<int> face_uv_;
  std::vector<int> face_norm_;
};
#include "model.h"

#include <cassert>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

struct Corner {
  int v = -1;
  int vt = -1;
  int vn = -1;
};

int to_index(const std::string& s, int count) {
  if (s.empty()) {
    return -1;
  }
  int i = std::stoi(s);
  return i > 0 ? i - 1 : count + i;
}

// "v", "v/vt", "v//vn", "v/vt/vn"
Corner parse_corner(const std::string& tok, int nv, int nvt, int nvn) {
  Corner c;
  std::string part[3];
  int k = 0;
  for (char ch : tok) {
    if (ch == '/') {
      if (++k > 2) break;
    } else {
      part[k] += ch;
    }
  }
  c.v = to_index(part[0], nv);
  c.vt = to_index(part[1], nvt);
  c.vn = to_index(part[2], nvn);
  return c;
}

}  // namespace

Model::Model(const std::string& path) {
  if (!load(path)) {
    throw std::runtime_error("Model: cannot open " + path);
  }
}

bool Model::load(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    return false;
  }
  verts_.clear();
  uvs_.clear();
  norms_.clear();
  face_vert_.clear();
  face_uv_.clear();
  face_norm_.clear();

  std::string str;
  while (std::getline(in, str)) {
    std::istringstream iss(str);
    std::string type;
    iss >> type;
    if (type == "v") {
      Vec3 v;
      iss >> v.x >> v.y >> v.z;
      verts_.push_back(v);
    } else if (type == "vt") {
      Vec2 t;
      iss >> t.x >> t.y;
      uvs_.push_back(t);
    } else if (type == "vn") {
      Vec3 n;
      iss >> n.x >> n.y >> n.z;
      norms_.push_back(n);
    } else if (type == "f") {
      int nv = static_cast<int>(verts_.size());
      int nvt = static_cast<int>(uvs_.size());
      int nvn = static_cast<int>(norms_.size());
      std::vector<Corner> poly;
      std::string tok;
      while (iss >> tok) {
        Corner c = parse_corner(tok, nv, nvt, nvn);
        if (c.v < 0 || c.v >= nv) {
          poly.clear();
          break;
        }
        if (c.vt >= nvt) c.vt = -1;
        if (c.vn >= nvn) c.vn = -1;
        poly.push_back(c);
      }
      // многоугольник режем веером на треугольники
      for (std::size_t i = 1; i + 1 < poly.size(); ++i) {
        for (const Corner& c : {poly[0], poly[i], poly[i + 1]}) {
          face_vert_.push_back(c.v);
          face_uv_.push_back(c.vt);
          face_norm_.push_back(c.vn);
        }
      }
    }
  }
  return true;
}

int Model::nverts() const { return static_cast<int>(verts_.size()); }

int Model::nfaces() const { return static_cast<int>(face_vert_.size() / 3); }

Vec3 Model::vert(int i) const {
  assert(i >= 0 && i < nverts());
  return verts_[i];
}

Vec3 Model::vert(int face, int nthvert) const {
  assert(face >= 0 && face < nfaces() && nthvert >= 0 && nthvert < 3);
  return verts_[face_vert_[face * 3 + nthvert]];
}

Vec2 Model::uv(int face, int nthvert) const {
  assert(face >= 0 && face < nfaces() && nthvert >= 0 && nthvert < 3);
  int i = face_uv_[face * 3 + nthvert];
  return i < 0 ? Vec2{} : uvs_[i];
}

Vec3 Model::normal(int face, int nthvert) const {
  assert(face >= 0 && face < nfaces() && nthvert >= 0 && nthvert < 3);
  int i = face_norm_[face * 3 + nthvert];
  return i < 0 ? Vec3{} : norms_[i];
}

bool Model::has_uv() const { return !uvs_.empty(); }

bool Model::has_normals() const { return !norms_.empty(); }
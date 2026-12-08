#pragma once

#include <cassert>
#include <cmath>
#include <ostream>

template <int N>
struct Vec {
  double data[N] = {};

  double& operator[](int i) { assert(i >= 0 && i < N); return data[i]; }
  double operator[](int i) const { assert(i >= 0 && i < N); return data[i]; }
};

template <>
struct Vec<2> {
  double x = 0, y = 0;

  double& operator[](int i) { assert(i >= 0 && i < 2); return i ? y : x; }
  double operator[](int i) const { assert(i >= 0 && i < 2); return i ? y : x; }
};

template <>
struct Vec<3> {
  double x = 0, y = 0, z = 0;

  double& operator[](int i) { assert(i >= 0 && i < 3); return i ? (i == 1 ? y : z) : x; }
  double operator[](int i) const { assert(i >= 0 && i < 3); return i ? (i == 1 ? y : z) : x; }
};

template <>
struct Vec<4> {
  double x = 0, y = 0, z = 0, w = 0;

  double& operator[](int i) {
    assert(i >= 0 && i < 4);
    if (i == 0) return x;
    else if (i == 1) return y;
    else if (i == 2) return z;
    else return w;
  }
  
  double operator[](int i) const {
    assert(i >= 0 && i < 4);
    if (i == 0) return x;
    else if (i == 1) return y;
    else if (i == 2) return z;
    else return w;
  }
};

using Vec2 = Vec<2>;
using Vec3 = Vec<3>;
using Vec4 = Vec<4>;

struct Point {
  int x = 0;
  int y = 0;

  bool operator==(const Point& other) const = default;
};

inline double signed_area2(Point a, Point b, Point c) {
  return static_cast<double>(b.x - a.x) * (c.y - a.y) -
         static_cast<double>(b.y - a.y) * (c.x - a.x);
}

inline std::ostream& operator<<(std::ostream& os, const Point& p) {
  return os << '(' << p.x << ", " << p.y << ')';
}

template <int N>
Vec<N> operator+(Vec<N> a, const Vec<N>& b) {
  for (int i = 0; i < N; ++i) 
    a[i] += b[i];
  return a;
}

template <int N>
Vec<N> operator-(Vec<N> a, const Vec<N>& b) {
  for (int i = 0; i < N; ++i)
    a[i] -= b[i];
  return a;
}

template <int N>
Vec<N> operator-(Vec<N> a) {
  for (int i = 0; i < N; ++i) 
    a[i] = -a[i];
  return a;
}

template <int N>
Vec<N> operator*(Vec<N> a, double k) {
  for (int i = 0; i < N; ++i) 
    a[i] *= k;
  return a;
}

template <int N>
Vec<N> operator*(double k, const Vec<N>& a) {
  return a * k;
}

template <int N>
Vec<N> operator/(Vec<N> a, double k) {
  for (int i = 0; i < N; ++i) 
    a[i] /= k;
  return a;
}

template <int N>
double dot(const Vec<N>& a, const Vec<N>& b) {
  double s = 0;
  for (int i = 0; i < N; ++i) 
    s += a[i] * b[i];
  return s;
}

template <int N>
double norm(const Vec<N>& a) {
  return std::sqrt(dot(a, a));
}

// нулевой вектор не нормируем, чтобы не получить NaN
template <int N>
Vec<N> normalized(const Vec<N>& a) {
  double n = norm(a);
  return n > 0 ? a / n : a;
}

inline Vec3 cross(const Vec3& a, const Vec3& b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

inline double cross(const Vec2& a, const Vec2& b) {
  return a.x * b.y - a.y * b.x;
}

template <int N>
std::ostream& operator<<(std::ostream& os, const Vec<N>& v) {
  os << '(';
  for (int i = 0; i < N; ++i) os << (i ? ", " : "") << v[i];
  return os << ')';
}
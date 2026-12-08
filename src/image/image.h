#pragma once

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>
#include <random>

struct Color {
  std::uint8_t r = 0;
  std::uint8_t g = 0;
  std::uint8_t b = 0;
  std::uint8_t a = 255;

  bool operator==(const Color& other) const = default;
};

inline constexpr Color cBlack = {0, 0, 0, 255};
inline constexpr Color cWhite = {255, 255, 255, 255};
inline constexpr Color cRed = {255, 0, 0, 255};
inline constexpr Color cBlue = {0, 0, 255, 255};
inline constexpr Color cGreen = {0, 255, 0, 255};
inline constexpr Color cYellow = {255, 255, 0, 255};
inline constexpr Color cCyan = {0, 255, 255, 255};
inline constexpr Color cTransparent = {0, 0, 0, 0};

inline Color random_color(std::uint8_t a = 255) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> distrib(0, 255);

  std::uint8_t r = static_cast<std::uint8_t> (distrib(gen));
  std::uint8_t g = static_cast<std::uint8_t> (distrib(gen));
  std::uint8_t b = static_cast<std::uint8_t> (distrib(gen));

  return {r, g, b, a};
}

std::ostream& operator<<(std::ostream& os, const Color& c);

// Картинка W x H. Пиксель (x, y) хранится в векторе по индексу y * W + x.
// Строка y = 0 — нижняя, x растёт вправо.
class Image {
 public:
  Image() = default;  // пустая картинка 0x0
  Image(int width, int height, Color fill = {});

  int width() const;
  int height() const;

  void set(int x, int y, Color c);  // вне картинки: ничего не делает
  Color get(int x, int y) const;    // вне картинки: возвращает Color{}

  void clear(Color c);  // залить всю картинку одним цветом

  // Записать картинку в TGA (тип 2, 32 бита, BGRA). true — если всё записалось.
  bool write_tga(const std::string& path) const;

  // bool read_tga(const std::string& path);         // шаг 4, к этапу 6
  // const std::vector<Color>& pixels() const;       // шаг 5, к этапу 7

 private:
  // true, если (x, y) внутри картинки
  bool in_bounds(int x, int y) const;
  // Номер пикселя (x, y) в векторе; вызывать только для точек внутри картинки
  std::size_t index(int x, int y) const;

  int width_ = 0;
  int height_ = 0;
  // Инвариант: data_.size() == width_ * height_.
  // Копирование/перемещение/деструктор генерирует компилятор (правило нуля).
  std::vector<Color> data_;
};

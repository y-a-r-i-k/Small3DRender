#include "image.h"

#include <algorithm>
#include <cassert>
#include <fstream>
#include <ostream>
#include <stdexcept>

std::ostream& operator<<(std::ostream& os, const Color& c) {
  os << '(' << int(c.r) << ", " << int(c.g) << ", " << int(c.b) << ", " << int(c.a) << ')';
  return os;
}

// Вспомогательные функции видны только в этом файле (безымянное пространство имён)
namespace {

// Записать младшие 8 бит v одним байтом.
// put принимает char, поэтому приводим тип; значение байта не меняется.
void write_u8(std::ofstream& out, unsigned v) {
  out.put(static_cast<char>(v & 0xFF));
}

// Записать v двумя байтами в порядке little-endian: сначала младший, потом старший
void write_u16(std::ofstream& out, unsigned v) {
  write_u8(out, v);
  write_u8(out, v >> 8);
}

}  // namespace

Image::Image(int width, int height, Color fill) {
  if (width < 0 || height < 0) {
    throw std::invalid_argument("Image: negative size");
  }
  width_ = width;
  height_ = height;
  // W * H копий цвета fill; считаем в size_t, чтобы не переполнить int
  data_.assign(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), fill);
  assert(data_.size() == static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_));
}

int Image::width() const { return width_; }

int Image::height() const { return height_; }

bool Image::in_bounds(int x, int y) const {
  // строго меньше: последний допустимый индекс W - 1 и H - 1
  return x >= 0 && y >= 0 && x < width_ && y < height_;
}

std::size_t Image::index(int x, int y) const {
  return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
         static_cast<std::size_t>(x);
}

void Image::set(int x, int y, Color c) {
  // Растеризатор часто попадает за экран — такие точки просто пропускаем
  if (!in_bounds(x, y)) {
    return;
  }
  data_[index(x, y)] = c;
}

Color Image::get(int x, int y) const {
  if (!in_bounds(x, y)) {
    return Color{};
  }
  return data_[index(x, y)];
}

void Image::clear(Color c) { std::fill(data_.begin(), data_.end(), c); }

bool Image::write_tga(const std::string& path) const {
  // Обязательно бинарный режим: иначе в Windows байт 0x0A превратится в 0x0D 0x0A
  std::ofstream out(path, std::ios::binary);
  if (!out) {
    return false;
  }

  // Заголовок, ровно 18 байт
  write_u8(out, 0);   // длина ID: подписи нет
  write_u8(out, 0);   // палитры нет
  write_u8(out, 2);   // тип 2: цветное, без сжатия
  write_u16(out, 0);  // описание палитры: начало,
  write_u16(out, 0);  //   длина,
  write_u8(out, 0);   //   бит на цвет — всего 5 нулевых байт
  write_u16(out, 0);  // X начала
  write_u16(out, 0);  // Y начала
  write_u16(out, static_cast<unsigned>(width_));
  write_u16(out, static_cast<unsigned>(height_));
  write_u8(out, 32);    // бит на пиксель
  write_u8(out, 0x08);  // дескриптор: 8 бит альфы, бит 5 = 0 — строки снизу вверх

  // Пиксели: строки y = 0, 1, ..., H-1 — это и есть «снизу вверх», переворачивать не нужно.
  // Порядок каналов в файле — B, G, R, A (синий первым).
  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      const Color& c = data_[index(x, y)];
      write_u8(out, c.b);
      write_u8(out, c.g);
      write_u8(out, c.r);
      write_u8(out, c.a);
    }
  }

  // Подвал TGA 2.0: 8 нулевых байт + подпись с завершающим '\0' (26 байт)
  for (int i = 0; i < 8; ++i) {
    write_u8(out, 0);
  }
  const char sig[] = "TRUEVISION-XFILE.";  // компилятор сам добавит '\0'
  out.write(sig, sizeof sig);              // sizeof sig == 18: 17 символов + '\0'

  // true, если ни одна запись не сломала поток
  return static_cast<bool>(out);
}

#include "image/image.h"
#include <iostream>

int main() {
  Color c{};
  std::cout << c << "\n";
  std::cout << cRed << "\n";
  std::cout << std::boolalpha << (cRed == cRed) << " " << (cRed == cGreen) << "\n";
}

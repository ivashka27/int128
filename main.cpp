#include "int128.hpp"
#include <iostream>

int main() {
  Int128 a(10);
  Int128 b(20);
  std::cout << a + b << std::endl;
  std::cout << a - b << std::endl;
  std::cout << a * b << std::endl;
  std::cout << a / b << std::endl;
  std::cout << -a << std::endl;
  std::cout << (a == b) << std::endl;
  std::cout << (a != b) << std::endl;
  std::cout << (a >= b) << std::endl;
  return 0;
}
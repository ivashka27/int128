#include "int128.hpp"
#include <iostream>

int main() {
    int128 a = 1000000000000000000LL;
    int128 b = 2000000000000000000LL;
    
    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;
    std::cout << "a + b = " << (a + b) << std::endl;
    
    int128 c = -42;
    std::cout << "c = " << c << std::endl;
    std::cout << "a + c = " << (a + c) << std::endl;
    
    int128 d = 0;
    std::cout << "d = " << d << std::endl;
    
    int128 e(0xFFFFFFFFFFFFFFFFULL, 0x7FFFFFFFFFFFFFFFULL);  // максимальное значение
    std::cout << "max = " << e << std::endl;
    
    return 0;
}
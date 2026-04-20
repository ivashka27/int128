#include "Int128.hpp"

#include <iostream>

int main() {
    Int128 a("12345678901234567890");
    Int128 b(10);

    std::cout << "a = " << a << '\n';
    std::cout << "b = " << b << '\n';
    std::cout << "a + b = " << (a + b) << '\n';
    std::cout << "a - b = " << (a - b) << '\n';
    std::cout << "a * b = " << (a * b) << '\n';
    std::cout << "a / b = " << (a / b) << '\n';

    const Add expr = Const(2) * Variable("x") + Const(1);

    std::cout << "expr = " << expr << '\n';
    std::cout << "expr.eval = " << expr.eval({{"x", Int128(100)}, {"y", Int128(42)}}) << '\n';

    return 0;
}
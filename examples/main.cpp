#include <iostream>

#include "int128/expression.h"
#include "int128/int128.h"

int main() {
    Int128 a("12345678901234567890");
    Int128 b("-42");

    std::cout << "a = " << a << '\n';
    std::cout << "b = " << b << '\n';
    std::cout << "a + b = " << (a + b) << '\n';
    std::cout << "a - b = " << (a - b) << '\n';
    std::cout << "a * 2 = " << (a * Int128(2)) << '\n';
    std::cout << "100 / 3 = " << (Int128(100) / Int128(3)) << '\n';

    const Add expr = Multiply(Const(2), Variable("x")) + Const(1);
    std::cout << "expr = " << expr << '\n';
    std::cout << "expr(x=100) = " << expr.eval({{"x", Int128(100)}}) << '\n';

    return 0;
}

#include <iostream>
#include "int128.hpp"
#include "expression.hpp"

int main()
{
    Int128 a(100);
    Int128 b(Int128("99999999999999999999999999999999"));
    std::cout << a + b << "\n";
    std::cout << b - a << "\n";
    std::cout << a * a << "\n";
    std::cout << b / a << "\n";
    std::cout << -a << "\n";
    std::cout << (a == a) << "\n";
    std::cout << (a != b) << "\n";

    const Add expr = Const(2) * Variable("x") + Const(1);
    std::cout << expr << "\n";
    std::cout << expr.eval({{"x", Int128(100)}}) << "\n";
}

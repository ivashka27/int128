#include "Int128Expression.hpp"
#include <iostream>

int main() {
    // Создаем выражение: 2 * x + 1
    auto expr = Const(2) * Variable("x") + Const(1);

    std::map<std::string, Int128> vars = {{"x", Int128(100)}};

    std::cout << "Expression: " << expr << std::endl;
    std::cout << "Result for x=100: " << expr.eval(vars) << std::endl;

    // Унарный минус
    Negate neg(expr);
    std::cout << "Negated: " << neg << " = " << neg.eval(vars) << std::endl;

    return 0;
}

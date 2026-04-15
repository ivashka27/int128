#include <iostream>
#include "expression.hpp"

int main() {
    Expression* expr =
        new Add(
            Multiply(
                Const(Int128(2)),
                Variable("x")
            ),
            Const(Int128(1))
        );

    std::unordered_map<std::string, Int128> vars = {
        {"x", Int128(100)}
    };

    std::cout << expr->eval(vars) << std::endl;

    delete expr;

    return 0;
}//201
#include "int128.h"
#include "expression.h"
#include <iostream>
#include <map>

int main() {
    const Add expr = Const(2) * Variable("x") + Const(1);

    std::map<std::string, Int128> vars{
        {"x", Int128(100)}
    };

    std::cout << expr << std::endl;
    std::cout << expr.eval(vars) << std::endl;
}
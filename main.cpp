#include <iostream>
#include <map>
#include "int128.h"
#include "expression.h"

int main() {
    // Тест Int128
    Int128 a(100);
    Int128 b(200);
    Int128 c = a + b;
    
    std::cout << "Int128 test: 100 + 200 = " << c << std::endl;

    Int128 d("1234567890123456789");
    std::cout << "String test: " << d << std::endl;

    // Тест Expression
    // Пример из задания: 2 * x + 1
    Variable x("x");
    Const two(2);
    Const one(1);
    
    // Используем операторы
    Add expr = two * x + one;
    
    std::map<std::string, Int128> vars = {{"x", Int128(100)}};
    Int128 res = expr.eval(vars);
    
    std::cout << "Expression test: 2 * 100 + 1 = " << res << std::endl;

    if (res == Int128(201)) {
        std::cout << "SUCCESS! Tests passed." << std::endl;
    } else {
        std::cout << "ERROR! Result is wrong." << std::endl;
    }

    return 0;
}

#include "expression.hpp"
#include <iostream>

int main() {
    // явное конструирование
    const Add expr1(Multiply(Const(2), Variable("x")), Const(1));
    
    // с помощью операторов
    const auto expr2 = Const(2) * Variable("x") + Const(1);
    
    // Вычисление
    std::unordered_map<std::string, Int128> vars = {
        {"x", Int128(100)},
        {"y", Int128(42)}
    };

    std::cout << "x = 100; y = 42" << std::endl;

    Int128 result = expr2.eval(vars); // 201
    std::cout << "Expression: " << expr2 << std::endl; // ((2 * x) + 1)
    std::cout << "Result: " << result << std::endl; // 201
    
    // Дополнительные примеры
    auto expr3 = (Variable("x") + Variable("y")) * Const(2);
    std::cout << "Expression: " << expr3 << std::endl; // ((x + y) * 2)
    std::cout << "Result: " << expr3.eval(vars) << std::endl; // 284
    
    // Проверка clone
    auto* cloned = expr3.clone();
    std::cout << "Cloned: " << *cloned << std::endl;
    delete cloned;
    
    return 0;
}
#include <iostream>
#include <string_view>
#include "include/BigInt128.hpp"  // Твой заголовок
 
int main() {
    // 1) Конструирование
    BigInt128 a;                         // по умолчанию (0)
    BigInt128 b(-42);                    // из int64_t
    BigInt128 c(std::string_view("123456789012345678901234567890")); // из строки
 
    // 2) Преобразование в строку
    std::cout << "a=" << a.to_string() << "\n";
    std::cout << "b=" << b.to_string() << "\n";
    std::cout << "c=" << c.to_string() << "\n";
 
    // 3) Вывод в поток (operator<<)
    std::cout << "c (via <<) = " << c << "\n";
 
    // 4) Арифметика (+, -, *, /) и составные (+=, -=, *=, /=)
    BigInt128 x("100000000000000000000");   // 1e20
    BigInt128 y("3000000000000000000");     // 3e18
 
    BigInt128 sum = x + y;
    BigInt128 diff = x - y;
    BigInt128 prod = x * y;
    BigInt128 quot = x / y;                 // целочисленное деление
 
    std::cout << "sum=" << sum << "\n";
    std::cout << "diff=" << diff << "\n";
    std::cout << "prod=" << prod << "\n";
    std::cout << "quot=" << quot << "\n";
 
    // Составные операторы
    BigInt128 t("10");
    t += BigInt128("5");    // 15
    t *= BigInt128("7");    // 105
    t -= BigInt128("20");   // 85
    t /= BigInt128("4");    // 21
    std::cout << "t=" << t << "\n";
 
    // 5) Унарный минус
    BigInt128 neg = -c;
    std::cout << "-c=" << neg << "\n";
 
    // 6) Сравнения (==, !=)
    BigInt128 p("123");
    BigInt128 q(123);
    std::cout << std::boolalpha;
    std::cout << "p==q: " << (p == q) << "\n";
    std::cout << "p!=q: " << (p != q) << "\n";
 
    // 7) Явные приведения
    BigInt128 small("9223372036854775807"); // INT64_MAX
    int64_t i64 = static_cast<int64_t>(small);
    double d = static_cast<double>(c);
 
    std::cout << "i64=" << i64 << "\n";
    std::cout << "d=" << d << "\n";
 
    // 8) Примеры со знаками/границами
    BigInt128 min128("-170141183460469231731687303715884105728"); // -2^127
    BigInt128 max128("170141183460469231731687303715884105727");  //  2^127 - 1
    std::cout << "min128=" << min128 << "\n";
    std::cout << "max128=" << max128 << "\n";
 
    return 0;
}

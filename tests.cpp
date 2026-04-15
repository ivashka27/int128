#include <cassert>
#include <climits>
#include <cmath>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// ============================================================
// Подключите ваши заголовочные файлы здесь:
// #include "int128.h"
 #include "expressions.h"
// ============================================================

// ────────────────────────────────────────────────────────────
// Вспомогательный макрос для тестов
// ────────────────────────────────────────────────────────────
static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond)                                                      \
    do {                                                                  \
        if (cond) {                                                       \
            ++g_passed;                                                   \
        } else {                                                          \
            ++g_failed;                                                   \
            std::cerr << "FAIL  " << __FILE__ << ":" << __LINE__         \
                      << "  " << #cond << "\n";                          \
        }                                                                 \
    } while (false)

#define CHECK_EQ(a, b) CHECK((a) == (b))
#define CHECK_STR(val, expected) CHECK_EQ((val).str(), std::string(expected))

void print_summary() {
    std::cout << "\n=== Итого: " << g_passed << " passed, "
              << g_failed << " failed ===\n";
}

// ============================================================
// БЛОК 1. Конструкторы и базовые преобразования
// ============================================================
void test_constructors() {
    std::cout << "\n[1] Конструкторы\n";

    // Без аргументов — ноль
    Int128 z;
    CHECK_STR(z, "0");

    // От int64_t
    CHECK_STR(Int128(0),    "0");
    CHECK_STR(Int128(1),    "1");
    CHECK_STR(Int128(-1),   "-1");
    CHECK_STR(Int128(42),   "42");
    CHECK_STR(Int128(-42),  "-42");

    // Граничные значения int64_t
    CHECK_STR(Int128(INT64_MAX),  "9223372036854775807");
    CHECK_STR(Int128(INT64_MIN),  "-9223372036854775808");

    // От строки — маленькие числа
    CHECK_STR(Int128("0"),   "0");
    CHECK_STR(Int128("1"),   "1");
    CHECK_STR(Int128("-1"),  "-1");
    CHECK_STR(Int128("999"), "999");

    // От строки — числа больше int64_t
    CHECK_STR(Int128("9223372036854775808"),   "9223372036854775808");   // INT64_MAX + 1
    CHECK_STR(Int128("-9223372036854775809"),  "-9223372036854775809");  // INT64_MIN - 1

    // Максимум и минимум Int128
    CHECK_STR(Int128("170141183460469231731687303715884105727"),
              "170141183460469231731687303715884105727");   // 2^127 - 1
    CHECK_STR(Int128("-170141183460469231731687303715884105728"),
              "-170141183460469231731687303715884105728");  // -2^127
}

// ============================================================
// БЛОК 2. Явные приведения типов
// ============================================================
void test_casts() {
    std::cout << "\n[2] Приведения типов\n";

    // to int64_t
    CHECK_EQ(static_cast<int64_t>(Int128(0)),         int64_t(0));
    CHECK_EQ(static_cast<int64_t>(Int128(12345)),      int64_t(12345));
    CHECK_EQ(static_cast<int64_t>(Int128(-12345)),     int64_t(-12345));
    CHECK_EQ(static_cast<int64_t>(Int128(INT64_MAX)),  INT64_MAX);
    CHECK_EQ(static_cast<int64_t>(Int128(INT64_MIN)),  INT64_MIN);

    // to double (проверяем приближённо)
    double d1 = static_cast<double>(Int128(1000000));
    CHECK(std::abs(d1 - 1000000.0) < 1.0);

    double d2 = static_cast<double>(Int128(-1000000));
    CHECK(std::abs(d2 + 1000000.0) < 1.0);

    double d3 = static_cast<double>(Int128("170141183460469231731687303715884105727"));
    CHECK(d3 > 1.7e38 && d3 < 1.8e38);

    double d4 = static_cast<double>(Int128("-170141183460469231731687303715884105728"));
    CHECK(d4 > -1.8e38 && d4 < -1.7e38);
}

// ============================================================
// БЛОК 3. Сложение
// ============================================================
void test_addition() {
    std::cout << "\n[3] Сложение\n";

    // Простые случаи
    CHECK_STR(Int128(0)   + Int128(0),   "0");
    CHECK_STR(Int128(1)   + Int128(2),   "3");
    CHECK_STR(Int128(-1)  + Int128(1),   "0");
    CHECK_STR(Int128(-5)  + Int128(-3),  "-8");
    CHECK_STR(Int128(100) + Int128(-30), "70");

    // Перенос через 64-битную границу
    // UINT64_MAX = 18446744073709551615
    Int128 max64("18446744073709551615");  // 2^64 - 1
    CHECK_STR(max64 + Int128(1), "18446744073709551616");  // 2^64

    // Числа больше int64_t
    Int128 big("9223372036854775808");   // INT64_MAX + 1
    CHECK_STR(big + big, "18446744073709551616");

    // Отрицательные большие числа
    Int128 neg_big("-9223372036854775809");
    CHECK_STR(neg_big + Int128(1), "-9223372036854775808");

    // Сложение даёт 0
    Int128 a("123456789012345678901234567890");
    Int128 neg_a("-123456789012345678901234567890");
    CHECK_STR(a + neg_a, "0");

    // +=
    Int128 x(10);
    x += Int128(5);
    CHECK_STR(x, "15");
    x += Int128(-20);
    CHECK_STR(x, "-5");

    // Очень большие числа (близко к 2^127 - 1)
    Int128 almost_max("85070591730234615865843651857942052863");  // (2^127-1)/2
    CHECK_STR(almost_max + almost_max,
              "170141183460469231731687303715884105726");
}

// ============================================================
// БЛОК 4. Вычитание
// ============================================================
void test_subtraction() {
    std::cout << "\n[4] Вычитание\n";

    CHECK_STR(Int128(0)  - Int128(0),  "0");
    CHECK_STR(Int128(5)  - Int128(3),  "2");
    CHECK_STR(Int128(3)  - Int128(5),  "-2");
    CHECK_STR(Int128(-3) - Int128(-5), "2");
    CHECK_STR(Int128(-3) - Int128(5),  "-8");

    // Заём через 64-битную границу
    Int128 two_pow64("18446744073709551616");
    CHECK_STR(two_pow64 - Int128(1), "18446744073709551615");

    // a - a = 0 для больших чисел
    Int128 big("99999999999999999999999999999999999999");
    CHECK_STR(big - big, "0");

    // -=
    Int128 x(100);
    x -= Int128(60);
    CHECK_STR(x, "40");
    x -= Int128(100);
    CHECK_STR(x, "-60");
}

// ============================================================
// БЛОК 5. Умножение
// ============================================================
void test_multiplication() {
    std::cout << "\n[5] Умножение\n";

    CHECK_STR(Int128(0)  * Int128(12345), "0");
    CHECK_STR(Int128(1)  * Int128(42),    "42");
    CHECK_STR(Int128(-1) * Int128(42),    "-42");
    CHECK_STR(Int128(-3) * Int128(-4),    "12");
    CHECK_STR(Int128(7)  * Int128(8),     "56");

    // Умножение за пределами int64_t
    Int128 a(INT64_MAX);   // 9223372036854775807
    CHECK_STR(a * Int128(2), "18446744073709551614");

    // 10^20
    Int128 p("100000000000000000000");
    CHECK_STR(p * Int128(10), "1000000000000000000000");

    // 10^38 (близко к максимуму)
    Int128 p19("10000000000000000000");   // 10^19
    CHECK_STR(p19 * p19, "100000000000000000000000000000000000000"); // 10^38

    // *=
    Int128 x(3);
    x *= Int128(7);
    CHECK_STR(x, "21");
    x *= Int128(-2);
    CHECK_STR(x, "-42");

    // Знаки
    CHECK_STR(Int128(-100) * Int128(-200), "20000");
    CHECK_STR(Int128(100)  * Int128(-200), "-20000");
}

// ============================================================
// БЛОК 6. Деление
// ============================================================
void test_division() {
    std::cout << "\n[6] Деление\n";

    CHECK_STR(Int128(0)   / Int128(5),   "0");
    CHECK_STR(Int128(10)  / Int128(2),   "5");
    CHECK_STR(Int128(10)  / Int128(3),   "3");   // целочисленное
    CHECK_STR(Int128(-10) / Int128(3),   "-3");
    CHECK_STR(Int128(10)  / Int128(-3),  "-3");
    CHECK_STR(Int128(-10) / Int128(-3),  "3");

    // Деление больших чисел
    Int128 big("170141183460469231731687303715884105727"); // 2^127-1
    CHECK_STR(big / Int128(2), "85070591730234615865843651857942052863");

    // 10^38 / 10^19 = 10^19
    Int128 p38("100000000000000000000000000000000000000");
    Int128 p19("10000000000000000000");
    CHECK_STR(p38 / p19, "10000000000000000000");

    // Деление на себя
    Int128 x("123456789012345678901234567890");
    CHECK_STR(x / x, "1");

    // /=
    Int128 y(100);
    y /= Int128(4);
    CHECK_STR(y, "25");
    y /= Int128(-5);
    CHECK_STR(y, "-5");
}

// ============================================================
// БЛОК 7. Унарный минус
// ============================================================
void test_unary_minus() {
    std::cout << "\n[7] Унарный минус\n";

    CHECK_STR(-Int128(0),   "0");
    CHECK_STR(-Int128(1),   "-1");
    CHECK_STR(-Int128(-1),  "1");
    CHECK_STR(-Int128(42),  "-42");
    CHECK_STR(-Int128(-42), "42");

    Int128 big("123456789012345678901234567890");
    CHECK_STR(-big, "-123456789012345678901234567890");
    CHECK_STR(-(-big), "123456789012345678901234567890");

    // Минимальный отрицательный (особый случай!)
    // -(-2^127) не помещается в Int128, но (-(-2^127 + 1)) = 2^127 - 1
    Int128 almost_min("-170141183460469231731687303715884105727");
    CHECK_STR(-almost_min, "170141183460469231731687303715884105727");
}

// ============================================================
// БЛОК 8. Сравнения
// ============================================================
void test_comparisons() {
    std::cout << "\n[8] Сравнения\n";

    CHECK(Int128(0)  == Int128(0));
    CHECK(Int128(1)  == Int128(1));
    CHECK(Int128(-1) == Int128(-1));
    CHECK(!(Int128(1) == Int128(2)));
    CHECK(!(Int128(-1) == Int128(1)));

    CHECK(Int128(1)  != Int128(2));
    CHECK(Int128(-1) != Int128(1));
    CHECK(!(Int128(5) != Int128(5)));

    // Большие числа
    Int128 a("99999999999999999999999999999999");
    Int128 b("99999999999999999999999999999999");
    Int128 c("99999999999999999999999999999998");
    CHECK(a == b);
    CHECK(a != c);
    CHECK(!(a == c));

    // Разные знаки
    CHECK(Int128(-1) != Int128(1));
    CHECK(!(Int128(-100) == Int128(100)));
}

// ============================================================
// БЛОК 9. Вывод в поток
// ============================================================
void test_stream_output() {
    std::cout << "\n[9] Вывод в поток\n";

    auto to_str = [](const Int128& v) {
        std::ostringstream oss;
        oss << v;
        return oss.str();
    };

    CHECK_EQ(to_str(Int128(0)),    std::string("0"));
    CHECK_EQ(to_str(Int128(42)),   std::string("42"));
    CHECK_EQ(to_str(Int128(-42)),  std::string("-42"));
    CHECK_EQ(to_str(Int128("170141183460469231731687303715884105727")),
             std::string("170141183460469231731687303715884105727"));
    CHECK_EQ(to_str(Int128("-170141183460469231731687303715884105728")),
             std::string("-170141183460469231731687303715884105728"));
}

// ============================================================
// БЛОК 10. Комбинированные арифметические выражения
// ============================================================
void test_complex_arithmetic() {
    std::cout << "\n[10] Комплексные арифметические выражения\n";

    // (a + b) * (a - b) = a^2 - b^2
    Int128 a(12345678901LL);
    Int128 b(9876543210LL);
    Int128 lhs = (a + b) * (a - b);
    Int128 rhs = a * a - b * b;
    CHECK(lhs == rhs);

    // Длинная цепочка сложений
    Int128 sum(0);
    for (int i = 1; i <= 1000; ++i) {
        sum += Int128(i);
    }
    CHECK_STR(sum, "500500");  // n*(n+1)/2 = 500500

    // Степень: 2^100
    Int128 pw(1);
    for (int i = 0; i < 100; ++i) pw *= Int128(2);
    CHECK_STR(pw, "1267650600228229401496703205376");

    // Факториал 30! (помещается в 128 бит)
    Int128 fact(1);
    for (int i = 2; i <= 30; ++i) fact *= Int128(i);
    CHECK_STR(fact, "265252859812191058636308480000000");

    // Деление с остатком
    Int128 n("1000000000000000000000000000000");
    Int128 d("7");
    Int128 q = n / d;
    Int128 r = n - q * d;  // остаток
    CHECK(r == Int128(n - q * d));
    CHECK(q * d + r == n);

    // Цепочка вычитаний
    Int128 val("170141183460469231731687303715884105727");
    for (int i = 0; i < 100; ++i) val -= Int128(1);
    CHECK_STR(val, "170141183460469231731687303715884105627");
}

// ============================================================
// БЛОК 11. Граничные значения и специальные случаи
// ============================================================
void test_edge_cases() {
    std::cout << "\n[11] Граничные случаи\n";

    // 0 в разных операциях
    Int128 zero;
    CHECK_STR(zero + zero,    "0");
    CHECK_STR(zero - zero,    "0");
    CHECK_STR(zero * Int128(999999), "0");
    CHECK_STR(Int128(999999) * zero, "0");
    CHECK_STR(zero / Int128(1),      "0");
    CHECK_STR(-zero, "0");

    // +1 и -1 как множители
    Int128 x("123456789012345678901234567890");
    CHECK(x * Int128(1)  == x);
    CHECK(x * Int128(-1) == -x);

    // Деление на 1 и -1
    CHECK(x / Int128(1)  == x);
    CHECK(x / Int128(-1) == -x);

    // a * b / b == a (без остатка)
    Int128 a(99999999999LL);
    Int128 b(7777777LL);
    CHECK((a * b) / b == a);

    // Сложение максимального и минимального
    Int128 max_val("170141183460469231731687303715884105727");
    Int128 min_val("-170141183460469231731687303715884105728");
    CHECK_STR(max_val + min_val, "-1");

    // Деление большого числа на большое
    Int128 big1("999999999999999999999999999999999");
    Int128 big2("333333333333333333333333333333333");
    CHECK_STR(big1 / big2, "2");  // неточно — зависит от реализации: floor div

    // Знаки при делении
    CHECK_STR(Int128(7)  / Int128(2),  "3");
    CHECK_STR(Int128(-7) / Int128(2),  "-3");
    CHECK_STR(Int128(7)  / Int128(-2), "-3");
    CHECK_STR(Int128(-7) / Int128(-2), "3");
}

// ============================================================
// БЛОК 12. Строковые преобразования (туда и обратно)
// ============================================================
void test_string_roundtrip() {
    std::cout << "\n[12] Строковые преобразования (round-trip)\n";

    std::vector<std::string> cases = {
        "0", "1", "-1",
        "9223372036854775807",          // INT64_MAX
        "-9223372036854775808",         // INT64_MIN
        "9223372036854775808",          // INT64_MAX + 1
        "-9223372036854775809",         // INT64_MIN - 1
        "18446744073709551615",         // UINT64_MAX
        "18446744073709551616",         // 2^64
        "100000000000000000000",        // 10^20
        "-100000000000000000000",
        "123456789012345678901234567890123456789",
        "-123456789012345678901234567890123456789",
        "170141183460469231731687303715884105727",   // 2^127-1
        "-170141183460469231731687303715884105728",  // -2^127
    };

    for (const auto& s : cases) {
        Int128 v(s);
        CHECK_EQ(v.str(), s);
    }
}

// ============================================================
// БЛОК 13. Expression — базовые вычисления
// ============================================================
void test_expr_basic() {
    std::cout << "\n[13] Expression: базовые вычисления\n";

    using Vars = std::map<std::string, Int128>;
    Vars empty;

    // Const
    CHECK(Const(Int128(42)).eval(empty) == Int128(42));
    CHECK(Const(Int128(-7)).eval(empty) == Int128(-7));
    CHECK(Const(Int128(0)).eval(empty)  == Int128(0));

    // Variable
    Vars vars = {{"x", Int128(10)}, {"y", Int128(-3)}};
    CHECK(Variable("x").eval(vars) == Int128(10));
    CHECK(Variable("y").eval(vars) == Int128(-3));

    // Negate
    CHECK(Negate(Const(Int128(5))).eval(empty) == Int128(-5));
    CHECK(Negate(Variable("x")).eval(vars)     == Int128(-10));

    // Add
    CHECK(Add(Const(Int128(3)), Const(Int128(4))).eval(empty) == Int128(7));
    CHECK(Add(Variable("x"), Variable("y")).eval(vars) == Int128(7)); // 10+(-3)

    // Subtract
    CHECK(Subtract(Const(Int128(10)), Const(Int128(4))).eval(empty) == Int128(6));

    // Multiply
    CHECK(Multiply(Const(Int128(6)), Const(Int128(7))).eval(empty) == Int128(42));

    // Divide
    CHECK(Divide(Const(Int128(20)), Const(Int128(4))).eval(empty) == Int128(5));
}

// ============================================================
// БЛОК 14. Expression — составные выражения
// ============================================================
void test_expr_composite() {
    std::cout << "\n[14] Expression: составные выражения\n";

    using Vars = std::map<std::string, Int128>;

    // 2 * x + 1  при x = 100 → 201
    {
        const Add expr(Multiply(Const(Int128(2)), Variable("x")), Const(Int128(1)));
        Vars vars = {{"x", Int128(100)}};
        CHECK(expr.eval(vars) == Int128(201));
    }

    // (x + y) * (x - y)  при x=7, y=3 → (10)(4) = 40
    {
        Vars vars = {{"x", Int128(7)}, {"y", Int128(3)}};
        const Multiply expr(
            Add(Variable("x"), Variable("y")),
            Subtract(Variable("x"), Variable("y"))
        );
        CHECK(expr.eval(vars) == Int128(40));
    }

    // -x * -y = x * y  при x=5, y=4 → 20
    {
        Vars vars = {{"x", Int128(5)}, {"y", Int128(4)}};
        const Multiply expr(Negate(Variable("x")), Negate(Variable("y")));
        CHECK(expr.eval(vars) == Int128(20));
    }

    // Глубоко вложенное: (((x + 1) * 2) - 3) / 5  при x=9 → (20-3)/5=3
    {
        Vars vars = {{"x", Int128(9)}};
        const Divide expr(
            Subtract(
                Multiply(
                    Add(Variable("x"), Const(Int128(1))),
                    Const(Int128(2))
                ),
                Const(Int128(3))
            ),
            Const(Int128(5))
        );
        CHECK(expr.eval(vars) == Int128(3));
    }

    // Несколько переменных: x*x + y*y + z*z  при x=3,y=4,z=5 → 50
    {
        Vars vars = {{"x", Int128(3)}, {"y", Int128(4)}, {"z", Int128(5)}};
        const Add expr(
            Add(
                Multiply(Variable("x"), Variable("x")),
                Multiply(Variable("y"), Variable("y"))
            ),
            Multiply(Variable("z"), Variable("z"))
        );
        CHECK(expr.eval(vars) == Int128(50));
    }
}

// ============================================================
// БЛОК 15. Expression — операторы
// ============================================================
void test_expr_operators() {
    std::cout << "\n[15] Expression: операторы\n";

    using Vars = std::map<std::string, Int128>;
    Vars vars = {{"x", Int128(10)}, {"y", Int128(3)}};

    // Const(2) * Variable("x") + Const(1)  → 21
    {
        const auto expr = Const(Int128(2)) * Variable("x") + Const(Int128(1));
        CHECK(expr.eval(vars) == Int128(21));
    }

    // Variable("x") - Variable("y")  → 7
    {
        const auto expr = Variable("x") - Variable("y");
        CHECK(expr.eval(vars) == Int128(7));
    }

    // Variable("x") / Variable("y")  → 3
    {
        const auto expr = Variable("x") / Variable("y");
        CHECK(expr.eval(vars) == Int128(3));
    }

    // -Variable("x") + Const(1)  → -9
    {
        const auto expr = -Variable("x") + Const(Int128(1));
        CHECK(expr.eval(vars) == Int128(-9));
    }

    // Сложное: (x + y) * (x - y) / Const(1)
    {
        const auto expr =
            (Variable("x") + Variable("y")) * (Variable("x") - Variable("y")) / Const(Int128(1));
        // (13 * 7) / 1 = 91
        CHECK(expr.eval(vars) == Int128(91));
    }
}

// ============================================================
// БЛОК 16. Expression — clone
// ============================================================
void test_expr_clone() {
    std::cout << "\n[16] Expression: clone\n";

    using Vars = std::map<std::string, Int128>;
    Vars vars = {{"x", Int128(5)}};

    // Клон Const
    {
        Const c(Int128(99));
        Expression* c2 = c.clone();
        CHECK(c2->eval({}) == Int128(99));
        delete c2;
    }

    // Клон Variable
    {
        Variable v("x");
        Expression* v2 = v.clone();
        CHECK(v2->eval(vars) == Int128(5));
        delete v2;
    }

    // Клон сложного выражения
    {
        const Add expr(Multiply(Const(Int128(2)), Variable("x")), Const(Int128(1)));
        Expression* expr2 = expr.clone();
        CHECK(expr2->eval(vars) == Int128(11));  // 2*5+1
        delete expr2;
    }

    // Независимость клона от оригинала (память)
    {
        Expression* orig = new Add(Const(Int128(3)), Const(Int128(4)));
        Expression* copy = orig->clone();
        delete orig;
        // copy должен остаться рабочим
        CHECK(copy->eval({}) == Int128(7));
        delete copy;
    }
}

// ============================================================
// БЛОК 17. Expression — вывод в поток
// ============================================================
void test_expr_stream() {
    std::cout << "\n[17] Expression: вывод в поток\n";

    // Проверяем, что оператор << работает и не падает
    auto to_str = [](const Expression& e) {
        std::ostringstream oss;
        oss << e;
        return oss.str();
    };

    std::string s1 = to_str(Const(Int128(42)));
    CHECK(!s1.empty());

    std::string s2 = to_str(Variable("x"));
    CHECK(!s2.empty());

    std::string s3 = to_str(Add(Const(Int128(1)), Const(Int128(2))));
    CHECK(!s3.empty());

    // Печать не вызывает крэш
    std::ostringstream oss;
    oss << Multiply(
        Add(Const(Int128(2)), Variable("x")),
        Subtract(Variable("y"), Const(Int128(1)))
    );
    CHECK(!oss.str().empty());
}

// ============================================================
// БЛОК 18. Expression — большие числа
// ============================================================
void test_expr_large_numbers() {
    std::cout << "\n[18] Expression: большие числа\n";

    using Vars = std::map<std::string, Int128>;

    // 2^60 * 2^60 = 2^120
    {
        Int128 two_pow_60("1152921504606846976");  // 2^60
        Vars vars = {{"x", two_pow_60}};
        const Multiply expr(Variable("x"), Variable("x"));
        Int128 result = expr.eval(vars);
        CHECK_STR(result, "1329227995784915872903807060280344576"); // 2^120 ≈ 1.33e36
    }

    // Сумма 1 + 2 + ... + 10 через выражения
    {
        // Строим цепочку сложений вручную
        // (((((((((1+2)+3)+4)+5)+6)+7)+8)+9)+10) = 55
        Expression* acc = new Const(Int128(1));
        for (int i = 2; i <= 10; ++i) {
            acc = new Add(*acc, Const(Int128(i)));
        }
        CHECK(acc->eval({}) == Int128(55));
        delete acc;
    }
}

// ============================================================
// БЛОК 19. Стресс-тест: случайные арифметические тождества
// ============================================================
void test_algebraic_identities() {
    std::cout << "\n[19] Алгебраические тождества\n";

    // (a+b)^2 = a^2 + 2ab + b^2
    auto check_square = [](int64_t av, int64_t bv) {
        Int128 a(av), b(bv);
        Int128 lhs = (a + b) * (a + b);
        Int128 rhs = a*a + Int128(2)*a*b + b*b;
        return lhs == rhs;
    };

    CHECK(check_square(0, 0));
    CHECK(check_square(1, 1));
    CHECK(check_square(-1, 1));
    CHECK(check_square(1000000000LL, 999999999LL));
    CHECK(check_square(-1234567890LL, 9876543210LL));
    CHECK(check_square(INT32_MAX, INT32_MAX));
    CHECK(check_square(INT32_MIN, INT32_MAX));

    // (a-b)(a+b) = a^2 - b^2
    auto check_diff = [](int64_t av, int64_t bv) {
        Int128 a(av), b(bv);
        return (a-b)*(a+b) == a*a - b*b;
    };

    CHECK(check_diff(10, 3));
    CHECK(check_diff(-10, 3));
    CHECK(check_diff(1000000000LL, 1LL));
    CHECK(check_diff(INT32_MAX, INT32_MIN));

    // a * (b + c) = a*b + a*c
    auto check_distrib = [](int64_t av, int64_t bv, int64_t cv) {
        Int128 a(av), b(bv), c(cv);
        return a*(b+c) == a*b + a*c;
    };

    CHECK(check_distrib(7, 3, 5));
    CHECK(check_distrib(-7, 3, -5));
    CHECK(check_distrib(1000000LL, 2000000LL, 3000000LL));
    CHECK(check_distrib(INT32_MAX, INT32_MAX, INT32_MAX));
}

// ============================================================
// БЛОК 20. Стресс-тест: Int128 vs int64_t на малых числах
// ============================================================
void test_vs_int64() {
    std::cout << "\n[20] Int128 vs int64_t на малых числах\n";

    // Для небольших чисел результаты должны совпадать
    std::vector<int64_t> nums = {
        0, 1, -1, 2, -2, 100, -100,
        999999, -999999,
        1000000000LL, -1000000000LL,
        100000000000LL, -100000000000LL,
        1000000000000000LL, -1000000000000000LL,
    };

    for (int64_t a : nums) {
        for (int64_t b : nums) {
            // Сложение
            {
                // Используем __int128 как эталон если доступен
                Int128 r = Int128(a) + Int128(b);
                // Проверяем через обратное преобразование при безопасных значениях
                if (a > 0 && b > 0 && a < 1e15 && b < 1e15) {
                    CHECK_EQ(static_cast<int64_t>(r), a + b);
                }
                if (a < 0 && b < 0 && a > -1e15 && b > -1e15) {
                    CHECK_EQ(static_cast<int64_t>(r), a + b);
                }
            }
            // Умножение — только безопасные пары
            if (std::abs(a) < 1000000 && std::abs(b) < 1000000) {
                Int128 r = Int128(a) * Int128(b);
                CHECK_EQ(static_cast<int64_t>(r), a * b);
            }
            // Деление
            if (b != 0 && std::abs(a) < 1e15 && std::abs(b) < 1e15) {
                Int128 r = Int128(a) / Int128(b);
                CHECK_EQ(static_cast<int64_t>(r), a / b);
            }
        }
    }
}

// ============================================================
// MAIN
// ============================================================
int main() {
    std::cout << "========== Тесты Int128 & Expression ==========\n";

    // Int128
    test_constructors();
    test_casts();
    test_addition();
    test_subtraction();
    test_multiplication();
    test_division();
    test_unary_minus();
    test_comparisons();
    test_stream_output();
    test_complex_arithmetic();
    test_edge_cases();
    test_string_roundtrip();
    test_algebraic_identities();
    test_vs_int64();

    // Expression
    test_expr_basic();
    test_expr_composite();
    test_expr_operators();
    test_expr_clone();
    test_expr_stream();
    test_expr_large_numbers();

    print_summary();
    return g_failed > 0 ? 1 : 0;
}

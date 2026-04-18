#ifndef EXPRESSION_INT128_HPP
#define EXPRESSION_INT128_HPP

#include <cstdint>
#include <string>
#include <string_view>
#include <ostream>

class Int128 {
public:
    // Конструкторы (из старого решения)
    Int128();
    Int128(int64_t value);
    explicit Int128(std::string_view sv);

    // Приведения
    explicit operator int64_t() const;
    explicit operator double() const;

    // В строку
    std::string str() const;

    // Унарный минус
    Int128 operator-() const;

    // Составные операторы
    Int128& operator+=(const Int128& rhs);
    Int128& operator-=(const Int128& rhs);
    Int128& operator*=(const Int128& rhs);
    Int128& operator/=(const Int128& rhs);

    // Сравнения
    bool operator==(const Int128& rhs) const;
    bool operator!=(const Int128& rhs) const;

    // Вывод в поток
    friend std::ostream& operator<<(std::ostream& os, const Int128& val);

    // Методы, добавленные из образца преподавателя

    // Побитовое NOT
    Int128 operator~() const;

    // Константы 0 и 1
    static const Int128 ZERO;
    static const Int128 ONE;

    // Битовые сдвиги
    Int128 operator<<(int shift) const;
    Int128& operator<<=(int shift);
    Int128 operator>>(int shift) const;
    Int128& operator>>=(int shift);

    // Остаток от деления
    Int128 operator%(const Int128& rhs) const;
    Int128& operator%=(const Int128& rhs);

    // Дополнительные сравнения (как методы)
    bool operator<(const Int128& rhs) const;
    bool operator<=(const Int128& rhs) const;
    bool operator>(const Int128& rhs) const;
    bool operator>=(const Int128& rhs) const;

    // Побитовое И / ИЛИ
    Int128 operator&(const Int128& rhs) const;
    Int128& operator&=(const Int128& rhs);
    Int128 operator|(const Int128& rhs) const;
    Int128& operator|=(const Int128& rhs);

    // Модуль числа
    Int128 abs() const;

    // Строка из бит (для отладки)
    std::string bit_string(bool separator = false) const;

private:
    uint64_t low;   // младшие 64 бита
    int64_t high;   // старшие 64 бита

    // Вспомогательный конструктор
    Int128(int64_t high, uint64_t low);

    // Вспомогательные методы
    bool isZero() const;
    int sign() const;
    Int128 add(const Int128& rhs) const;
    Int128 sub(const Int128& rhs) const;
    Int128 mul(const Int128& rhs) const;
    Int128 div(const Int128& rhs) const;
    std::pair<Int128, Int128> divmod(const Int128& divisor) const;

    // Вспомогательные методы из образца (для сдвигов и сравнений)
    bool bit_lt(const Int128& rhs) const;
    bool bit_le(const Int128& rhs) const;
};

// Бинарные операторы
Int128 operator+(Int128 lhs, const Int128& rhs);
Int128 operator-(Int128 lhs, const Int128& rhs);
Int128 operator*(Int128 lhs, const Int128& rhs);
Int128 operator/(Int128 lhs, const Int128& rhs);

#endif // EXPRESSION_INT128_HPP
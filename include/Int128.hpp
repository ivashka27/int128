#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <iostream>

class Int128 {
private:
    int64_t high;
    uint64_t low;

    void negate();
    bool is_negative() const;
    static void unsigned_divide(Int128 num, Int128 den, Int128& quotient, Int128& remainder);

public:
    Int128();
    Int128(int64_t val);
    Int128(std::string_view str);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128& operator+=(const Int128& rhs);
    Int128& operator-=(const Int128& rhs);
    Int128& operator*=(const Int128& rhs);
    Int128& operator/=(const Int128& rhs);

    friend Int128 operator+(Int128 lhs, const Int128& rhs);
    friend Int128 operator-(Int128 lhs, const Int128& rhs);
    friend Int128 operator*(Int128 lhs, const Int128& rhs);
    friend Int128 operator/(Int128 lhs, const Int128& rhs);

    Int128 operator-() const;

    friend bool operator==(const Int128& lhs, const Int128& rhs);
    friend bool operator!=(const Int128& lhs, const Int128& rhs);
    friend bool operator<(const Int128& lhs, const Int128& rhs); 
    friend bool operator<=(const Int128& lhs, const Int128& rhs);

    friend std::ostream& operator<<(std::ostream& os, const Int128& val);
};
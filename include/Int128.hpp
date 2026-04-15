#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <iostream>

class Int128 {
private:
    int64_t high_;
    uint64_t low_;

    void invert_sign();
    bool is_less_than_zero() const;
    static void divide_with_remainder(Int128 dividend, Int128 divisor, Int128& quotient, Int128& remainder);

public:
    Int128();
    Int128(int64_t val);
    Int128(std::string_view str);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);

    friend Int128 operator+(Int128 a, const Int128& b);
    friend Int128 operator-(Int128 a, const Int128& b);
    friend Int128 operator*(Int128 a, const Int128& b);
    friend Int128 operator/(Int128 a, const Int128& b);

    Int128 operator-() const;

    friend bool operator==(const Int128& a, const Int128& b);
    friend bool operator!=(const Int128& a, const Int128& b);
    friend bool operator<(const Int128& a, const Int128& b); 
    friend bool operator<=(const Int128& a, const Int128& b);

    friend std::ostream& operator<<(std::ostream& stream, const Int128& number);
};
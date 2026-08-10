#pragma once

#include <iostream>
#include <string>

class Int128 {
public:
    Int128();
    Int128(long long value);
    explicit Int128(const std::string& str);

    explicit operator long long() const;
    explicit operator double() const;

    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);

    Int128 operator-() const;

    std::string str() const;

    friend bool operator==(const Int128& a, const Int128& b);
    friend bool operator!=(const Int128& a, const Int128& b);
    friend bool operator<(const Int128& a, const Int128& b);
    friend bool operator>(const Int128& a, const Int128& b);
    friend bool operator<=(const Int128& a, const Int128& b);
    friend bool operator>=(const Int128& a, const Int128& b);

    friend std::ostream& operator<<(std::ostream& os, const Int128& val);

private:
    unsigned long long low;
    unsigned long long high;

    Int128(unsigned long long h, unsigned long long l);
    bool is_negative() const;
    void negate();
    void set_bit(int bit);
    bool get_bit(int bit) const;
};

Int128 operator+(Int128 a, const Int128& b);
Int128 operator-(Int128 a, const Int128& b);
Int128 operator*(Int128 a, const Int128& b);
Int128 operator/(Int128 a, const Int128& b);
Int128 operator%(const Int128& a, const Int128& b);
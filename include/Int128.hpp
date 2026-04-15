#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <ostream>

class Int128 {
public:
    Int128();
    Int128(int64_t value);
    explicit Int128(std::string_view sv);
    explicit operator int64_t() const;
    explicit operator double() const;
    std::string str() const;
    Int128 operator-() const;

    Int128& operator+=(const Int128& rhs);
    Int128& operator-=(const Int128& rhs);
    Int128& operator*=(const Int128& rhs);
    Int128& operator/=(const Int128& rhs);

    bool operator==(const Int128& rhs) const;
    bool operator!=(const Int128& rhs) const;

private:
    uint64_t low;
    int64_t high;

    Int128(int64_t high, uint64_t low);
    bool isZero() const;
    int sign() const;
    Int128 abs() const;
    Int128 add(const Int128& rhs) const;
    Int128 sub(const Int128& rhs) const;
    Int128 mul(const Int128& rhs) const;
    Int128 div(const Int128& rhs) const;
    std::pair<Int128, Int128> divmod(const Int128& divisor) const;

    friend Int128 operator<<(const Int128& lhs, int bits);
    friend Int128 operator>>(const Int128& lhs, int bits);
    friend bool operator<(const Int128& lhs, const Int128& rhs);
    friend bool operator>(const Int128& lhs, const Int128& rhs);
    friend bool operator<=(const Int128& lhs, const Int128& rhs);
    friend bool operator>=(const Int128& lhs, const Int128& rhs);
    friend std::ostream& operator<<(std::ostream& os, const Int128& val);
};

Int128 operator+(Int128 lhs, const Int128& rhs);
Int128 operator-(Int128 lhs, const Int128& rhs);
Int128 operator*(Int128 lhs, const Int128& rhs);
Int128 operator/(Int128 lhs, const Int128& rhs);
std::ostream& operator<<(std::ostream& os, const Int128& val);
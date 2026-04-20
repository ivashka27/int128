#pragma once

#include <iostream>
#include <string>
#include <string_view>
#include <cstdint>

class Int128 {
private:
    uint64_t low_;
    int64_t high_;

    static std::pair<Int128, Int128> divmod(Int128 lhs, Int128 rhs);

public:
    Int128();
    Int128(int64_t v);
    Int128(uint64_t low, int64_t high);
    Int128(std::string_view s);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128 operator-() const;

    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);

    friend Int128 operator+(Int128 lhs, const Int128& rhs);
    friend Int128 operator-(Int128 lhs, const Int128& rhs);
    friend Int128 operator*(Int128 lhs, const Int128& rhs);
    friend Int128 operator/(Int128 lhs, const Int128& rhs);

    bool operator==(const Int128& other) const;
    bool operator!=(const Int128& other) const;
    bool operator<(const Int128& other) const;
    bool operator<=(const Int128& other) const;
    bool operator>(const Int128& other) const;
    bool operator>=(const Int128& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Int128& val);
};
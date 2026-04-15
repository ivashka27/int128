#pragma once

#include <cstdint>
#include <string_view>
#include <string>
#include <iostream>

class Int128 {
private:
    uint64_t lo;
    int64_t hi;

    static Int128 from_parts(uint64_t lo, int64_t hi);

    static Int128 abs(const Int128& x);

public:
    Int128();
    Int128(int64_t v);
    Int128(std::string_view s);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128 operator-() const;

    Int128 operator+(const Int128& o) const;
    Int128 operator-(const Int128& o) const;
    Int128 operator*(const Int128& o) const;
    Int128 operator/(const Int128& o) const;

    Int128& operator+=(const Int128& o);
    Int128& operator-=(const Int128& o);
    Int128& operator*=(const Int128& o);
    Int128& operator/=(const Int128& o);

    bool operator==(const Int128& o) const;
    bool operator!=(const Int128& o) const;
    bool operator<(const Int128& o) const;
    bool operator>(const Int128& o) const;
    bool operator<=(const Int128& o) const;
    bool operator>=(const Int128& o) const;
};

std::ostream& operator<<(std::ostream& os, const Int128& v);

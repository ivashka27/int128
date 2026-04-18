#pragma once

#include <iostream>
#include <string>
#include <string_view>
#include <cstdint>
#include <algorithm>

class Int128 {
private:
    uint64_t low;
    int64_t high;

    static void div_mod_128(const Int128& dividend, const Int128& divisor, 
                            Int128& quotient, Int128& remainder);

public:
    Int128() : low(0), high(0) {}
    Int128(int64_t val) : low(static_cast<uint64_t>(val)), high(val < 0 ? -1 : 0) {}
    explicit Int128(std::string_view s);

    explicit operator int64_t() const { return static_cast<int64_t>(low); }
    explicit operator double() const;

    std::string str() const;

    Int128 operator-() const;

    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);
    Int128& operator%=(const Int128& other);

    friend Int128 operator+(Int128 lhs, const Int128& rhs) { return lhs += rhs; }
    friend Int128 operator-(Int128 lhs, const Int128& rhs) { return lhs -= rhs; }
    friend Int128 operator*(Int128 lhs, const Int128& rhs) { return lhs *= rhs; }
    friend Int128 operator/(Int128 lhs, const Int128& rhs) { return lhs /= rhs; }
    friend Int128 operator%(Int128 lhs, const Int128& rhs) { return lhs %= rhs; }

    bool operator==(const Int128& other) const { return low == other.low && high == other.high; }
    bool operator!=(const Int128& other) const { return !(*this == other); }
    bool operator<(const Int128& other) const;
    bool operator>(const Int128& other) const { return other < *this; }
    bool operator<=(const Int128& other) const { return !(*this > other); }
    bool operator>=(const Int128& other) const { return !(*this < other); }

    friend std::ostream& operator<<(std::ostream& os, const Int128& val);
    
    bool is_negative() const { return high < 0; }
};
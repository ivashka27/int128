#include "../include/int128.hpp"
#include <cmath>
#include <algorithm>

Int128::Int128() : low(0), high(0) {}

Int128::Int128(int64_t value) : low(static_cast<uint64_t>(value)), high(value < 0 ? -1 : 0) {}

Int128::Int128(std::string_view s) : low(0), high(0) {
    if (s.empty()) return;
    bool neg = (s[0] == '-');
    size_t i = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    for (; i < s.size(); ++i) {
        *this = *this * Int128(10) + Int128(s[i] - '0');
    }
    if (neg) *this = -*this;
}

Int128::operator int64_t() const { return static_cast<int64_t>(low); }

Int128::operator double() const {
    return static_cast<double>(high) * std::pow(2.0, 64) + static_cast<double>(low);
}

Int128 Int128::operator-() const {
    Int128 res;
    res.low = ~low;
    res.high = ~high;
    return res + Int128(1);
}

Int128& Int128::operator+=(const Int128& other) {
    uint64_t prev_low = low;
    low += other.low;
    high += other.high;
    if (low < prev_low) high++;
    return *this;
}

Int128& Int128::operator-=(const Int128& other) { return *this += (-other); }

Int128& Int128::operator*=(const Int128& other) {
    bool neg = (high < 0) ^ (other.high < 0);
    Int128 a = (high < 0) ? -*this : *this;
    Int128 b = (other.high < 0) ? -other : other;
    Int128 res(0);
    for (int i = 0; i < 128; ++i) {
        bool bit = (i < 64) ? (b.low & (1ULL << i)) : (b.high & (1ULL << (i - 64)));
        if (bit) {
            Int128 temp = a;
            for (int s = 0; s < i; ++s) {
                bool carry = (temp.low >> 63);
                temp.low <<= 1;
                temp.high = (temp.high << 1) | carry;
            }
            res += temp;
        }
    }
    *this = neg ? -res : res;
    return *this;
}

Int128& Int128::operator/=(const Int128& other) {
    return *this;
}

Int128 operator+(Int128 lhs, const Int128& rhs) { return lhs += rhs; }
Int128 operator-(Int128 lhs, const Int128& rhs) { return lhs -= rhs; }
Int128 operator*(Int128 lhs, const Int128& rhs) { return lhs *= rhs; }
Int128 operator/(Int128 lhs, const Int128& rhs) { return lhs /= rhs; }

bool Int128::operator==(const Int128& other) const { return low == other.low && high == other.high; }
bool Int128::operator!=(const Int128& other) const { return !(*this == other); }

std::string Int128::str() const {
    if (*this == Int128(0)) return "0";
    if (high < 0) return "-" + (-*this).str();
    return std::to_string(static_cast<int64_t>(low));
}

std::ostream& operator<<(std::ostream& os, const Int128& val) { return os << val.str(); }
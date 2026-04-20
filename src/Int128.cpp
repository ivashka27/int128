#include "Int128.hpp"
#include <algorithm>

Int128::Int128() : high(0), low(0) {}

Int128::Int128(int64_t val) {
    high = (val < 0) ? -1 : 0;
    low = static_cast<uint64_t>(val);
}

Int128::Int128(std::string_view str) : high(0), low(0) {
    if (str.empty()) return;
    
    bool negative = (str[0] == '-');
    size_t start = (negative || str[0] == '+') ? 1 : 0;

    for (size_t i = start; i < str.size(); ++i) {
        *this *= 10;
        *this += Int128(str[i] - '0');
    }

    if (negative) {
        negate();
    }
}

void Int128::negate() {
    low = ~low + 1;
    high = ~high + (low == 0 ? 1 : 0);
}

bool Int128::is_negative() const {
    return high < 0;
}

Int128::operator int64_t() const {
    return static_cast<int64_t>(low);
}

Int128::operator double() const {
    double res = static_cast<double>(low);
    res += static_cast<double>(high) * 18446744073709551616.0;
    return res;
}

std::string Int128::str() const {
    if (high == 0 && low == 0) return "0";

    Int128 temp = *this;
    bool negative = temp.is_negative();
    if (negative) temp.negate();

    std::string res;
    Int128 ten(10);
    Int128 q, r;

    while (temp.high != 0 || temp.low != 0) {
        unsigned_divide(temp, ten, q, r);
        res += std::to_string(static_cast<int64_t>(r));
        temp = q;
    }

    if (negative) res += '-';
    std::reverse(res.begin(), res.end());
    return res;
}

Int128& Int128::operator+=(const Int128& rhs) {
    uint64_t old_low = low;
    low += rhs.low;
    high += rhs.high + (low < old_low ? 1 : 0);
    return *this;
}

Int128& Int128::operator-=(const Int128& rhs) {
    uint64_t old_low = low;
    low -= rhs.low;
    high -= rhs.high + (low > old_low ? 1 : 0);
    return *this;
}

Int128& Int128::operator*=(const Int128& rhs) {
    uint64_t a32 = low & 0xFFFFFFFF;
    uint64_t b32 = low >> 32;
    uint64_t c32 = rhs.low & 0xFFFFFFFF;
    uint64_t d32 = rhs.low >> 32;

    uint64_t ac = a32 * c32;
    uint64_t ad = a32 * d32;
    uint64_t bc = b32 * c32;
    uint64_t bd = b32 * d32;

    uint64_t mid = ad + (ac >> 32);
    uint64_t carry = mid < ad ? (1ull << 32) : 0;
    mid += bc;
    carry += mid < bc ? (1ull << 32) : 0;

    uint64_t new_low = (mid << 32) | (ac & 0xFFFFFFFF);
    uint64_t new_high = high * rhs.low + low * rhs.high + bd + (mid >> 32) + carry;

    low = new_low;
    high = new_high;
    return *this;
}

void Int128::unsigned_divide(Int128 num, Int128 den, Int128& quotient, Int128& remainder) {
    quotient = Int128(0);
    remainder = Int128(0);

    if (den.high == 0 && den.low == 0) return;

    for (int i = 127; i >= 0; --i) {
        uint64_t old_rem_low = remainder.low;
        remainder.low <<= 1;
        remainder.high = (remainder.high << 1) | (old_rem_low >> 63);

        uint64_t bit = (i < 64) ? ((num.low >> i) & 1) : ((num.high >> (i - 64)) & 1);
        remainder.low |= bit;

        if (den <= remainder) {
            remainder -= den;
            if (i < 64) {
                quotient.low |= (1ull << i);
            } else {
                quotient.high |= (1ull << (i - 64));
            }
        }
    }
}

Int128& Int128::operator/=(const Int128& rhs) {
    bool neg_num = is_negative();
    bool neg_den = rhs.is_negative();
    
    Int128 num = *this;
    Int128 den = rhs;
    
    if (neg_num) num.negate();
    if (neg_den) den.negate();

    Int128 q, r;
    unsigned_divide(num, den, q, r);

    *this = q;
    if (neg_num != neg_den && (high != 0 || low != 0)) {
        negate();
    }
    return *this;
}

Int128 operator+(Int128 lhs, const Int128& rhs) { lhs += rhs; return lhs; }
Int128 operator-(Int128 lhs, const Int128& rhs) { lhs -= rhs; return lhs; }
Int128 operator*(Int128 lhs, const Int128& rhs) { lhs *= rhs; return lhs; }
Int128 operator/(Int128 lhs, const Int128& rhs) { lhs /= rhs; return lhs; }

Int128 Int128::operator-() const {
    Int128 res = *this;
    res.negate();
    return res;
}

bool operator==(const Int128& lhs, const Int128& rhs) {
    return lhs.high == rhs.high && lhs.low == rhs.low;
}

bool operator!=(const Int128& lhs, const Int128& rhs) {
    return !(lhs == rhs);
}

bool operator<(const Int128& lhs, const Int128& rhs) {
    if (lhs.high != rhs.high) return lhs.high < rhs.high;
    return lhs.low < rhs.low;
}

bool operator<=(const Int128& lhs, const Int128& rhs) {
    return lhs < rhs || lhs == rhs;
}

std::ostream& operator<<(std::ostream& os, const Int128& val) {
    os << val.str();
    return os;
}
#include "int128.h"
#include <algorithm>
#include <cmath>


Int128::Int128() : low(0), high(0) {}
Int128::Int128(std::string_view s) : Int128(std::string(s)) {}
Int128::Int128(int64_t x) {
    low = (uint64_t)x;
    high = (x < 0 ? -1 : 0);
}

Int128::Int128(const std::string& s) {
    bool neg = false;
    size_t i = 0;

    if (!s.empty() && s[0] == '-') {
        neg = true;
        i = 1;
    }

    *this = Int128(0);

    for (; i < s.size(); ++i) {
        *this *= Int128(10);
        *this += Int128(s[i] - '0');
    }

    if (neg) *this = -*this;
}



Int128::operator int64_t() const {
    return (int64_t)low;
}

Int128::operator double() const {
    return (double)high * std::pow(2.0, 64) + (double)low;
}



std::string Int128::str() const {
    if (*this == Int128(0)) return "0";

    Int128 tmp = *this;
    bool neg = tmp < Int128(0);

    if (neg) tmp = -tmp;

    std::string res;

    while (tmp != Int128(0)) {
        Int128 q = tmp / Int128(10);
        Int128 r = tmp - q * Int128(10);
        res.push_back('0' + (int)r.low);
        tmp = q;
    }

    if (neg) res.push_back('-');

    std::reverse(res.begin(), res.end());
    return res;
}



Int128& Int128::operator+=(const Int128& other) {
    uint64_t old_low = low;

    low += other.low;
    high += other.high;

    if (low < old_low) {
        high += 1;
    }

    return *this;
}


Int128& Int128::operator-=(const Int128& other) {
    uint64_t old_low = low;

    low -= other.low;
    high -= other.high;

    if (low > old_low) {
        high -= 1;
    }

    return *this;
}



Int128 Int128::operator-() const {
    Int128 res;
    res.low = ~low + 1;
    res.high = ~high;

    if (res.low == 0) {
        res.high += 1;
    }

    return res;
}



Int128 operator*(Int128 a, const Int128& b) {
    Int128 res;

    uint64_t a_lo = a.low;
    uint64_t b_lo = b.low;

    int64_t a_hi = a.high;
    int64_t b_hi = b.high;

    uint64_t a_lo_lo = (uint32_t)a_lo;
    uint64_t a_lo_hi = a_lo >> 32;

    uint64_t b_lo_lo = (uint32_t)b_lo;
    uint64_t b_lo_hi = b_lo >> 32;

    uint64_t p0 = a_lo_lo * b_lo_lo;
    uint64_t p1 = a_lo_lo * b_lo_hi;
    uint64_t p2 = a_lo_hi * b_lo_lo;
    uint64_t p3 = a_lo_hi * b_lo_hi;

    uint64_t mid = (p0 >> 32) + (p1 & 0xFFFFFFFF) + (p2 & 0xFFFFFFFF);

    res.low = (p0 & 0xFFFFFFFF) | (mid << 32);

    res.high = a_hi * b_lo + b_hi * a_lo +
        (int64_t)p3 +
        (int64_t)(p1 >> 32) +
        (int64_t)(p2 >> 32) +
        (int64_t)(mid >> 32);

    return res;
}



Int128 operator/(Int128 a, const Int128& b) {
    bool neg = false;

    if (a < Int128(0)) {
        a = -a;
        neg = !neg;
    }

    Int128 divisor = b;

    if (divisor < Int128(0)) {
        divisor = -divisor;
        neg = !neg;
    }

    Int128 result(0);
    Int128 current(0);

    for (int i = 127; i >= 0; --i) {
        current.high = (current.high << 1) | (current.low >> 63);
        current.low <<= 1;

        if (i >= 64) {
            current.low |= (a.high >> (i - 64)) & 1;
        }
        else {
            current.low |= (a.low >> i) & 1;
        }

        if (!(current < divisor)) {
            current -= divisor;

            if (i >= 64) {
                result.high |= (1LL << (i - 64));
            }
            else {
                result.low |= (1ULL << i);
            }
        }
    }

    return neg ? -result : result;
}



Int128 operator+(Int128 a, const Int128& b) {
    return a += b;
}

Int128 operator-(Int128 a, const Int128& b) {
    return a -= b;
}

Int128& Int128::operator*=(const Int128& other) {
    *this = *this * other;
    return *this;
}

Int128& Int128::operator/=(const Int128& other) {
    *this = *this / other;
    return *this;
}


bool Int128::operator==(const Int128& o) const {
    return low == o.low && high == o.high;
}

bool Int128::operator!=(const Int128& o) const {
    return !(*this == o);
}

bool Int128::operator<(const Int128& o) const {
    if (high != o.high) return high < o.high;
    return low < o.low;
}


std::ostream& operator<<(std::ostream& os, const Int128& x) {
    return os << x.str();
}
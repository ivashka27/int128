#include "../include/int128.hpp"
#include <algorithm>

Int128 Int128::from_parts(uint64_t lo, uint64_t hi) {
    Int128 x;
    x.lo = lo;
    x.hi = hi;
    return x;
}

Int128::Int128() : lo(0), hi(0) {}

Int128::Int128(int64_t v) {
    lo = static_cast<uint64_t>(v);
    hi = (v < 0) ? ~0ULL : 0ULL;
}

Int128::Int128(std::string_view s) : lo(0), hi(0) {
    bool neg = false;
    size_t i = 0;

    if (!s.empty() && s[0] == '-') {
        neg = true;
        i = 1;
    }

    for (; i < s.size(); i++) {
        *this = (*this * Int128(10)) + Int128(s[i] - '0');
    }

    if (neg) *this = -*this;
}

bool Int128::operator==(const Int128& o) const { return lo == o.lo && hi == o.hi; }
bool Int128::operator!=(const Int128& o) const { return !(*this == o); }

bool Int128::operator<(const Int128& o) const {
    if (hi != o.hi) return hi < o.hi;
    return lo < o.lo;
}

bool Int128::operator>(const Int128& o) const { return o < *this; }
bool Int128::operator<=(const Int128& o) const { return !(*this > o); }
bool Int128::operator>=(const Int128& o) const { return !(*this < o); }

Int128::operator int64_t() const {
    return static_cast<int64_t>(lo);
}

Int128::operator double() const {
    return (double)hi * 18446744073709551616.0 + (double)lo;
}

Int128 Int128::operator-() const {
    uint64_t nlo = ~lo + 1;
    uint64_t nhi = ~hi + (nlo == 0);
    return from_parts(nlo, nhi);
}

Int128 Int128::operator+(const Int128& o) const {
    uint64_t nlo = lo + o.lo;
    uint64_t carry = (nlo < lo);
    uint64_t nhi = hi + o.hi + carry;
    return from_parts(nlo, nhi);
}

Int128& Int128::operator+=(const Int128& o) {
    *this = *this + o;
    return *this;
}

Int128 Int128::operator-(const Int128& o) const {
    return *this + (-o);
}

Int128& Int128::operator-=(const Int128& o) {
    *this = *this - o;
    return *this;
}

Int128 Int128::operator*(const Int128& o) const {
    bool neg = negative() ^ o.negative();

    Int128 a = negative() ? -(*this) : *this;
    Int128 b = o.negative() ? -o : o;

    Int128 res(0);

    for (int i = 0; i < 128; i++) {
        bool bit = (i < 64)
            ? (b.lo >> i) & 1
            : (b.hi >> (i - 64)) & 1;

        if (bit) {
            Int128 temp = a;

            for (int j = 0; j < i; j++) {
                uint64_t carry = (temp.lo >> 63) & 1;
                temp.lo <<= 1;
                temp.hi = (temp.hi << 1) | carry;
            }

            res += temp;
        }
    }

    return neg ? -res : res;
}

Int128& Int128::operator*=(const Int128& o) {
    *this = *this * o;
    return *this;
}

Int128 Int128::operator/(const Int128& o) const {
    bool neg = negative() ^ o.negative();

    Int128 dividend = negative() ? -(*this) : *this;
    Int128 divisor  = o.negative() ? -o : o;

    Int128 q(0);
    Int128 cur(0);

    for (int i = 127; i >= 0; i--) {
        uint64_t carry = (cur.lo >> 63) & 1;
        cur.lo <<= 1;
        cur.hi = (cur.hi << 1) | carry;

        bool bit = (i < 64)
            ? (dividend.lo >> i) & 1
            : (dividend.hi >> (i - 64)) & 1;

        cur.lo |= bit;

        if (!(cur < divisor)) {
            cur = cur - divisor;

            if (i < 64) q.lo |= (1ULL << i);
            else q.hi |= (1ULL << (i - 64));
        }
    }

    return neg ? -q : q;
}

Int128& Int128::operator/=(const Int128& o) {
    *this = *this / o;
    return *this;
}

Int128 Int128::div10() const {
    Int128 divisor(10);
    Int128 q(0);
    Int128 cur(0);

    for (int i = 127; i >= 0; i--) {
        uint64_t carry = (cur.lo >> 63) & 1;
        cur.lo <<= 1;
        cur.hi = (cur.hi << 1) | carry;

        bool bit = (i < 64)
            ? (lo >> i) & 1
            : (hi >> (i - 64)) & 1;

        cur.lo |= bit;

        if (!(cur < divisor)) {
            cur = cur - divisor;

            if (i < 64) q.lo |= (1ULL << i);
            else q.hi |= (1ULL << (i - 64));
        }
    }

    return q;
}

std::string Int128::str() const {
    if (*this == Int128(0)) return "0";

    Int128 x = *this;
    bool neg = x.negative();

    if (neg) x = -x;

    std::string s;

    while (!(x == Int128(0))) {
        uint64_t rem = 0;
        uint64_t cur_hi = x.hi;
        uint64_t cur_lo = x.lo;

        for (int i = 127; i >= 0; i--) {
            rem = (rem << 1) | ((i >= 64)
                ? (cur_hi >> (i - 64)) & 1
                : (cur_lo >> i) & 1);

            if (rem >= 10) rem -= 10;
        }

        s.push_back(char('0' + rem));
        x = x.div10();
    }

    if (neg) s.push_back('-');
    std::reverse(s.begin(), s.end());
    return s;
}

std::ostream& operator<<(std::ostream& os, const Int128& v) {
    return os << v.str();
}

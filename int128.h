#ifndef INT128_H
#define INT128_H

#include <iostream>
#include <string>
#include <cstdint>
#include <stdexcept>
#include <algorithm> // Для std::reverse

class Int128 {
public:
    uint64_t low;
    uint64_t high;

    Int128() : low(0), high(0) {}

    Int128(int64_t val) : low(static_cast<uint64_t>(val)), high(val < 0 ? ~0ull : 0ull) {}

    Int128(std::string_view s) : low(0), high(0) {
        bool is_neg = false;
        size_t i = 0;
        if (!s.empty() && s[0] == '-') {
            is_neg = true;
            i = 1;
        }
        for (; i < s.size(); ++i) {
            if (s[i] >= '0' && s[i] <= '9') {
                *this = *this * Int128(10) + Int128(static_cast<int64_t>(s[i] - '0'));
            }
        }
        if (is_neg) {
            *this = -*this;
        }
    }

    explicit operator int64_t() const {
        return static_cast<int64_t>(low);
    }

    explicit operator double() const {
        if (high & (1ull << 63)) {
             return -static_cast<double>(Int128(-*this));
        }
        return static_cast<double>(high) * (static_cast<double>(1ull << 63) * 2.0) + static_cast<double>(low);
    }

    std::string str() const {
        if (low == 0 && high == 0) return "0";
        bool neg = is_negative();
        Int128 tmp = neg ? -*this : *this;
        std::string res;
        while (tmp.low != 0 || tmp.high != 0) {
            Int128 rem;
            divide(tmp, Int128(10), tmp, rem);
            res.push_back('0' + static_cast<char>(rem.low));
        }
        if (neg) res.push_back('-');
        std::reverse(res.begin(), res.end());
        return res;
    }

    bool is_negative() const {
        return (high >> 63) & 1;
    }

    bool operator==(const Int128& other) const {
        return low == other.low && high == other.high;
    }
    bool operator!=(const Int128& other) const {
        return !(*this == other);
    }

    Int128 operator-() const {
        Int128 res;
        res.low = ~low + 1;
        res.high = ~high + (res.low == 0 ? 1 : 0);
        return res;
    }

    Int128 operator+(const Int128& other) const {
        Int128 res;
        res.low = low + other.low;
        uint64_t carry = (res.low < low) ? 1 : 0;
        res.high = high + other.high + carry;
        return res;
    }

    Int128& operator+=(const Int128& other) {
        *this = *this + other;
        return *this;
    }

    Int128 operator-(const Int128& other) const {
        return *this + (-other);
    }

    Int128& operator-=(const Int128& other) {
        *this = *this - other;
        return *this;
    }

    Int128 operator*(const Int128& other) const {
        uint64_t a0 = low & 0xFFFFFFFFull;
        uint64_t a1 = low >> 32;
        uint64_t b0 = other.low & 0xFFFFFFFFull;
        uint64_t b1 = other.low >> 32;

        uint64_t p00 = a0 * b0;
        uint64_t p01 = a0 * b1;
        uint64_t p10 = a1 * b0;
        uint64_t p11 = a1 * b1;

        Int128 res;
        res.low = p00;
        res.high = high * other.low + low * other.high;
        res.high += p11 + (p01 >> 32) + (p10 >> 32);

        Int128 mid_term;
        uint64_t mid = (p01 & 0xFFFFFFFFull) + (p10 & 0xFFFFFFFFull);
        mid_term.low = mid << 32;
        mid_term.high = mid >> 32;

        res = res + mid_term;
        return res;
    }

    Int128& operator*=(const Int128& other) {
        *this = *this * other;
        return *this;
    }

    Int128 operator/(const Int128& other) const {
        Int128 quotient, remainder;
        divide(*this, other, quotient, remainder);
        return quotient;
    }

    Int128& operator/=(const Int128& other) {
        *this = *this / other;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Int128& val) {
        os << val.str();
        return os;
    }

private:
    static void divide(Int128 n, Int128 d, Int128& q, Int128& r) {
        q = Int128(0);
        r = Int128(0);
        bool neg_n = n.is_negative();
        bool neg_d = d.is_negative();
        if (neg_n) n = -n;
        if (neg_d) d = -d;
        if (d == Int128(0)) return;

        for (int i = 127; i >= 0; --i) {
            r = r << 1;
            uint64_t bit;
            if (i >= 64) bit = (n.high >> (i - 64)) & 1;
            else bit = (n.low >> i) & 1;
            if (bit) r.low |= 1;

            if (r >= d) {
                r = r - d;
                if (i >= 64) q.high |= (1ull << (i - 64));
                else q.low |= (1ull << i);
            }
        }
        if (neg_n != neg_d) q = -q;
    }

    Int128 operator<<(int shift) const {
        if (shift == 0) return *this;
        if (shift >= 128) return Int128(0);
        if (shift >= 64) {
            Int128 res;
            res.high = low << (shift - 64);
            return res;
        }
        Int128 res;
        res.high = (high << shift) | (low >> (64 - shift));
        res.low = low << shift;
        return res;
    }

    bool operator>=(const Int128& other) const { return !(*this < other); }
    bool operator<(const Int128& other) const {
        if (high < other.high) return true;
        if (high > other.high) return false;
        return low < other.low;
    }
};

#endif

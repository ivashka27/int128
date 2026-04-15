#include "int128.h"
#include <stdexcept>
#include <string>
#include <algorithm>
#include <cctype>
#include <iostream>

namespace {
    uint64_t add_carry(uint64_t a, uint64_t b, bool& carry) {
        uint64_t res = a + b;
        carry = res < a;
        return res;
    }
    
    uint64_t sub_borrow(uint64_t a, uint64_t b, bool& borrow) {
        uint64_t res = a - b;
        borrow = res > a;
        return res;
    }
}

Int128::Int128() noexcept : sign_(false), hi_(0), lo_(0) {}

Int128::Int128(int64_t value) noexcept {
    if (value >= 0) {
        sign_ = false;
        lo_ = static_cast<uint64_t>(value);
        hi_ = 0;
    } else {
        sign_ = true;
        uint64_t mag = static_cast<uint64_t>(value);
        mag = -mag;
        lo_ = mag;
        hi_ = 0;
    }
}

Int128::Int128(bool sign, uint64_t hi, uint64_t lo) noexcept : sign_(sign), hi_(hi), lo_(lo) {}

bool Int128::lt_mag(uint64_t a_hi, uint64_t a_lo, uint64_t b_hi, uint64_t b_lo) {
    return (a_hi < b_hi) || (a_hi == b_hi && a_lo < b_lo);
}

void Int128::add_mag(uint64_t a_hi, uint64_t a_lo, uint64_t b_hi, uint64_t b_lo, uint64_t& out_hi, uint64_t& out_lo) {
    bool c;
    out_lo = add_carry(a_lo, b_lo, c);
    out_hi = a_hi + b_hi + (c ? 1 : 0);
}

void Int128::sub_mag(uint64_t a_hi, uint64_t a_lo, uint64_t b_hi, uint64_t b_lo, uint64_t& out_hi, uint64_t& out_lo) {
    bool b;
    out_lo = sub_borrow(a_lo, b_lo, b);
    out_hi = a_hi - b_hi - (b ? 1 : 0);
}

Int128 Int128::from_abs_string(std::string_view str) {
    uint64_t hi = 0, lo = 0;
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Invalid character in number string");
        }
        int digit = c - '0';
        uint64_t hi2 = (hi << 1) | (lo >> 63);
        uint64_t lo2 = lo << 1;
        uint64_t hi8 = (hi << 3) | (lo >> 61);
        uint64_t lo8 = lo << 3;
        bool c1;
        uint64_t new_lo = add_carry(lo8, lo2, c1);
        uint64_t new_hi = hi8 + hi2 + (c1 ? 1 : 0);
        bool c2;
        lo = add_carry(new_lo, digit, c2);
        hi = new_hi + c2;
    }
    return Int128(false, hi, lo);
}

Int128::Int128(std::string_view str) {
    size_t pos = 0;
    while (pos < str.size() && std::isspace(static_cast<unsigned char>(str[pos]))) ++pos;
    bool negative = false;
    if (pos < str.size() && str[pos] == '-') { negative = true; ++pos; }
    while (pos < str.size() && str[pos] == '0') ++pos;
    if (pos == str.size()) { sign_ = false; hi_ = 0; lo_ = 0; return; }
    Int128 mag = from_abs_string(str.substr(pos));
    sign_ = negative && !(mag.hi_ == 0 && mag.lo_ == 0);
    hi_ = mag.hi_;
    lo_ = mag.lo_;
}

Int128::operator int64_t() const noexcept {
    int64_t res = static_cast<int64_t>(lo_);
    return sign_ ? -res : res;
}

Int128::operator double() const noexcept {
    double d = static_cast<double>(lo_) + static_cast<double>(hi_) * 18446744073709551616.0;
    return sign_ ? -d : d;
}

std::string Int128::str() const {
    if (hi_ == 0 && lo_ == 0) return "0";
    std::string digits;
    uint64_t h = hi_, l = lo_;
    while (h != 0 || l != 0) {
        uint64_t rem = 0;
        uint64_t nh = 0, nl = 0;
        for (int i = 63; i >= 0; --i) {
            rem = (rem << 1) | ((h >> i) & 1);
            uint64_t q = rem / 10;
            rem = rem % 10;
            if (q) nh |= (1ULL << i);
        }
        for (int i = 63; i >= 0; --i) {
            rem = (rem << 1) | ((l >> i) & 1);
            uint64_t q = rem / 10;
            rem = rem % 10;
            if (q) nl |= (1ULL << i);
        }
        digits += static_cast<char>('0' + rem);
        h = nh; l = nl;
    }
    if (sign_) digits += '-';
    std::reverse(digits.begin(), digits.end());
    return digits;
}

Int128 Int128::operator+(const Int128& other) const {
    if (sign_ == other.sign_) {
        uint64_t rh, rl;
        add_mag(hi_, lo_, other.hi_, other.lo_, rh, rl);
        return Int128(sign_, rh, rl);
    } else {
        bool a_ge_b = !lt_mag(hi_, lo_, other.hi_, other.lo_);
        uint64_t rh, rl;
        if (a_ge_b) {
            sub_mag(hi_, lo_, other.hi_, other.lo_, rh, rl);
            return Int128(sign_, rh, rl);
        } else {
            sub_mag(other.hi_, other.lo_, hi_, lo_, rh, rl);
            return Int128(other.sign_, rh, rl);
        }
    }
}

Int128& Int128::operator+=(const Int128& other) { *this = *this + other; return *this; }

Int128 Int128::operator-(const Int128& other) const {
    return *this + (-other);
}

Int128& Int128::operator-=(const Int128& other) { *this = *this - other; return *this; }

Int128 Int128::operator*(const Int128& other) const {
    uint64_t a0 = lo_ & 0xFFFFFFFF, a1 = lo_ >> 32;
    uint64_t a2 = hi_ & 0xFFFFFFFF, a3 = hi_ >> 32;
    uint64_t b0 = other.lo_ & 0xFFFFFFFF, b1 = other.lo_ >> 32;
    uint64_t b2 = other.hi_ & 0xFFFFFFFF, b3 = other.hi_ >> 32;

    uint64_t p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
    uint64_t p02 = a0 * b2, p03 = a0 * b3, p12 = a1 * b2; 
    uint64_t p20 = a2 * b0, p21 = a2 * b1;
    uint64_t p30 = a3 * b0;

    uint64_t c0 = p00 & 0xFFFFFFFF;
    uint64_t carry = (p00 >> 32) + (p01 & 0xFFFFFFFF) + (p10 & 0xFFFFFFFF);
    uint64_t c1 = carry & 0xFFFFFFFF;
    carry = (carry >> 32) + (p01 >> 32) + (p10 >> 32) + (p11 & 0xFFFFFFFF) + (p02 & 0xFFFFFFFF) + (p20 & 0xFFFFFFFF);
    uint64_t c2 = carry & 0xFFFFFFFF;
    carry = (carry >> 32) + (p11 >> 32) + (p02 >> 32) + (p20 >> 32) + (p03 & 0xFFFFFFFF) + (p12 & 0xFFFFFFFF) + (p21 & 0xFFFFFFFF) + (p30 & 0xFFFFFFFF);
    uint64_t c3 = carry & 0xFFFFFFFF;

    uint64_t res_lo = c0 | (c1 << 32);
    uint64_t res_hi = c2 | (c3 << 32);
    return Int128(sign_ ^ other.sign_, res_hi, res_lo);
}

Int128& Int128::operator*=(const Int128& other) { *this = *this * other; return *this; }

Int128 Int128::operator/(const Int128& other) const {
    if (other.hi_ == 0 && other.lo_ == 0) throw std::invalid_argument("Division by zero");
    if (lt_mag(hi_, lo_, other.hi_, other.lo_)) return Int128(false, 0, 0);
    uint64_t qh = 0, ql = 0, rh = 0, rl = 0;
    for (int bit = 127; bit >= 0; --bit) {
        bool dbit = (bit >= 64) ? ((hi_ >> (bit - 64)) & 1) : ((lo_ >> bit) & 1);
        rh = (rh << 1) | (rl >> 63);
        rl = (rl << 1) | dbit;
        if (!lt_mag(rh, rl, other.hi_, other.lo_)) {
            sub_mag(rh, rl, other.hi_, other.lo_, rh, rl);
            if (bit >= 64) qh |= (1ULL << (bit - 64));
            else ql |= (1ULL << bit);
        }
    }
    return Int128(sign_ ^ other.sign_, qh, ql);
}

Int128& Int128::operator/=(const Int128& other) { *this = *this / other; return *this; }

Int128 Int128::operator-() const {
    if (hi_ == 0 && lo_ == 0) return *this;
    return Int128(!sign_, hi_, lo_);
}

bool Int128::operator==(const Int128& other) const noexcept {
    return sign_ == other.sign_ && hi_ == other.hi_ && lo_ == other.lo_;
}

bool Int128::operator!=(const Int128& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Int128& value) {
    return os << value.str().c_str();
}
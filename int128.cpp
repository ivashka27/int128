#include "int128.hpp"

#include <stdexcept>
#include <cctype>
#include <ostream>
#include <algorithm>

Int128::Int128() : lo_(0), hi_(0) {}
Int128::Int128(int64_t value) {
    lo_ = static_cast<uint64_t>(value);
    hi_ = (value < 0 ? -1 : 0);
}
Int128::Int128(std::string_view str) : lo_(0), hi_(0) {
    if (str.empty()) {
        return;
    }

    bool negative = false;
    size_t pos = 0;

    if (str[pos] == '-') {
        negative = true;
        ++pos;
    } else if (str[pos] == '+') {
        ++pos;
    }

    for (; pos < str.size(); ++pos) {
        char c = str[pos];
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            continue;
        }

        int digit = c - '0';

        *this *= Int128(10);
        *this += Int128(digit);
    }

    if (negative) {
        *this = -(*this);
    }
}

Int128 Int128::operator+(const Int128& other) const {
    Int128 result;

    result.lo_ = lo_ + other.lo_;

    uint64_t carry = (result.lo_ < lo_) ? 1 : 0;

    result.hi_ = hi_ + other.hi_ + carry;

    return result;
}
Int128& Int128::operator+=(const Int128& other) {
    *this = *this + other;
    return *this;
}

Int128 Int128::operator-(const Int128& other) const {
    Int128 result = *this;
    result -= other;
    return result;
}
Int128& Int128::operator-=(const Int128& other) {
    uint64_t old_lo = lo_;

    lo_ -= other.lo_;

    uint64_t borrow = (old_lo < other.lo_) ? 1 : 0;

    hi_ -= other.hi_ + borrow;

    return *this;
}
Int128 Int128::operator-() const {
    Int128 result;

    result.lo_ = ~lo_;
    result.hi_ = ~hi_;

    result += Int128(1);

    return result;
}

static void mul64(uint64_t a, uint64_t b, uint64_t& lo, uint64_t& hi) {
    uint64_t a_lo = static_cast<uint32_t>(a);
    uint64_t a_hi = a >> 32;
    uint64_t b_lo = static_cast<uint32_t>(b);
    uint64_t b_hi = b >> 32;

    uint64_t p0 = a_lo * b_lo;
    uint64_t p1 = a_lo * b_hi;
    uint64_t p2 = a_hi * b_lo;
    uint64_t p3 = a_hi * b_hi;

    uint64_t middle = (p0 >> 32) + (uint32_t)p1 + (uint32_t)p2;

    hi = p3 + (p1 >> 32) + (p2 >> 32) + (middle >> 32);
    lo = (middle << 32) | (uint32_t)p0;
}
Int128 Int128::operator*(const Int128& other) const {
    bool neg = (is_negative() ^ other.is_negative());

    Int128 a = abs();
    Int128 b = other.abs();

    uint64_t lo_lo_lo, lo_lo_hi;
    mul64(a.lo_, b.lo_, lo_lo_lo, lo_lo_hi);

    uint64_t lo_hi_lo, lo_hi_hi;
    mul64(a.lo_, (uint64_t)b.hi_, lo_hi_lo, lo_hi_hi);

    uint64_t hi_lo_lo, hi_lo_hi;
    mul64((uint64_t)a.hi_, b.lo_, hi_lo_lo, hi_lo_hi);

    Int128 result;
    result.lo_ = lo_lo_lo;

    uint64_t carry = 0;

    uint64_t sum = lo_lo_hi;

    uint64_t old = sum;
    sum += lo_hi_lo;
    if (sum < old) carry++;

    old = sum;
    sum += hi_lo_lo;
    if (sum < old) carry++;

    result.hi_ = (int64_t)sum;

    result.hi_ += lo_hi_hi;
    result.hi_ += hi_lo_hi;
    result.hi_ += carry;

    if (neg) {
        result = -result;
    }

    return result;
}

bool Int128::operator<(const Int128& other) const {
    if (hi_ != other.hi_) {
        return hi_ < other.hi_;
    }
    return lo_ < other.lo_;
}
Int128 Int128::operator/(const Int128& other) const {
    bool neg = is_negative() ^ other.is_negative();

    Int128 a = abs();
    Int128 b = other.abs();

    if (a < b) {
        return Int128(0);
    }

    Int128 quotient = 0;

    while (!(a < b)) {

        Int128 current = b;
        Int128 multiple = 1;

        while (true) {
            Int128 next = current + current;
            if (next < current || a < next) {
                break;
            }
            current = next;
            multiple = multiple + multiple;
        }

        a = a - current;
        quotient = quotient + multiple;
    }

    if (neg) {
        quotient = -quotient;
    }

    return quotient;
}

Int128& Int128::operator*=(const Int128& other) {
    *this = *this * other;
    return *this;
}
Int128& Int128::operator/=(const Int128& other) {
    *this = *this / other;
    return *this;
}

bool Int128::operator==(const Int128& other) const {
    return hi_ == other.hi_ && lo_ == other.lo_;
}
bool Int128::operator!=(const Int128& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Int128& value) {
    return os << value.str();
}

std::string Int128::str() const {
    if (*this == Int128(0)) {
        return "0";
    }

    bool neg = is_negative();
    Int128 x = neg ? -(*this) : *this;

    std::string result;

    while (!(x == Int128(0))) {
        Int128 q = x / Int128(10);
        Int128 r = x - q * Int128(10);

        char digit = char((int64_t)r + '0');

        result.push_back(digit);

        x = q;
    }

    if (neg) {
        result.push_back('-');
    }

    std::reverse(result.begin(), result.end());
    return result;
}

Int128::operator int64_t() const {
    if (hi_ > 0 || hi_ < -1) {
        throw std::overflow_error("Int128 does not fit into int64_t");
    }

    if (hi_ == -1 && lo_ != 0) {
        throw std::overflow_error("Int128 does not fit into int64_t");
    }

    return static_cast<int64_t>(lo_);
}
Int128::operator double() const {
    double result = static_cast<double>(static_cast<int64_t>(hi_)) * 18446744073709551616.0;
    result += static_cast<double>(lo_);
    return result;
}//18446744073709551616.0 = 2^64

bool Int128::is_negative() const {
    return hi_ < 0;
}
Int128 Int128::abs() const {
    return is_negative() ? -(*this) : *this;
}
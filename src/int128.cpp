#include "int128.hpp"
#include <algorithm>
#include <stdexcept>

Int128::Int128() : low_(0), high_(0) {}
Int128::Int128(int64_t v) : low_(static_cast<uint64_t>(v)), high_(v < 0 ? -1 : 0) {}
Int128::Int128(uint64_t low, int64_t high) : low_(low), high_(high) {}

Int128::Int128(std::string_view s) : low_(0), high_(0) {
    bool negative = false;
    size_t i = 0;
    if (!s.empty() && s[0] == '-') {
        negative = true;
        i = 1;
    }
    for (; i < s.size(); ++i) {
        *this *= 10;
        *this += (s[i] - '0');
    }
    if (negative) *this = -*this;
}

Int128::operator int64_t() const { return static_cast<int64_t>(low_); }
Int128::operator double() const {
    return static_cast<double>(high_) * 18446744073709551616.0 + static_cast<double>(low_);
}

Int128& Int128::operator+=(const Int128& other) {
    uint64_t old_low = low_;
    low_ += other.low_;
    high_ += other.high_ + (low_ < old_low ? 1 : 0);
    return *this;
}

Int128 Int128::operator-() const {
    return Int128(~low_ + 1, ~high_ + (low_ == 0 ? 1 : 0));
}

Int128& Int128::operator-=(const Int128& other) {
    return *this += (-other);
}

Int128& Int128::operator*=(const Int128& other) {
    uint64_t a_lo = low_ & 0xFFFFFFFF;
    uint64_t a_hi = low_ >> 32;
    uint64_t b_lo = other.low_ & 0xFFFFFFFF;
    uint64_t b_hi = other.low_ >> 32;

    uint64_t res_low = a_lo * b_lo;
    uint64_t carry = res_low >> 32;
    res_low &= 0xFFFFFFFF;

    uint64_t mid1 = a_hi * b_lo + carry;
    uint64_t mid2 = a_lo * b_hi;
    
    res_low |= ((mid1 + mid2) << 32);
    
    high_ = high_ * other.low_ + low_ * other.high_ + ( (a_hi * b_hi) + ((mid1 + mid2) >> 32) );
    low_ = res_low;
    return *this;
}

std::pair<Int128, Int128> Int128::divmod(Int128 lhs, Int128 rhs) {
    bool res_neg = (lhs.high_ < 0) ^ (rhs.high_ < 0);
    if (lhs.high_ < 0) lhs = -lhs;
    if (rhs.high_ < 0) rhs = -rhs;

    Int128 quotient(0), remainder(0);
    for (int i = 127; i >= 0; --i) {
        remainder = (remainder + remainder);
        if ((i < 64 && (lhs.low_ & (1ULL << i))) || (i >= 64 && (lhs.high_ & (1ULL << (i - 64))))) {
            remainder.low_ |= 1;
        }
        if (remainder >= rhs) {
            remainder -= rhs;
            if (i < 64) quotient.low_ |= (1ULL << i);
            else quotient.high_ |= (1ULL << (i - 64));
        }
    }
    if (res_neg) quotient = -quotient;
    return {quotient, remainder};
}

Int128& Int128::operator/=(const Int128& other) {
    *this = divmod(*this, other).first;
    return *this;
}

std::string Int128::str() const {
    if (*this == 0) return "0";
    Int128 temp = *this;
    bool neg = false;
    if (temp.high_ < 0) { neg = true; temp = -temp; }
    std::string s;
    while (temp > 0) {
        auto [q, r] = divmod(temp, 10);
        s += std::to_string(static_cast<int64_t>(r.low_));
        temp = q;
    }
    if (neg) s += '-';
    std::reverse(s.begin(), s.end());
    return s;
}

bool Int128::operator==(const Int128& other) const { return low_ == other.low_ && high_ == other.high_; }
bool Int128::operator!=(const Int128& other) const { return !(*this == other); }
bool Int128::operator<(const Int128& other) const {
    if (high_ != other.high_) return high_ < other.high_;
    return low_ < other.low_;
}
bool Int128::operator>(const Int128& other) const { return other < *this; }
bool Int128::operator>=(const Int128& other) const { return !(*this < other); }

Int128 operator+(Int128 lhs, const Int128& rhs) { return lhs += rhs; }
Int128 operator-(Int128 lhs, const Int128& rhs) { return lhs -= rhs; }
Int128 operator*(Int128 lhs, const Int128& rhs) { return lhs *= rhs; }
Int128 operator/(Int128 lhs, const Int128& rhs) { return lhs /= rhs; }

std::ostream& operator<<(std::ostream& os, const Int128& val) { return os << val.str(); }
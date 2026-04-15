#include "Int128.hpp"
#include <algorithm>
#include <stdexcept>

Int128::Int128() : high_(0), low_(0) {}

Int128::Int128(int64_t val) {
    if (val < 0) {
        high_ = -1;
    } else {
        high_ = 0;
    }
    low_ = static_cast<uint64_t>(val);
}

Int128::Int128(std::string_view str) : high_(0), low_(0) {
    if (str.empty()) {
        return;
    }
    
    bool is_neg = (str[0] == '-');
    size_t idx = (is_neg || str[0] == '+') ? 1 : 0;
    
    for (; idx < str.length(); ++idx) {
        *this *= 10;
        *this += Int128(str[idx] - '0');
    }
    
    if (is_neg) {
        invert_sign();
    }
}

void Int128::invert_sign() {
    low_ = ~low_ + 1;
    if (low_ == 0) {
        high_ = ~high_ + 1;
    } else {
        high_ = ~high_;
    }
}

bool Int128::is_less_than_zero() const {
    return high_ < 0;
}

Int128::operator int64_t() const {
    return static_cast<int64_t>(low_);
}

Int128::operator double() const {
    const double two_to_64 = 18446744073709551616.0;
    double lower_part = static_cast<double>(low_);
    double upper_part = static_cast<double>(high_) * two_to_64;
    return upper_part + lower_part;
}

std::string Int128::str() const {
    if (high_ == 0 && low_ == 0) {
        return "0";
    }
    
    Int128 copy = *this;
    bool sign_flag = copy.is_less_than_zero();
    if (sign_flag) {
        copy.invert_sign();
    }
    
    std::string result;
    Int128 base(10);
    Int128 quo, rem;
    
    while (copy.high_ != 0 || copy.low_ != 0) {
        divide_with_remainder(copy, base, quo, rem);
        result.push_back(static_cast<char>(static_cast<int64_t>(rem) + '0'));
        copy = quo;
    }
    
    if (sign_flag) {
        result.push_back('-');
    }
    
    std::reverse(result.begin(), result.end());
    return result;
}

Int128& Int128::operator+=(const Int128& other) {
    uint64_t current_low = low_;
    low_ += other.low_;
    high_ += other.high_;
    if (low_ < current_low) {
        high_ += 1;
    }
    return *this;
}

Int128& Int128::operator-=(const Int128& other) {
    uint64_t current_low = low_;
    low_ -= other.low_;
    high_ -= other.high_;
    if (low_ > current_low) {
        high_ -= 1;
    }
    return *this;
}

Int128& Int128::operator*=(const Int128& other) {
    uint64_t p1 = low_ & 0xFFFFFFFF;
    uint64_t p2 = low_ >> 32;
    uint64_t p3 = other.low_ & 0xFFFFFFFF;
    uint64_t p4 = other.low_ >> 32;

    uint64_t m1 = p1 * p3;
    uint64_t m2 = p1 * p4;
    uint64_t m3 = p2 * p3;
    uint64_t m4 = p2 * p4;

    uint64_t cross_sum = m2 + (m1 >> 32);
    uint64_t over = (cross_sum < m2) ? (1ULL << 32) : 0;
    
    cross_sum += m3;
    over += (cross_sum < m3) ? (1ULL << 32) : 0;

    low_ = (cross_sum << 32) | (m1 & 0xFFFFFFFF);
    high_ = (high_ * other.low_) + (low_ * other.high_) + m4 + (cross_sum >> 32) + over;

    return *this;
}

void Int128::divide_with_remainder(Int128 dividend, Int128 divisor, Int128& quotient, Int128& remainder) {
    quotient = Int128(0);
    remainder = Int128(0);
    
    if (divisor.high_ == 0 && divisor.low_ == 0) {
        return;
    }
    
    for (int step = 127; step >= 0; --step) {
        uint64_t prev_rem_low = remainder.low_;
        remainder.low_ <<= 1;
        remainder.high_ = (remainder.high_ << 1) | (prev_rem_low >> 63);
        
        uint64_t current_bit = (step < 64) ? ((dividend.low_ >> step) & 1) : ((dividend.high_ >> (step - 64)) & 1);
        remainder.low_ |= current_bit;
        
        if (divisor <= remainder) {
            remainder -= divisor;
            if (step < 64) {
                quotient.low_ |= (1ULL << step);
            } else {
                quotient.high_ |= (1ULL << (step - 64));
            }
        }
    }
}

Int128& Int128::operator/=(const Int128& other) {
    bool dividend_neg = is_less_than_zero();
    bool divisor_neg = other.is_less_than_zero();
    
    Int128 d1 = *this;
    Int128 d2 = other;
    
    if (dividend_neg) d1.invert_sign();
    if (divisor_neg) d2.invert_sign();
    
    Int128 q, r;
    divide_with_remainder(d1, d2, q, r);
    *this = q;
    
    if (dividend_neg != divisor_neg && (high_ != 0 || low_ != 0)) {
        invert_sign();
    }
    return *this;
}

Int128 operator+(Int128 a, const Int128& b) {
    a += b;
    return a;
}

Int128 operator-(Int128 a, const Int128& b) {
    a -= b;
    return a;
}

Int128 operator*(Int128 a, const Int128& b) {
    a *= b;
    return a;
}

Int128 operator/(Int128 a, const Int128& b) {
    a /= b;
    return a;
}

Int128 Int128::operator-() const {
    Int128 temp = *this;
    temp.invert_sign();
    return temp;
}

bool operator==(const Int128& a, const Int128& b) {
    return (a.high_ == b.high_) && (a.low_ == b.low_);
}

bool operator!=(const Int128& a, const Int128& b) {
    return !(a == b);
}

bool operator<(const Int128& a, const Int128& b) {
    if (a.high_ == b.high_) {
        return a.low_ < b.low_;
    }
    return a.high_ < b.high_;
}

bool operator<=(const Int128& a, const Int128& b) {
    return (a < b) || (a == b);
}

std::ostream& operator<<(std::ostream& stream, const Int128& number) {
    stream << number.str();
    return stream;
}
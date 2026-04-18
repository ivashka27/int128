#include "int128.h"
#include <cmath>
#include <sstream>
#include <cassert>

Int128::Int128(std::string_view s) : low(0), high(0) {
    if (s.empty()) return;
    
    bool negative = false;
    size_t i = 0;
    if (s[0] == '-') {
        negative = true;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }
    
    while (i < s.size() && s[i] == '0') i++;
    if (i == s.size()) return;
    
    for (; i < s.size(); ++i) {
        uint8_t digit = s[i] - '0';
        
        Int128 multiplied_by_10 = *this;
        multiplied_by_10.low <<= 1;
        multiplied_by_10.high = (multiplied_by_10.high << 1) | (multiplied_by_10.low >> 63);
        multiplied_by_10.low <<= 2;
        multiplied_by_10.high = (multiplied_by_10.high << 2) | (multiplied_by_10.low >> 62);
        Int128 temp = multiplied_by_10;
        multiplied_by_10.low <<= 1;
        multiplied_by_10.high = (multiplied_by_10.high << 1) | (multiplied_by_10.low >> 63);
        multiplied_by_10 += temp;
        
        *this = multiplied_by_10;
        *this += Int128(static_cast<int64_t>(digit));
    }
    
    if (negative) *this = -(*this);
}

Int128::operator double() const {
    if (*this == Int128(0)) return 0.0;
    
    bool negative = is_negative();
    Int128 abs_val = negative ? -(*this) : *this;
    
    double result = 0.0;
    double power = 1.0;
    Int128 temp = abs_val;
    
    while (temp > Int128(0)) {
        Int128 remainder;
        Int128 quotient;
        div_mod_128(temp, Int128(10), quotient, remainder);
        result += static_cast<int64_t>(remainder.low) * power;
        power *= 10.0;
        temp = quotient;
    }
    
    return negative ? -result : result;
}

Int128 Int128::operator-() const {
    if (low == 0 && high == 0) return *this;
    return Int128(0) - *this;
}

Int128& Int128::operator+=(const Int128& other) {
    uint64_t old_low = low;
    low += other.low;
    high += other.high + (low < old_low ? 1 : 0);
    return *this;
}

Int128& Int128::operator-=(const Int128& other) {
    uint64_t old_low = low;
    low -= other.low;
    high -= other.high + (low > old_low ? 1 : 0);
    return *this;
}

Int128& Int128::operator*=(const Int128& other) {
    bool neg_a = is_negative();
    bool neg_b = other.is_negative();
    bool result_negative = neg_a ^ neg_b;
    
    Int128 a = neg_a ? -(*this) : *this;
    Int128 b = neg_b ? -other : other;
    
    uint64_t a_low = a.low & 0xFFFFFFFF;
    uint64_t a_high = a.low >> 32;
    uint64_t b_low = b.low & 0xFFFFFFFF;
    uint64_t b_high = b.low >> 32;
    
    uint64_t a_high64 = static_cast<uint64_t>(a.high);
    uint64_t b_high64 = static_cast<uint64_t>(b.high);
    
    uint64_t p1 = a_low * b_low;
    uint64_t p2 = a_low * b_high;
    uint64_t p3 = a_high * b_low;
    uint64_t p4 = a_high * b_high;
    
    uint64_t p5 = a_low * b_high64;
    uint64_t p6 = a_high * b_high64;
    uint64_t p7 = a_high64 * b_low;
    uint64_t p8 = a_high64 * b_high;
    uint64_t p9 = a_high64 * b_high64;
    
    low = p1;
    uint64_t carry;
    
    carry = (p2 & 0xFFFFFFFF) << 32;
    low += carry;
    carry = (low < carry) ? 1 : 0;
    
    carry += (p2 >> 32);
    carry += (p3 & 0xFFFFFFFF);
    uint64_t high_temp = carry;
    carry = (high_temp < carry) ? 1 : 0;
    
    high_temp <<= 32;
    high_temp += (low >> 32);
    low = (low & 0xFFFFFFFF) | (high_temp << 32);
    carry += (high_temp >> 32);
    
    carry += (p3 >> 32);
    carry += p4;
    carry += p5;
    carry += p7;
    
    high_temp = carry + p6 + p8 + p9;
    high = static_cast<int64_t>(high_temp);
    
    if (result_negative) *this = -(*this);
    return *this;
}

void Int128::div_mod_128(const Int128& dividend, const Int128& divisor,
                          Int128& quotient, Int128& remainder) {
    
    bool neg_a = dividend.is_negative();
    bool neg_b = divisor.is_negative();
    bool neg_q = neg_a ^ neg_b;
    bool neg_r = neg_a;
    
    Int128 a = neg_a ? -dividend : dividend;
    Int128 b = neg_b ? -divisor : divisor;
    
    if (a < b) {
        quotient = Int128(0);
        remainder = dividend;
        return;
    }
    
    if (b == Int128(0)) {
        quotient = Int128(0);
        remainder = Int128(0);
        return;
    }
    
    quotient = Int128(0);
    remainder = Int128(0);
    
    for (int i = 127; i >= 0; --i) {
        remainder = remainder + remainder;
        if (a.high < 0 || (static_cast<uint64_t>(a.high) == 0 && (a.low >> 63))) {
            remainder.low |= 1;
        }
        a.low <<= 1;
        a.high = (a.high << 1) | (a.low >> 63);
        a.low &= ~(1ULL << 63);
        
        if (remainder >= b) {
            remainder -= b;
            if (i >= 64) {
                quotient.high |= (1ULL << (i - 64));
            } else {
                quotient.low |= (1ULL << i);
            }
        }
    }
    
    if (neg_q) quotient = -quotient;
    if (neg_r) remainder = -remainder;
}

Int128& Int128::operator/=(const Int128& other) {
    Int128 quotient, remainder;
    div_mod_128(*this, other, quotient, remainder);
    *this = quotient;
    return *this;
}

Int128& Int128::operator%=(const Int128& other) {
    Int128 quotient, remainder;
    div_mod_128(*this, other, quotient, remainder);
    *this = remainder;
    return *this;
}

bool Int128::operator<(const Int128& other) const {
    if (is_negative() != other.is_negative()) 
        return is_negative();
    
    if (high != other.high) 
        return high < other.high;
    
    return low < other.low;
}

std::string Int128::str() const {
    if (*this == Int128(0)) return "0";
    
    std::string result;
    bool negative = is_negative();
    Int128 temp = negative ? -(*this) : *this;
    
    while (temp > Int128(0)) {
        Int128 quotient, remainder;
        div_mod_128(temp, Int128(10), quotient, remainder);
        result += static_cast<char>('0' + static_cast<int64_t>(remainder.low));
        temp = quotient;
    }
    
    if (negative) result += '-';
    std::reverse(result.begin(), result.end());
    return result;
}

std::ostream& operator<<(std::ostream& os, const Int128& val) {
    return os << val.str();
}
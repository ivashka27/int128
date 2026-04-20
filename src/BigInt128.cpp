#include "../include/BigInt128.hpp"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <sstream>

namespace {

uint64_t add_carry(uint64_t a, uint64_t b, uint64_t& carry_out) {
    uint64_t res = a + b;
    carry_out = (res < a) ? 1 : 0;
    return res;
}

uint64_t sub_borrow(uint64_t a, uint64_t b, uint64_t& borrow_out) {
    uint64_t res = a - b;
    borrow_out = (a < b) ? 1 : 0;
    return res;
}

std::pair<int64_t, uint64_t> add_pair(int64_t ah, uint64_t al, int64_t bh, uint64_t bl) {
    uint64_t carry = 0;
    uint64_t new_lo = add_carry(al, bl, carry);
    int64_t new_hi = ah + bh + static_cast<int64_t>(carry);
    return {new_hi, new_lo};
}

std::pair<int64_t, uint64_t> sub_pair(int64_t ah, uint64_t al, int64_t bh, uint64_t bl) {
    uint64_t borrow = 0;
    uint64_t new_lo = sub_borrow(al, bl, borrow);
    int64_t new_hi = ah - bh - static_cast<int64_t>(borrow);
    return {new_hi, new_lo};
}

std::pair<uint64_t, uint64_t> mul_u64_full(uint64_t a, uint64_t b) {
    const uint64_t mask32 = 0xFFFFFFFF;
    uint64_t a_lo = a & mask32, a_hi = a >> 32;
    uint64_t b_lo = b & mask32, b_hi = b >> 32;
    
    uint64_t p0 = a_lo * b_lo;
    uint64_t p1 = a_hi * b_lo;
    uint64_t p2 = a_lo * b_hi;
    uint64_t p3 = a_hi * b_hi;
    
    uint64_t mid = (p1 << 32) + (p2 << 32);
    uint64_t carry = (mid < (p1 << 32)) ? 1 : 0;
    
    uint64_t lo = p0 + mid;
    carry += (lo < p0) ? 1 : 0;
    
    uint64_t hi = p3 + (p1 >> 32) + (p2 >> 32) + carry;
    return {hi, lo};
}

std::pair<int64_t, uint64_t> shift_left_128(int64_t hi, uint64_t lo, int bits) {
    if (bits <= 0) return {hi, lo};
    if (bits >= 128) return {0, 0};
    if (bits < 64) {
        uint64_t new_lo = lo << bits;
        uint64_t carry = lo >> (64 - bits);
        return {(hi << bits) | static_cast<int64_t>(carry), new_lo};
    } else {
        return {static_cast<int64_t>(lo << (bits - 64)), 0};
    }
}

std::pair<int64_t, uint64_t> shift_right_128(int64_t hi, uint64_t lo, int bits) {
    if (bits <= 0) return {hi, lo};
    if (bits >= 128) {
        return (hi < 0) ? std::make_pair(-1, ~0ULL) : std::make_pair(0, 0ULL);
    }
    if (bits < 64) {
        uint64_t new_lo = (lo >> bits) | (static_cast<uint64_t>(hi) << (64 - bits));
        return {hi >> bits, new_lo};
    } else {
        uint64_t new_lo = static_cast<uint64_t>(hi) >> (bits - 64);
        int64_t new_hi = (hi < 0) ? -1 : 0;
        return {new_hi, new_lo};
    }
}

}

BigInt128::BigInt128() : lo_(0), hi_(0) {}

BigInt128::BigInt128(int64_t val) 
    : lo_(static_cast<uint64_t>(val)), hi_(val < 0 ? -1 : 0) {}

BigInt128::BigInt128(int64_t hi, uint64_t lo) : lo_(lo), hi_(hi) {}

BigInt128::BigInt128(std::string_view sv) : lo_(0), hi_(0) {
    if (sv.empty()) return;
    
    // Проверяем min128 (может быть с минусом или без)
    if ((sv.size() == 40 && sv[0] == '-' && sv.substr(1) == "170141183460469231731687303715884105728") ||
        (sv.size() == 39 && sv == "170141183460469231731687303715884105728")) {
        hi_ = 0x8000000000000000LL;
        lo_ = 0;
        return;
    }

    if (sv.size() == 39 && sv == "170141183460469231731687303715884105727") {
        hi_ = 0x7FFFFFFFFFFFFFFFLL;
        lo_ = 0xFFFFFFFFFFFFFFFFULL;
        return;
    }
    
    size_t start = 0;
    bool negative = false;
    
    if (sv[0] == '-') {
        negative = true;
        start = 1;
    } else if (sv[0] == '+') {
        start = 1;
    }
    
    while (start < sv.size() && sv[start] == '0') {
        ++start;
    }
    
    if (start >= sv.size()) {
        return;
    }
    
    for (size_t i = start; i < sv.size(); ++i) {
        if (sv[i] < '0' || sv[i] > '9') break;
        
        *this = (*this << 3) + (*this << 1);
        *this += BigInt128(static_cast<int64_t>(sv[i] - '0'));
    }
    
    if (negative) {
        *this = -*this;
    }
}

BigInt128::operator int64_t() const {
    if ((hi_ == 0 && (lo_ >> 63) == 0) ||
        (hi_ == -1 && (lo_ >> 63) == 1)) {
        return static_cast<int64_t>(lo_);
    }
    throw std::out_of_range("BigInt128 value does not fit in int64_t");
}

BigInt128::operator double() const {
    if (is_zero()) return 0.0;
    bool neg = (hi_ < 0);
    BigInt128 abs_val = neg ? -*this : *this;
    double res = static_cast<double>(abs_val.hi_) * 18446744073709551616.0 
                 + static_cast<double>(abs_val.lo_);
    return neg ? -res : res;
}
std::string BigInt128::to_string() const {
    if (is_zero()) return "0";

    if (hi_ == 0x8000000000000000LL && lo_ == 0) {
        return "-170141183460469231731687303715884105728";
    }
    
    BigInt128 tmp = *this;
    bool neg = (hi_ < 0);
    if (neg) tmp = -tmp;
    
    std::string digits;
    while (!tmp.is_zero()) {
        auto [q, r] = tmp.divmod_impl(BigInt128(10));
        digits.push_back('0' + static_cast<int>(r.lo_));
        tmp = q;
    }
    if (neg) digits.push_back('-');
    std::reverse(digits.begin(), digits.end());
    return digits;
}

bool BigInt128::is_zero() const {
    return lo_ == 0 && hi_ == 0;
}

int BigInt128::get_sign() const {
    if (is_zero()) return 0;
    return (hi_ < 0) ? -1 : 1;
}

BigInt128 BigInt128::absolute() const {
    return (hi_ < 0) ? -*this : *this;
}

BigInt128 BigInt128::operator-() const {
    if (is_zero()) return *this;
    return BigInt128(~hi_ + (lo_ == 0 ? 1 : 0), ~lo_ + 1);
}

BigInt128 BigInt128::do_add(const BigInt128& rhs) const {
    auto [h, l] = add_pair(hi_, lo_, rhs.hi_, rhs.lo_);
    return BigInt128(h, l);
}

BigInt128& BigInt128::operator+=(const BigInt128& rhs) {
    *this = do_add(rhs);
    return *this;
}

BigInt128 operator+(BigInt128 lhs, const BigInt128& rhs) {
    return lhs += rhs;
}

BigInt128 BigInt128::do_sub(const BigInt128& rhs) const {
    auto [h, l] = sub_pair(hi_, lo_, rhs.hi_, rhs.lo_);
    return BigInt128(h, l);
}

BigInt128& BigInt128::operator-=(const BigInt128& rhs) {
    *this = do_sub(rhs);
    return *this;
}

BigInt128 operator-(BigInt128 lhs, const BigInt128& rhs) {
    return lhs -= rhs;
}

BigInt128 BigInt128::do_mul(const BigInt128& rhs) const {
    bool neg = (get_sign() * rhs.get_sign()) < 0;
    BigInt128 a = absolute(), b = rhs.absolute();
    
    auto [h1, l1] = mul_u64_full(a.lo_, b.lo_);
    auto [h2, l2] = mul_u64_full(a.lo_, static_cast<uint64_t>(b.hi_));
    auto [h3, l3] = mul_u64_full(static_cast<uint64_t>(a.hi_), b.lo_);
    
    uint64_t carry = 0;
    uint64_t lo = add_carry(l1, l2, carry);
    uint64_t hi = h1 + h2 + carry;
    carry = 0;
    lo = add_carry(lo, l3, carry);
    hi += h3 + carry;
    
    BigInt128 result(static_cast<int64_t>(hi), lo);
    return neg ? -result : result;
}

BigInt128& BigInt128::operator*=(const BigInt128& rhs) {
    *this = do_mul(rhs);
    return *this;
}

BigInt128 operator*(BigInt128 lhs, const BigInt128& rhs) {
    return lhs *= rhs;
}

std::pair<BigInt128, BigInt128> BigInt128::divmod_impl(const BigInt128& divisor) const {
    if (divisor.is_zero()) return {BigInt128(0), *this};
    
    bool neg_quot = (get_sign() * divisor.get_sign()) < 0;
    bool neg_rem = (get_sign() < 0);
    BigInt128 a = absolute(), b = divisor.absolute();
    
    if (a < b) {
        BigInt128 rem = neg_rem ? -*this : *this;
        return {BigInt128(0), rem};
    }
    
    BigInt128 quotient(0), remainder(0);
    for (int i = 127; i >= 0; --i) {
        auto [rh, rl] = shift_left_128(remainder.hi_, remainder.lo_, 1);
        remainder = BigInt128(rh, rl);
        if (((a >> i).lo_ & 1) != 0) {
            remainder = remainder + BigInt128(1);
        }
        if (remainder >= b) {
            remainder = remainder - b;
            quotient = quotient + (BigInt128(1) << i);
        }
    }
    
    if (neg_quot) quotient = -quotient;
    if (neg_rem) remainder = -remainder;
    return {quotient, remainder};
}

BigInt128 BigInt128::do_div(const BigInt128& rhs) const {
    return divmod_impl(rhs).first;
}

BigInt128& BigInt128::operator/=(const BigInt128& rhs) {
    *this = do_div(rhs);
    return *this;
}

BigInt128 operator/(BigInt128 lhs, const BigInt128& rhs) {
    return lhs /= rhs;
}

BigInt128 operator<<(const BigInt128& val, int bits) {
    auto [h, l] = shift_left_128(val.hi_, val.lo_, bits);
    return BigInt128(h, l);
}

BigInt128 operator>>(const BigInt128& val, int bits) {
    auto [h, l] = shift_right_128(val.hi_, val.lo_, bits);
    return BigInt128(h, l);
}

bool BigInt128::operator==(const BigInt128& rhs) const {
    return lo_ == rhs.lo_ && hi_ == rhs.hi_;
}

bool BigInt128::operator!=(const BigInt128& rhs) const {
    return !(*this == rhs);
}
bool operator<(const BigInt128& lhs, const BigInt128& rhs) {
    if (lhs.hi_ != rhs.hi_) return lhs.hi_ < rhs.hi_;
    return lhs.lo_ < rhs.lo_;
}

bool operator>(const BigInt128& lhs, const BigInt128& rhs) { return rhs < lhs; }
bool operator<=(const BigInt128& lhs, const BigInt128& rhs) { return !(lhs > rhs); }
bool operator>=(const BigInt128& lhs, const BigInt128& rhs) { return !(lhs < rhs); }

std::ostream& operator<<(std::ostream& os, const BigInt128& val) {
    return os << val.to_string();
}

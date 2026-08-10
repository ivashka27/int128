#include "int128.hpp"

#include <algorithm>
#include <cmath>

Int128::Int128(int64_t value) : high_(value >= 0 ? 0 : UINT64_MAX), low_(static_cast<uint64_t>(value)) {}

Int128 Int128::make_num(uint64_t high, uint64_t low) {
    Int128 result;
    result.high_ = high;
    result.low_ = low;
    return result;
}

Int128 Int128::add_unsigned(const Int128 & lhs, const Int128 & rhs) {
    uint64_t low = lhs.low_ + rhs.low_;
    uint64_t overflow = low < lhs.low_ ? 1u : 0u;
    uint64_t high = lhs.high_ + rhs.high_ + overflow;
    return make_num(high, low);
}

Int128 Int128::sub_unsigned(const Int128 & lhs, const Int128 & rhs) {
    uint64_t low = lhs.low_ - rhs.low_;
    uint64_t borrow = lhs.low_ < rhs.low_ ? 1u : 0u;
    uint64_t high = lhs.high_ - rhs.high_ - borrow;
    return make_num(high, low);
}

Int128 Int128::left_shift(const Int128 & value) {
    uint64_t high = (value.high_ << 1) | (value.low_ >> 63);
    uint64_t low  = value.low_ << 1;
    return make_num(high, low);
}

Int128 Int128::right_shift(const Int128 & value) {
    uint64_t high = value.high_ >> 1;
    uint64_t low = (value.low_ >> 1) | (value.high_ << 63);
    return make_num(high, low);
}


int Int128::compare_unsigned(const Int128 & lhs, const Int128 & rhs){
    if(lhs.high_ < rhs.high_) {return -1;}
    if (lhs.high_ > rhs.high_) {return 1;}
    if (lhs.low_ < rhs.low_) {return -1;}
    if (lhs.low_ > rhs.low_) {return 1;}
    return 0;
}

bool Int128::get_bit(int index) const {
    if (index < 64) {
        return ((low_ >> index) & 1u) != 0;
    }
    return ((high_ >> (index - 64)) & 1u) != 0;
}

Int128 Int128::mult_unsigned(const Int128 & lhs, const Int128 & rhs){
    Int128 res;
    Int128 shifted = lhs;
    for(int i = 0; i < 128; ++i) {
        if(rhs.get_bit(i)) {
            res = add_unsigned(res, shifted);
        }
        shifted = left_shift(shifted);
    }
    return res;
}

Int128 Int128::div_unsigned(const Int128 & lhs, const Int128 & rhs) {
    if (rhs.is_zero()) {
        return Int128();
    }
    if (compare_unsigned(lhs, rhs) < 0) {
        return Int128();
    }

    Int128 q;
    Int128 r;
    for (int i = 127; i >= 0; --i) {
        r = left_shift(r);
        if (lhs.get_bit(i)) {
            r.low_ |= 1u;
        }
        if (compare_unsigned(r, rhs) >= 0) {
            r = sub_unsigned(r, rhs);
            q.set_bit(i, true);
        }
    }
    return q;
}

Int128::Int128(std::string_view value) {
    if(value.empty()) {
        return;
    }

    bool negative = false;
    size_t index = 0;
    if (value[0] == '+' || value[0] == '-') {
        negative = value[0] == '-';
        index = 1;
    }

    Int128 parsed;
    Int128 ten(10);
    for (; index < value.size(); ++index) {
        char ch = value[index];
        if (ch < '0' || ch > '9') {
            continue;
        }
        parsed = mult_unsigned(parsed, ten);
        parsed = add_unsigned(parsed, Int128(static_cast<int64_t>(ch - '0')));
    }

    if (negative) {
        parsed = -parsed;
    }

    high_ = parsed.high_;
    low_ = parsed.low_;
}

Int128::operator int64_t() const {
    return static_cast<int64_t>(low_);
}

Int128::operator double() const {
    Int128 abs = absolute();
    double value = std::ldexp(static_cast<double>(abs.high_), 64) + static_cast<double>(abs.low_);
    return is_negative() ? -value : value;
}

std::string Int128::str() const {
    if (is_zero()) {
        return "0";
    }

    bool negative = is_negative();
    Int128 abs = absolute();
    Int128 ten(10);
    std::string result;

    while (!abs.is_zero()) {
        Int128 q = div_unsigned(abs, ten);
        Int128 p = mult_unsigned(q, ten);
        Int128 r = sub_unsigned(abs, p);
        result.push_back(static_cast<char>('0' + static_cast<int>(r.low_)));
        abs = q;
    }

    if (negative) {
        result.push_back('-');
    }

    std::reverse(result.begin(), result.end());
    return result;
}

Int128 & Int128::operator+=(const Int128& other) {
    *this = add_unsigned(*this, other);
    return *this;
}

Int128 operator+(Int128 lhs, const Int128 & rhs) {
    lhs += rhs;
    return lhs;
}

Int128 & Int128::operator-=(const Int128& other) {
    *this = sub_unsigned(*this, other);
    return *this;
}

Int128 operator-(Int128 lhs, const Int128 & rhs) {
    lhs -= rhs;
    return lhs;
}

Int128 & Int128::operator*=(const Int128& other) {
    bool negative = is_negative() != other.is_negative();
    Int128 lhs_abs = absolute();
    Int128 rhs_abs = other.absolute();
    Int128 product = mult_unsigned(lhs_abs, rhs_abs);

    if (negative) {
        product = -product;
    }

    *this = product;
    return *this;
}

Int128 operator*(Int128 lhs, const Int128 & rhs) {
    lhs *= rhs;
    return lhs;
}

Int128 & Int128::operator/=(const Int128& other) {
    if (other.is_zero()) {
        *this = Int128();
        return *this;
    }

    bool negative = is_negative() != other.is_negative();
    Int128 lhs_abs = absolute();
    Int128 rhs_abs = other.absolute();
    Int128 q = div_unsigned(lhs_abs, rhs_abs);

    if (negative) {
        q = -q;
    }

    *this = q;
    return *this;
}

Int128 operator/(Int128 lhs, const Int128 & rhs) {
    lhs /= rhs;
    return lhs;
}

Int128 Int128::operator-() const {
    return add_unsigned(make_num(~high_, ~low_), Int128(1));
}

bool operator==(const Int128 & lhs, const Int128 & rhs) {
    return lhs.high_ == rhs.high_ && lhs.low_ == rhs.low_;
}

bool operator!=(const Int128 & lhs, const Int128 & rhs) {
    return !(lhs == rhs);
}

std::ostream & operator<<(std::ostream & os, const Int128 & value) {
    os << value.str();
    return os;
}

bool Int128::is_negative() const {
    return (high_ >> 63) != 0;
}

bool Int128::is_zero() const {
    return high_ == 0 && low_ == 0;
}

bool Int128::set_bit(int index, bool value) {
    if (index < 0 || index > 127) {
        return false;
    }

    if (index < 64) {
        uint64_t mask = 1ull << index;
        if (value) {
            low_ |= mask;
        } else {
            low_ &= ~mask;
        }
        return true;
    }

    uint64_t mask = 1ull << (index - 64);
    if (value) {
        high_ |= mask;
    } else {
        high_ &= ~mask;
    }
    return true;
}

Int128 Int128::absolute() const {
    if (is_negative()) {
        return -(*this);
    }
    return *this;
}

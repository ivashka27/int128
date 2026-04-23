#pragma once
#include <string>
#include <string_view>
#include <ostream>
#include <cstdint>
#include <algorithm>

class Int128
{
public:
    Int128() : lo_(0), hi_(0) {}

    Int128(int64_t value)
        : lo_(static_cast<uint64_t>(value)), hi_(value < 0 ? -1 : 0) {}

    explicit Int128(std::string_view str) : lo_(0), hi_(0)
    {
        if (str.empty())
            return;
        bool negative = false;
        size_t i = 0;
        if (str[0] == '-')
        {
            negative = true;
            ++i;
        }
        else if (str[0] == '+')
        {
            ++i;
        }
        Int128 result;
        for (; i < str.size(); ++i)
        {
            result *= Int128(10);
            result += Int128(static_cast<int64_t>(str[i] - '0'));
        }
        *this = negative ? -result : result;
    }

    explicit operator int64_t() const
    {
        return static_cast<int64_t>(lo_);
    }

    explicit operator double() const
    {
        constexpr double kTwoTo64 = 1.8446744073709552e19;
        if (isNegative())
            return -static_cast<double>(-(*this));
        return static_cast<double>(hi_) * kTwoTo64 + static_cast<double>(lo_);
    }

    std::string str() const
    {
        if (hi_ == 0 && lo_ == 0)
            return "0";
        bool negative = isNegative();
        Int128 val = negative ? -(*this) : *this;
        std::string result;
        while (val.hi_ != 0 || val.lo_ != 0)
        {
            Int128 rem;
            val = divmod(val, Int128(10), &rem);
            result += static_cast<char>('0' + static_cast<int64_t>(rem));
        }
        if (negative)
            result += '-';
        std::reverse(result.begin(), result.end());
        return result;
    }

    Int128 operator-() const
    {
        return Int128(~hi_ + (lo_ == 0 ? 1 : 0), ~lo_ + 1);
    }

    Int128 &operator+=(const Int128 &rhs)
    {
        uint64_t new_lo = lo_ + rhs.lo_;
        int64_t carry = (new_lo < lo_) ? 1 : 0;
        hi_ = hi_ + rhs.hi_ + carry;
        lo_ = new_lo;
        return *this;
    }

    Int128 &operator-=(const Int128 &rhs) { return *this += (-rhs); }

    Int128 &operator*=(const Int128 &rhs)
    {
        bool negative = isNegative() != rhs.isNegative();
        Int128 a = abs(), b = rhs.abs();
        uint64_t a_lo = a.lo_ & 0xFFFFFFFF, a_hi = a.lo_ >> 32;
        uint64_t b_lo = b.lo_ & 0xFFFFFFFF, b_hi = b.lo_ >> 32;
        uint64_t p0 = a_lo * b_lo;
        uint64_t p1 = a_lo * b_hi;
        uint64_t p2 = a_hi * b_lo;
        uint64_t p3 = a_hi * b_hi;
        uint64_t mid = (p0 >> 32) + (p1 & 0xFFFFFFFF) + (p2 & 0xFFFFFFFF);
        uint64_t new_lo = (mid << 32) | (p0 & 0xFFFFFFFF);
        int64_t new_hi = static_cast<int64_t>(p3 + (p1 >> 32) + (p2 >> 32) + (mid >> 32));
        new_hi += static_cast<int64_t>(a.lo_) * static_cast<int64_t>(b.hi_) + static_cast<int64_t>(b.lo_) * static_cast<int64_t>(a.hi_);
        Int128 result(new_hi, new_lo);
        *this = negative ? -result : result;
        return *this;
    }

    Int128 &operator/=(const Int128 &rhs)
    {
        bool negative = isNegative() != rhs.isNegative();
        Int128 result = divmod(abs(), rhs.abs(), nullptr);
        *this = negative ? -result : result;
        return *this;
    }

    friend Int128 operator+(Int128 lhs, const Int128 &rhs) { return lhs += rhs; }
    friend Int128 operator-(Int128 lhs, const Int128 &rhs) { return lhs -= rhs; }
    friend Int128 operator*(Int128 lhs, const Int128 &rhs) { return lhs *= rhs; }
    friend Int128 operator/(Int128 lhs, const Int128 &rhs) { return lhs /= rhs; }

    friend bool operator==(const Int128 &lhs, const Int128 &rhs)
    {
        return lhs.hi_ == rhs.hi_ && lhs.lo_ == rhs.lo_;
    }
    friend bool operator!=(const Int128 &lhs, const Int128 &rhs)
    {
        return !(lhs == rhs);
    }

    friend std::ostream &operator<<(std::ostream &os, const Int128 &val)
    {
        return os << val.str();
    }

private:
    uint64_t lo_;
    int64_t hi_;

    Int128(int64_t hi, uint64_t lo) : lo_(lo), hi_(hi) {}

    bool isNegative() const { return hi_ < 0; }

    Int128 abs() const { return isNegative() ? -(*this) : *this; }

    static Int128 divmod(const Int128 &dividend, const Int128 &divisor, Int128 *remainder)
    {
        Int128 quotient, current;
        for (int i = 127; i >= 0; --i)
        {
            current += current;
            int word = i / 64, bit = i % 64;
            uint64_t b = (word == 0 ? dividend.lo_ : static_cast<uint64_t>(dividend.hi_)) >> bit & 1;
            current.lo_ |= b;
            if (static_cast<uint64_t>(current.hi_) > static_cast<uint64_t>(divisor.hi_) ||
                (static_cast<uint64_t>(current.hi_) == static_cast<uint64_t>(divisor.hi_) && current.lo_ >= divisor.lo_))
            {
                current -= divisor;
                if (word == 0)
                    quotient.lo_ |= (uint64_t(1) << bit);
                else
                    quotient.hi_ |= (int64_t(1) << bit);
            }
        }
        if (remainder)
            *remainder = current;
        return quotient;
    }
};

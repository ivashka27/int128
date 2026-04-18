#pragma once

#include <algorithm>
#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>

class Int128 {
public:
    Int128() = default;

    Int128(int64_t value) {
        lo_ = static_cast<uint64_t>(value);
        hi_ = (value < 0) ? ~uint64_t{0} : 0;
    }

    explicit Int128(std::string_view sv) {
        parse_from_string(sv);
    }

    explicit operator int64_t() const {
        return static_cast<int64_t>(lo_);
    }

    explicit operator double() const {
        if (is_zero()) {
            return 0.0;
        }

        constexpr double kTwo32 = 4294967296.0;

        auto part_to_double = [](uint64_t x) {
            uint64_t high32 = x >> 32;
            uint64_t low32 = x & 0xffffffffULL;
            return static_cast<double>(high32) * kTwo32 + static_cast<double>(low32);
        };

        if (!negative()) {
            return part_to_double(hi_) * (kTwo32 * kTwo32) + part_to_double(lo_);
        }

        Int128 abs = -(*this);
        return -(part_to_double(abs.hi_) * (kTwo32 * kTwo32) + part_to_double(abs.lo_));
    }

    std::string str() const {
        if (is_zero()) {
            return "0";
        }

        Int128 tmp = *this;
        bool neg = tmp.negative();
        if (neg) {
            tmp = -tmp;
        }

        std::string result;
        while (!tmp.is_zero()) {
            Int128 q = tmp / Int128(10);
            Int128 r = tmp - q * Int128(10);
            result.push_back(static_cast<char>('0' + static_cast<int64_t>(r)));
            tmp = q;
        }

        if (neg) {
            result.push_back('-');
        }

        std::reverse(result.begin(), result.end());
        return result;
    }

    Int128& operator+=(const Int128& other) {
        uint64_t old_lo = lo_;
        lo_ += other.lo_;
        hi_ += other.hi_ + (lo_ < old_lo ? 1 : 0);
        return *this;
    }

    Int128& operator-=(const Int128& other) {
        return *this += (-other);
    }

    Int128& operator*=(const Int128& other) {
        bool neg = negative() ^ other.negative();

        Int128 a = negative() ? -(*this) : *this;
        Int128 b = other.negative() ? -other : other;

        Int128 result(0);
        Int128 cur = a;

        for (int bit = 0; bit < 128; ++bit) {
            if (b.get_bit(bit)) {
                result += cur;
            }
            cur.shift_left_one();
        }

        *this = neg ? -result : result;
        return *this;
    }

    Int128& operator/=(const Int128& other) {
        bool neg = negative() ^ other.negative();

        Int128 a = negative() ? -(*this) : *this;
        Int128 b = other.negative() ? -other : other;

        Int128 q(0);
        Int128 r(0);

        if (b.is_zero()) {
            return *this;
        }

        for (int bit = 127; bit >= 0; --bit) {
            r.shift_left_one();
            if (a.get_bit(bit)) {
                r.lo_ |= 1ULL;
            }

            if (compare_unsigned(r, b) >= 0) {
                r -= b;
                q.set_bit(bit);
            }
        }

        *this = neg ? -q : q;
        return *this;
    }

    Int128 operator-() const {
        Int128 result = *this;
        result.hi_ = ~result.hi_;
        result.lo_ = ~result.lo_;
        ++result.lo_;
        if (result.lo_ == 0) {
            ++result.hi_;
        }
        return result;
    }

    friend Int128 operator+(Int128 lhs, const Int128& rhs) {
        lhs += rhs;
        return lhs;
    }

    friend Int128 operator-(Int128 lhs, const Int128& rhs) {
        lhs -= rhs;
        return lhs;
    }

    friend Int128 operator*(Int128 lhs, const Int128& rhs) {
        lhs *= rhs;
        return lhs;
    }

    friend Int128 operator/(Int128 lhs, const Int128& rhs) {
        lhs /= rhs;
        return lhs;
    }

    friend bool operator==(const Int128& lhs, const Int128& rhs) {
        return lhs.hi_ == rhs.hi_ && lhs.lo_ == rhs.lo_;
    }

    friend bool operator!=(const Int128& lhs, const Int128& rhs) {
        return !(lhs == rhs);
    }

    friend bool operator<(const Int128& lhs, const Int128& rhs) {
        bool lhs_neg = lhs.negative();
        bool rhs_neg = rhs.negative();

        if (lhs_neg != rhs_neg) {
            return lhs_neg;
        }

        if (lhs.hi_ != rhs.hi_) {
            return lhs.hi_ < rhs.hi_;
        }
        return lhs.lo_ < rhs.lo_;
    }

    friend bool operator>(const Int128& lhs, const Int128& rhs) {
        return rhs < lhs;
    }

    friend bool operator<=(const Int128& lhs, const Int128& rhs) {
        return !(rhs < lhs);
    }

    friend bool operator>=(const Int128& lhs, const Int128& rhs) {
        return !(lhs < rhs);
    }

    friend std::ostream& operator<<(std::ostream& os, const Int128& value) {
        return os << value.str();
    }

private:
    uint64_t hi_ = 0;
    uint64_t lo_ = 0;

    bool negative() const {
        return (hi_ >> 63) != 0;
    }

    bool is_zero() const {
        return hi_ == 0 && lo_ == 0;
    }

    bool get_bit(int bit) const {
        if (bit >= 64) {
            return ((hi_ >> (bit - 64)) & 1ULL) != 0;
        }
        return ((lo_ >> bit) & 1ULL) != 0;
    }

    void set_bit(int bit) {
        if (bit >= 64) {
            hi_ |= (1ULL << (bit - 64));
        } else {
            lo_ |= (1ULL << bit);
        }
    }

    void shift_left_one() {
        hi_ = (hi_ << 1) | (lo_ >> 63);
        lo_ <<= 1;
    }

    static int compare_unsigned(const Int128& a, const Int128& b) {
        if (a.hi_ < b.hi_) return -1;
        if (a.hi_ > b.hi_) return 1;
        if (a.lo_ < b.lo_) return -1;
        if (a.lo_ > b.lo_) return 1;
        return 0;
    }

    void parse_from_string(std::string_view sv) {
        hi_ = 0;
        lo_ = 0;

        if (sv.empty()) {
            return;
        }

        bool neg = false;
        size_t pos = 0;

        if (sv[pos] == '-') {
            neg = true;
            ++pos;
        } else if (sv[pos] == '+') {
            ++pos;
        }

        for (; pos < sv.size(); ++pos) {
            char c = sv[pos];
            if (c < '0' || c > '9') {
                continue;
            }

            *this *= Int128(10);
            *this += Int128(static_cast<int64_t>(c - '0'));
        }

        if (neg) {
            *this = -(*this);
        }
    }
};

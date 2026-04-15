#pragma once
#include <algorithm>
#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>

class Int128 {
    int64_t  hi_;   // first half (64 bits of number)
    uint64_t lo_;   // second half (64 bits of number), it is uint, because the sign of a number is in first half

    constexpr Int128(int64_t hi, uint64_t lo) noexcept : hi_(hi), lo_(lo) {}

    // some useful methonds

    bool isNeg() const noexcept { return hi_ < 0; }

    Int128 ushl1() const noexcept {
        uint64_t new_hi = (static_cast<uint64_t>(hi_) << 1) | (lo_ >> 63);
        return Int128(static_cast<int64_t>(new_hi), lo_ << 1);
    }

    int ubit(int n) const noexcept {
        if (n < 64)
            return static_cast<int>((lo_ >> n) & 1u);
        return static_cast<int>((static_cast<uint64_t>(hi_) >> (n - 64)) & 1u);
    }

    Int128 usetBit(int n) const noexcept {
        if (n < 64)
            return Int128(hi_, lo_ | (1ULL << n));
        return Int128(hi_ | static_cast<int64_t>(1ULL << (n - 64)), lo_);
    }

    bool ult(const Int128& o) const noexcept {
        uint64_t ah = static_cast<uint64_t>(hi_);
        uint64_t bh = static_cast<uint64_t>(o.hi_);
        return (ah != bh) ? (ah < bh) : (lo_ < o.lo_);
    }
    bool ugeq(const Int128& o) const noexcept { return !ult(o); }

    static std::pair<uint64_t, uint64_t> mul64(uint64_t a, uint64_t b) noexcept {
        uint64_t a0 = a & 0xFFFFFFFFu, a1 = a >> 32;
        uint64_t b0 = b & 0xFFFFFFFFu, b1 = b >> 32;
        uint64_t p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
        uint64_t mid = (p00 >> 32) + (p01 & 0xFFFFFFFFu) + (p10 & 0xFFFFFFFFu);
        return {p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32),
                (p00 & 0xFFFFFFFFu) | (mid << 32)};
    }

    static std::pair<Int128, Int128> udivmod(Int128 a, const Int128& b) noexcept {
        Int128 q(0LL), r(0LL);
        for (int i = 127; i >= 0; --i) {
            r = r.ushl1();
            if (a.ubit(i))
                r = Int128(r.hi_, r.lo_ | 1u); 
            if (r.ugeq(b)) {
                r = r - b;
                q = q.usetBit(i);
            }
        }
        return {q, r};
    }

public:
    constexpr Int128() noexcept : hi_(0), lo_(0) {}

    constexpr Int128(int64_t v) noexcept
        : hi_(v >> 63), lo_(static_cast<uint64_t>(v)) {}

    Int128(std::string_view s) : Int128() {
        if (s.empty()) return;
        bool neg = (s[0] == '-');
        for (size_t i = neg ? 1 : 0; i < s.size(); ++i)
            *this = *this * Int128(10LL) + Int128(static_cast<int64_t>(s[i] - '0'));
        if (neg) *this = -*this;
    }

    explicit operator int64_t() const noexcept {
        return static_cast<int64_t>(lo_);
    }

    explicit operator double() const noexcept {
        constexpr double kTwo64 = 1.8446744073709551616e19; // 2^64
        return static_cast<double>(hi_) * kTwo64 + static_cast<double>(lo_);
    }

    std::string str() const {
        if (hi_ == 0 && lo_ == 0u)
            return "0";

        bool neg = isNeg();
        Int128 val = neg ? -*this : *this; // val > 0

        std::string result;
        const Int128 ten(10LL);
        while (val != Int128(0LL)) {
            auto [q, r] = udivmod(val, ten);
            result += static_cast<char>('0' + static_cast<int>(static_cast<int64_t>(r)));
            val = q;
        }
        if (neg) result += '-';
        std::reverse(result.begin(), result.end());
        return result;
    }

    Int128 operator-() const noexcept {
        uint64_t lo    = ~lo_ + 1u;
        uint64_t carry = (lo_ == 0u) ? 1u : 0u;
        uint64_t hi    = ~static_cast<uint64_t>(hi_) + carry;
        return Int128(static_cast<int64_t>(hi), lo);
    }

    Int128 operator+(const Int128& o) const noexcept {
        uint64_t lo    = lo_ + o.lo_;
        uint64_t carry = (lo < lo_) ? 1u : 0u;
        uint64_t hi    = static_cast<uint64_t>(hi_)
                       + static_cast<uint64_t>(o.hi_) + carry;
        return Int128(static_cast<int64_t>(hi), lo);
    }
    Int128& operator+=(const Int128& o) noexcept { return *this = *this + o; }

    Int128 operator-(const Int128& o) const noexcept { return *this + (-o); }
    Int128& operator-=(const Int128& o) noexcept { return *this = *this - o; }

    Int128 operator*(const Int128& o) const noexcept {
        bool neg = isNeg() ^ o.isNeg();
        Int128 a = isNeg() ? -*this : *this;
        Int128 b = o.isNeg() ?     -o :     o;
        auto [mhi, mlo] = mul64(a.lo_, b.lo_);
        uint64_t rhi = mhi
                     + static_cast<uint64_t>(a.hi_) * b.lo_
                     + a.lo_ * static_cast<uint64_t>(b.hi_);
        Int128 result(static_cast<int64_t>(rhi), mlo);
        return neg ? -result : result;
    }
    Int128& operator*=(const Int128& o) noexcept { return *this = *this * o; }

    Int128 operator/(const Int128& o) const noexcept {
        bool neg = isNeg() ^ o.isNeg();
        Int128 a = isNeg() ? -*this : *this;
        Int128 b = o.isNeg() ?     -o :     o;
        auto [q, r] = udivmod(a, b);
        (void)r;
        return neg ? -q : q;
    }
    Int128& operator/=(const Int128& o) noexcept { return *this = *this / o; }

    bool operator==(const Int128& o) const noexcept {
        return hi_ == o.hi_ && lo_ == o.lo_;
    }
    bool operator!=(const Int128& o) const noexcept { return !(*this == o); }

    bool operator<(const Int128& o) const noexcept {
        return (hi_ != o.hi_) ? (hi_ < o.hi_) : (lo_ < o.lo_);
    }
    bool operator<=(const Int128& o) const noexcept { return !(o < *this); }
    bool operator>(const Int128& o) const noexcept  { return o < *this; }
    bool operator>=(const Int128& o) const noexcept { return !(*this < o); }

    friend std::ostream& operator<<(std::ostream& os, const Int128& v) {
        return os << v.str();
    }
};

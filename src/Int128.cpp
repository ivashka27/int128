#include "../include/Int128.hpp"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <cmath>
#include <sstream>

namespace {

    uint64_t add_with_carry(uint64_t a, uint64_t b, uint64_t& carry) {
        uint64_t result = a + b;
        carry = (result < a) ? 1 : 0;
        return result;
    }

    uint64_t sub_with_borrow(uint64_t a, uint64_t b, uint64_t& borrow) {
        uint64_t result = a - b;
        borrow = (a < b) ? 1 : 0;
        return result;
    }

    std::pair<int64_t, uint64_t> add128(int64_t ah, uint64_t al, int64_t bh, uint64_t bl) {
        uint64_t carry = 0;
        uint64_t low = add_with_carry(al, bl, carry);
        int64_t high = ah + bh + carry;
        return {high, low};
    }

    std::pair<int64_t, uint64_t> sub128(int64_t ah, uint64_t al, int64_t bh, uint64_t bl) {
        uint64_t borrow = 0;
        uint64_t low = sub_with_borrow(al, bl, borrow);
        int64_t high = ah - bh - borrow;
        return {high, low};
    }

    std::pair<uint64_t, uint64_t> mul64(uint64_t a, uint64_t b) {
        uint64_t a_low = a & 0xFFFFFFFF;
        uint64_t a_high = a >> 32;
        uint64_t b_low = b & 0xFFFFFFFF;
        uint64_t b_high = b >> 32;

        uint64_t low = a_low * b_low;
        uint64_t mid1 = a_high * b_low;
        uint64_t mid2 = a_low * b_high;
        uint64_t high = a_high * b_high;

        uint64_t carry;
        low = add_with_carry(low, mid1 << 32, carry);
        high += carry;
        low = add_with_carry(low, mid2 << 32, carry);
        high += carry;
        high += (mid1 >> 32) + (mid2 >> 32);

        return {high, low};
    }

    std::pair<int64_t, uint64_t> shiftLeft(int64_t high, uint64_t low, int bits) {
        if (bits == 0) return {high, low};
        if (bits >= 128) return {0, 0};
        if (bits < 64) {
            uint64_t new_low = low << bits;
            uint64_t carry = low >> (64 - bits);
            int64_t new_high = (high << bits) | carry;
            return {new_high, new_low};
        } else {
            uint64_t new_low = 0;
            int64_t new_high = low << (bits - 64);
            return {new_high, new_low};
        }
    }

    std::pair<int64_t, uint64_t> shiftRight(int64_t high, uint64_t low, int bits) {
        if (bits == 0) return {high, low};
        if (bits >= 128) {
            if (high < 0) return {-1, ~0ULL};
            else return {0, 0};
        }
        if (bits < 64) {
            uint64_t new_low = (low >> bits) | (static_cast<uint64_t>(high) << (64 - bits));
            int64_t new_high = high >> bits;
            return {new_high, new_low};
        } else {
            uint64_t new_low = static_cast<uint64_t>(high) >> (bits - 64);
            int64_t new_high = (high < 0) ? -1 : 0;
            return {new_high, new_low};
        }
    }
}

// Конструкторы
Int128::Int128() : low(0), high(0) {}

Int128::Int128(int64_t value) : low(static_cast<uint64_t>(value)), high(value < 0 ? -1 : 0) {}

Int128::Int128(int64_t h, uint64_t l) : low(l), high(h) {}

Int128::Int128(std::string_view sv) : Int128() {
    if (sv.empty()) return;
    bool negative = false;
    size_t i = 0;
    if (sv[0] == '-') {
        negative = true;
        i = 1;
    } else if (sv[0] == '+') {
        i = 1;
    }
    for (; i < sv.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(sv[i])))
            break;
        int digit = sv[i] - '0';
        *this = *this * Int128(10) + Int128(digit);
    }
    if (negative)
        *this = -*this;
}

// Приведения
Int128::operator int64_t() const {
    if (high == 0 && (low >> 63) == 0) return static_cast<int64_t>(low);
    if (high == -1 && (low >> 63) == 1) return static_cast<int64_t>(low);
    throw std::out_of_range("Int128 does not fit into int64_t");
}

Int128::operator double() const {
    if (isZero()) return 0.0;
    bool neg = (high < 0);
    Int128 absVal = neg ? -*this : *this;
    double result = static_cast<double>(absVal.high) * 18446744073709551616.0 + static_cast<double>(absVal.low);
    return neg ? -result : result;
}

// Строковое представление
std::string Int128::str() const {
    if (isZero()) return "0";
    Int128 tmp = *this;
    bool negative = (high < 0);
    if (negative) tmp = -tmp;
    std::string result;
    while (!tmp.isZero()) {
        auto [q, r] = tmp.divmod(Int128(10));
        result.push_back('0' + static_cast<int>(r.low));
        tmp = q;
    }
    if (negative) result.push_back('-');
    std::reverse(result.begin(), result.end());
    return result;
}

// Вспомогательные методы
bool Int128::isZero() const {
    return low == 0 && high == 0;
}

int Int128::sign() const {
    if (isZero()) return 0;
    return (high < 0) ? -1 : 1;
}

Int128 Int128::abs() const {
    return (high < 0) ? -*this : *this;
}

Int128 Int128::operator-() const {
    if (isZero()) return *this;
    return Int128(~high + (low == 0 ? 1 : 0), -low);
}

// Сложение
Int128 Int128::add(const Int128& rhs) const {
    auto [h, l] = add128(high, low, rhs.high, rhs.low);
    return Int128(h, l);
}

Int128& Int128::operator+=(const Int128& rhs) {
    *this = add(rhs);
    return *this;
}

Int128 operator+(Int128 lhs, const Int128& rhs) {
    return lhs += rhs;
}

// Вычитание
Int128 Int128::sub(const Int128& rhs) const {
    auto [h, l] = sub128(high, low, rhs.high, rhs.low);
    return Int128(h, l);
}

Int128& Int128::operator-=(const Int128& rhs) {
    *this = sub(rhs);
    return *this;
}

Int128 operator-(Int128 lhs, const Int128& rhs) {
    return lhs -= rhs;
}

// Умножение
Int128 Int128::mul(const Int128& rhs) const {
    bool neg = (sign() * rhs.sign()) < 0;
    Int128 a = abs();
    Int128 b = rhs.abs();

    auto [h1, l1] = mul64(a.low, b.low);
    auto [h2, l2] = mul64(a.low, static_cast<uint64_t>(b.high));
    auto [h3, l3] = mul64(static_cast<uint64_t>(a.high), b.low);

    uint64_t carry = 0;
    uint64_t low = add_with_carry(l1, l2, carry);
    uint64_t high = h1 + h2 + carry;
    carry = 0;
    low = add_with_carry(low, l3, carry);
    high += h3 + carry;

    Int128 result(static_cast<int64_t>(high), low);
    return neg ? -result : result;
}

Int128& Int128::operator*=(const Int128& rhs) {
    *this = mul(rhs);
    return *this;
}

Int128 operator*(Int128 lhs, const Int128& rhs) {
    return lhs *= rhs;
}

// Деление
std::pair<Int128, Int128> Int128::divmod(const Int128& divisor) const {
    if (divisor.isZero()) return {Int128(0), *this};

    bool negQuot = (sign() * divisor.sign()) < 0;
    bool negRem = (sign() < 0);
    Int128 a = abs();
    Int128 b = divisor.abs();

    if (a < b) {
        Int128 rem = negRem ? -*this : *this;
        return {Int128(0), rem};
    }

    Int128 q(0), r(0);
    for (int i = 127; i >= 0; --i) {
        auto [rh, rl] = shiftLeft(r.high, r.low, 1);
        r = Int128(rh, rl);
        if ((a >> i).low & 1) {
            r = r + Int128(1);
        }
        if (r >= b) {
            r = r - b;
            q = q + (Int128(1) << i);
        }
    }

    if (negQuot) q = -q;
    if (negRem) r = -r;
    return {q, r};
}

Int128 Int128::div(const Int128& rhs) const {
    return divmod(rhs).first;
}

Int128& Int128::operator/=(const Int128& rhs) {
    *this = div(rhs);
    return *this;
}

Int128 operator/(Int128 lhs, const Int128& rhs) {
    return lhs /= rhs;
}

// Сдвиги
Int128 operator<<(const Int128& lhs, int bits) {
    auto [h, l] = shiftLeft(lhs.high, lhs.low, bits);
    return Int128(h, l);
}

Int128 operator>>(const Int128& lhs, int bits) {
    auto [h, l] = shiftRight(lhs.high, lhs.low, bits);
    return Int128(h, l);
}

// Сравнение
bool Int128::operator==(const Int128& rhs) const {
    return low == rhs.low && high == rhs.high;
}

bool Int128::operator!=(const Int128& rhs) const {
    return !(*this == rhs);
}

bool operator<(const Int128& lhs, const Int128& rhs) {
    if (lhs.high != rhs.high) return lhs.high < rhs.high;
    return lhs.low < rhs.low;
}

bool operator>(const Int128& lhs, const Int128& rhs) {
    return rhs < lhs;
}

bool operator<=(const Int128& lhs, const Int128& rhs) {
    return !(lhs > rhs);
}

bool operator>=(const Int128& lhs, const Int128& rhs) {
    return !(lhs < rhs);
}

// Вывод в поток
std::ostream& operator<<(std::ostream& os, const Int128& val) {
    return os << val.str();
}
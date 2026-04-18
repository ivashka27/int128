#include "int128.hpp"

#include <stdexcept>
#include <cctype>
#include <ostream>
#include <algorithm>

Int128::Int128() : lw(0), hgh(0) {}
Int128::Int128(int64_t value) {
    lw = static_cast<uint64_t>(value);
    hgh = (value < 0 ? -1 : 0);
}
Int128::Int128(std::string_view str) : lw(0), hgh(0) {
    if (str.empty()) {
        return;
    }

    bool negative = false;
    size_t pst = 0;

    if (str[pst] == '-') {
        negative = true;
        ++pst;
    }
    else if (str[pst] == '+') {
        ++pst;
    }

    for (; pst < str.size(); ++pst) {
        char c = str[pst];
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

    result.lw = lw + other.lw;

    uint64_t carry = (result.lw < lw) ? 1 : 0;

    result.hgh = hgh + other.hgh + carry;

    return result;
}

Int128& Int128::operator+=(const Int128& other) {

    *this = *this + other;
    
    return *this;
}

Int128 Int128::operator-(const Int128& other) const {
    Int128 result;

    result.lw = lw - other.lw;

    uint64_t borrow = (result.lw < other.lw) ? 1 : 0;

    result.hgh = hgh - other.hgh - borrow;

    return result;
}

Int128& Int128::operator-=(const Int128& other) {
    *this = *this - other;

    return *this;
}

Int128 Int128::operator-() const {
    Int128 result;

    result.lw = ~lw;
    result.hgh = ~hgh;

    result += Int128(1);

    return result;
}

static void mul64(uint64_t a, uint64_t b, uint64_t& lw, uint64_t& hgh) {
    uint64_t a_lw = static_cast<uint32_t>(a);
    uint64_t a_hgh = a >> 32;
    uint64_t b_lw = static_cast<uint32_t>(b);
    uint64_t b_hgh = b >> 32;

    uint64_t p1 = a_lw * b_lw;
    uint64_t p2 = a_lw * b_hgh;
    uint64_t p3 = a_hgh * b_lw;
    uint64_t p4 = a_hgh * b_hgh;

    uint64_t middle = (p1 >> 32) + (uint32_t)p2 + (uint32_t)p2;

    hgh = p4 + (p2 >> 32) + (p3 >> 32) + (middle >> 32);
    lw = (middle << 32) | (uint32_t)p1;
}

Int128 Int128::operator*(const Int128& other) const {
    bool negt = (is_negative() ^ other.is_negative());

    Int128 a = abs();
    Int128 b = other.abs();

    uint64_t lw_lw_lw, lw_lw_hgh;
    mul64(a.lw, b.lw, lw_lw_lw, lw_lw_hgh);

    uint64_t lw_hgh_lw, lw_hgh_hgh;
    mul64(a.lw, (uint64_t)b.hgh, lw_hgh_lw, lw_hgh_hgh);

    uint64_t hgh_lw_lw, hgh_lw_hgh;
    mul64((uint64_t)a.hgh, b.lw, hgh_lw_lw, hgh_lw_hgh);

    Int128 result;
    result.lw = lw_lw_lw;

    uint64_t carry = 0;

    uint64_t sum = lw_lw_hgh;

    uint64_t old = sum;
    sum += lw_hgh_lw;
    if (sum < old) carry++;

    old = sum;
    sum += hgh_lw_lw;
    if (sum < old) carry++;

    result.hgh = (int64_t)sum;

    result.hgh += lw_hgh_hgh;
    result.hgh += hgh_lw_hgh;
    result.hgh += carry;

    if (negt) {
        result = -result;
    }

    return result;
}

bool Int128::operator<(const Int128& other) const {
    if (hgh != other.hgh) {
        return hgh < other.hgh;
    }
    return lw < other.lw;
}

Int128 Int128::operator/(const Int128& other) const {
    bool negt = is_negative() ^ other.is_negative();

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

    if (negt) {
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
    return hgh == other.hgh && lw == other.lw;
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

    bool negt = is_negative();
    Int128 x = negt ? -(*this) : *this;

    std::string result;

    while (!(x == Int128(0))) {
        Int128 q = x / Int128(10);
        Int128 r = x - q * Int128(10);

        char digit = char((int64_t)r + '0');

        result.push_back(digit);

        x = q;
    }

    if (negt) {
        result.push_back('-');
    }

    std::reverse(result.begin(), result.end());
    return result;
}

Int128::operator int64_t() const {
    if (hgh > 0 || hgh < -1) {
        throw std::overflow_error("Int128 does not fit into int64_t");
    }

    if (hgh == -1 && lw != 0) {
        throw std::overflow_error("Int128 does not fit into int64_t");
    }

    return static_cast<int64_t>(lw);
}
Int128::operator double() const {
    double result = static_cast<double>(static_cast<int64_t>(hgh)) * 18446744073709551616.0;
    result += static_cast<double>(lw);
    return result;
}//18446744073709551616.0 = 2^64

bool Int128::is_negative() const {
    return hgh < 0;
}
Int128 Int128::abs() const {
    return is_negative() ? -(*this) : *this;
}
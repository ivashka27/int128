#include "int128.hpp"
#include <cctype>

Int128::Int128() : low(0), high(0) {}

Int128::Int128(long long value) {
    low = static_cast<unsigned long long>(value);
    if (value < 0)
        high = ~0ULL;
    else
        high = 0;
}

Int128::Int128(unsigned long long h, unsigned long long l) : low(l), high(h) {}

Int128::Int128(const std::string& str) : low(0), high(0) {
    bool neg = false;
    size_t i = 0;
    if (str[0] == '-') {
        neg = true;
        i = 1;
    }
    for (; i < str.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(str[i]);
        if (!std::isdigit(c)) break;
        unsigned long long digit = c - '0';
        unsigned long long new_low = low * 10;
        unsigned long long new_high = high * 10;
        new_high += (low * 10) >> 63;
        new_low += digit;
        if (new_low < digit) new_high += 1;
        low = new_low;
        high = new_high;
    }
    if (neg) negate();
}

bool Int128::is_negative() const {
    return (high >> 63) != 0;
}

void Int128::negate() {
    low = ~low;
    high = ~high;
    low += 1;
    if (low == 0) high += 1;
}

Int128::operator long long() const {
    return static_cast<long long>(low);
}

Int128::operator double() const {
    if (is_negative()) {
        Int128 tmp = *this;
        tmp.negate();
        return - (double(tmp.low) + double(tmp.high) * 18446744073709551616.0);
    } else {
        return double(low) + double(high) * 18446744073709551616.0;
    }
}

Int128& Int128::operator+=(const Int128& other) {
    low += other.low;
    high += other.high;
    if (low < other.low) high += 1;
    return *this;
}

Int128& Int128::operator-=(const Int128& other) {
    Int128 tmp = other;
    tmp.negate();
    *this += tmp;
    return *this;
}

Int128& Int128::operator*=(const Int128& other) {
    unsigned long long a0 = low & 0xFFFFFFFF;
    unsigned long long a1 = low >> 32;
    unsigned long long a2 = high & 0xFFFFFFFF;
    unsigned long long a3 = high >> 32;

    unsigned long long b0 = other.low & 0xFFFFFFFF;
    unsigned long long b1 = other.low >> 32;
    unsigned long long b2 = other.high & 0xFFFFFFFF;
    unsigned long long b3 = other.high >> 32;

    unsigned long long res[8] = {0};

    for (int i = 0; i < 4; ++i) {
        unsigned long long carry = 0;
        for (int j = 0; j < 4; ++j) {
            unsigned long long ai = (i == 0) ? a0 : ((i == 1) ? a1 : ((i == 2) ? a2 : a3));
            unsigned long long bj = (j == 0) ? b0 : ((j == 1) ? b1 : ((j == 2) ? b2 : b3));
            unsigned long long mul = ai * bj;
            unsigned long long sum = res[i + j] + mul + carry;
            carry = sum >> 32;
            res[i + j] = sum & 0xFFFFFFFF;
        }
        res[i + 4] += carry;
    }

    low = res[0] | (res[1] << 32);
    high = res[2] | (res[3] << 32);
    return *this;
}

Int128& Int128::operator/=(const Int128& other) {
    if (other == Int128(0)) return *this;
    bool sign = false;
    Int128 dividend = *this;
    Int128 divisor = other;
    if (dividend.is_negative()) { dividend.negate(); sign = !sign; }
    if (divisor.is_negative())  { divisor.negate();  sign = !sign; }

    Int128 quotient(0, 0);
    Int128 remainder(0, 0);
    for (int bit = 127; bit >= 0; --bit) {
        remainder.low = (remainder.low << 1) | (remainder.high >> 63);
        remainder.high <<= 1;
        if (dividend.get_bit(bit)) remainder.low |= 1;
        if (remainder >= divisor) {
            remainder -= divisor;
            quotient.set_bit(bit);
        }
    }
    if (sign) quotient.negate();
    *this = quotient;
    return *this;
}

bool Int128::get_bit(int bit) const {
    if (bit < 64)
        return (low >> bit) & 1;
    else
        return (high >> (bit - 64)) & 1;
}

void Int128::set_bit(int bit) {
    if (bit < 64)
        low |= (1ULL << bit);
    else
        high |= (1ULL << (bit - 64));
}

Int128 Int128::operator-() const {
    Int128 res = *this;
    res.negate();
    return res;
}

bool operator==(const Int128& a, const Int128& b) {
    return a.high == b.high && a.low == b.low;
}
bool operator!=(const Int128& a, const Int128& b) {
    return !(a == b);
}
bool operator<(const Int128& a, const Int128& b) {
    if (a.is_negative() != b.is_negative())
        return a.is_negative();
    if (a.high == b.high) return a.low < b.low;
    return a.high < b.high;
}
bool operator>(const Int128& a, const Int128& b) {
    return b < a;
}
bool operator<=(const Int128& a, const Int128& b) {
    return !(b < a);
}
bool operator>=(const Int128& a, const Int128& b) {
    return !(a < b);
}

std::string Int128::str() const {
    if (*this == Int128(0)) return "0";
    Int128 tmp = *this;
    bool neg = tmp.is_negative();
    if (neg) tmp.negate();
    std::string s;
    while (tmp != Int128(0)) {
        Int128 rem = tmp % Int128(10);
        char digit = static_cast<char>('0' + rem.low);
        s += digit;
        tmp = tmp / Int128(10);
    }
    if (neg) s += '-';
    for (size_t i = 0; i < s.size() / 2; ++i) {
        char c = s[i];
        s[i] = s[s.size() - 1 - i];
        s[s.size() - 1 - i] = c;
    }
    return s;
}

std::ostream& operator<<(std::ostream& os, const Int128& val) {
    os << val.str();
    return os;
}

Int128 operator+(Int128 a, const Int128& b) { a += b; return a; }
Int128 operator-(Int128 a, const Int128& b) { a -= b; return a; }
Int128 operator*(Int128 a, const Int128& b) { a *= b; return a; }
Int128 operator/(Int128 a, const Int128& b) { a /= b; return a; }

Int128 operator%(const Int128& a, const Int128& b) {
    Int128 q = a / b;
    return a - q * b;
}
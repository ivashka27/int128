#include <iostream>
#include <string>
#include <algorithm>
#include <cstdint>
class Int128 {
private:
    int64_t hi;
    uint64_t lo;

public:
    Int128() : hi(0), lo(0) {}

    Int128(int64_t v) {
        hi = (v < 0) ? -1 : 0;
        lo = (uint64_t)v;
    }

    bool operator==(const Int128& o) const {
        return hi == o.hi && lo == o.lo;
    }

    bool operator!=(const Int128& o) const {
        return !(*this == o);
    }

    bool operator<(const Int128& o) const {
        if (hi != o.hi) return hi < o.hi;
        return lo < o.lo;
    }

    bool operator>(const Int128& o) const {
        return o < *this;
    }

    bool operator>=(const Int128& o) const {
        return !(*this < o);
    }

    Int128 operator+(const Int128& o) const {
        Int128 r;
        r.lo = lo + o.lo;
        r.hi = hi + o.hi + (r.lo < lo);
        return r;
    }

    Int128 operator-(const Int128& o) const {
        Int128 r;
        r.lo = lo - o.lo;
        r.hi = hi - o.hi - (lo < o.lo);
        return r;
    }

    Int128 operator-() const {
        Int128 r;
        r.lo = ~lo + 1;
        r.hi = ~hi + (r.lo == 0);
        return r;
    }

    Int128& operator+=(const Int128& o) { return *this = *this + o; }
    Int128& operator-=(const Int128& o) { return *this = *this - o; }

    Int128 operator*(const Int128& o) const {
        bool neg = (*this < Int128(0)) ^ (o < Int128(0));

        Int128 a = (*this < Int128(0)) ? -(*this) : *this;
        Int128 b = (o < Int128(0)) ? -o : o;

        Int128 res(0);

        for (Int128 i(0); i < b; i += Int128(1)) {
            res += a;
        }

        return neg ? -res : res;
    }

    Int128 operator/(const Int128& o) const {
        bool neg = (*this < Int128(0)) ^ (o < Int128(0));

        Int128 a = (*this < Int128(0)) ? -(*this) : *this;
        Int128 b = (o < Int128(0)) ? -o : o;

        Int128 q(0);

        while (a >= b) {
            a -= b;
            q += Int128(1);
        }

        return neg ? -q : q;
    }

    Int128& operator*=(const Int128& o) { return *this = *this * o; }
    Int128& operator/=(const Int128& o) { return *this = *this / o; }

    friend std::ostream& operator<<(std::ostream& os, const Int128& v) {
        if (v == Int128(0)) return os << "0";

        Int128 tmp = v;
        bool neg = false;

        if (tmp < Int128(0)) {
            neg = true;
            tmp = -tmp;
        }

        std::string s;

        while (tmp > Int128(0)) {
            Int128 q = tmp / Int128(10);
            Int128 r = tmp - q * Int128(10);

            s.push_back(char('0' + (int)r.lo));
            tmp = q;
        }

        if (neg) s.push_back('-');
        std::reverse(s.begin(), s.end());

        return os << s;
    }
};


int main() {
    Int128 a;
    Int128 b(int64_t{-42});
    Int128 c(123456);

    std::cout << "a=" << a << "\n";
    std::cout << "b=" << b << "\n";
    std::cout << "c=" << c << "\n";

    Int128 x(100);
    Int128 y(3);

    std::cout << "sum=" << (x + y) << "\n";
    std::cout << "diff=" << (x - y) << "\n";
    std::cout << "prod=" << (x * y) << "\n";
    std::cout << "quot=" << (x / y) << "\n";

    Int128 t(10);
    t += Int128(5);
    t *= Int128(7);
    t -= Int128(20);
    t /= Int128(4);

    std::cout << "t=" << t << "\n";

    Int128 neg = -c;
    std::cout << "neg=" << neg << "\n";

    Int128 p(123);
    Int128 q(123);

    std::cout << std::boolalpha;
    std::cout << "p==q: " << (p == q) << "\n";

    return 0;
}
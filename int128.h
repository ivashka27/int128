#pragma once
#include <cstdint>
#include <string>
#include <iostream>
#include <string_view>

class Int128 {
private:
    uint64_t low;
    int64_t high;

public:
    Int128();
    Int128(int64_t x);
    Int128(const std::string& s); 
    Int128(std::string_view s);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128& operator+=(const Int128&);
    Int128& operator-=(const Int128&);
    Int128& operator*=(const Int128&);
    Int128& operator/=(const Int128&);

    friend Int128 operator+(Int128, const Int128&);
    friend Int128 operator-(Int128, const Int128&);
    friend Int128 operator*(Int128, const Int128&);
    friend Int128 operator/(Int128, const Int128&);

    Int128 operator-() const;

    bool operator==(const Int128&) const;
    bool operator!=(const Int128&) const;
    bool operator<(const Int128&) const;

    friend std::ostream& operator<<(std::ostream&, const Int128&);
};
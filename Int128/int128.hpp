#pragma once

#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>

class Int128 {
public:
    Int128();
    Int128(int64_t value);
    explicit Int128(std::string_view str);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128 operator+(const Int128& other) const;
    Int128& operator+=(const Int128& other);

    Int128 operator-(const Int128& other) const;
    Int128& operator-=(const Int128& other);

    Int128 operator*(const Int128& other) const;
    Int128& operator*=(const Int128& other);

    Int128 operator/(const Int128& other) const;
    Int128& operator/=(const Int128& other);
    
    Int128 operator-() const;

    bool operator==(const Int128& other) const;
    bool operator!=(const Int128& other) const;
    bool operator<(const Int128& other) const;

private:
    uint64_t lw;
    int64_t hgh;

    bool is_negative() const;
    Int128 abs() const;
};

std::ostream& operator<<(std::ostream& os, const Int128& value);
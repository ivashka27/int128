#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>
#include <string_view>

class Int128 {
public:
    Int128();
    Int128(int64_t value);
    Int128(std::string_view text);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);

    Int128 operator-() const;

    friend Int128 operator+(Int128 left, const Int128& right);
    friend Int128 operator-(Int128 left, const Int128& right);
    friend Int128 operator*(Int128 left, const Int128& right);
    friend Int128 operator/(Int128 left, const Int128& right);

    friend bool operator==(const Int128& left, const Int128& right);
    friend bool operator!=(const Int128& left, const Int128& right);

    friend std::ostream& operator<<(std::ostream& out, const Int128& value);

private:
    static constexpr unsigned __int128 kUnsignedBit127 = static_cast<unsigned __int128>(1) << 127;
    static constexpr unsigned __int128 kMaxPositiveMagnitude = kUnsignedBit127 - 1;
    static constexpr unsigned __int128 kMaxNegativeMagnitude = kUnsignedBit127;

    // Это значение соответствует -2^127 в двухкомплементарном представлении
    static constexpr __int128 kMinValue = static_cast<__int128>(kUnsignedBit127);
    static constexpr __int128 kMaxValue = static_cast<__int128>(kMaxPositiveMagnitude);

    __int128 value_;
};

#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <iostream>


class Int128 {
    public:

    Int128() = default;
    Int128(int64_t value);
    explicit Int128(std::string_view value);


    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128 & operator+=(const Int128& other);
    friend Int128 operator+(Int128 lhs, const Int128 & rhs);

    Int128 & operator-=(const Int128& other);
    friend Int128 operator-(Int128 lhs, const Int128 & rhs);

    Int128 & operator*=(const Int128& other);
    friend Int128 operator*(Int128 lhs, const Int128 & rhs);

    Int128 & operator/=(const Int128& other);
    friend Int128 operator/(Int128 lhs, const Int128 & rhs);

    Int128 operator-() const;

    friend bool operator==(const Int128 & lhs, const Int128 & rhs);
    friend bool operator!=(const Int128 & lhs, const Int128 & rhs);

    friend std::ostream & operator<<(std::ostream & os, const Int128 & value);


    private:
    static Int128 make_num(uint64_t high, uint64_t low);
    static Int128 add_unsigned(const Int128 & lhs, const Int128 & rhs);
    static Int128 sub_unsigned(const Int128 & lhs, const Int128 & rhs);
    static Int128 mult_unsigned(const Int128 & lhs, const Int128 & rhs);
    static Int128 div_unsigned(const Int128 & lhs, const Int128 & rhs);
    static int compare_unsigned(const Int128 & lhs, const Int128 & rhs);

    static Int128 left_shift(const Int128 & value);
    static Int128 right_shift(const Int128 & value);

    bool is_negative() const;
    bool is_zero() const;
    bool get_bit(int index) const;
    bool set_bit(int index, bool value);
    Int128 absolute() const;


    uint64_t high_ = 0;
    uint64_t low_ = 0;



};  

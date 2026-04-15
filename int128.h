#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <iosfwd>

class Int128 {
public:
    Int128() noexcept;
    explicit Int128(int64_t value) noexcept;
    explicit Int128(std::string_view str);

    explicit operator int64_t() const noexcept;
    explicit operator double() const noexcept;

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

    bool operator==(const Int128& other) const noexcept;
    bool operator!=(const Int128& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Int128& value);

private:
    bool sign_;
    uint64_t hi_;
    uint64_t lo_;
    
    explicit Int128(bool sign, uint64_t hi, uint64_t lo) noexcept;
    static Int128 from_abs_string(std::string_view str);
    static void add_mag(uint64_t a_hi, uint64_t a_lo, uint64_t b_hi, uint64_t b_lo, uint64_t& out_hi, uint64_t& out_lo);
    static void sub_mag(uint64_t a_hi, uint64_t a_lo, uint64_t b_hi, uint64_t b_lo, uint64_t& out_hi, uint64_t& out_lo);
    static bool lt_mag(uint64_t a_hi, uint64_t a_lo, uint64_t b_hi, uint64_t b_lo);
};
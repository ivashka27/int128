#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <ostream>
#include <utility>
#include <stdexcept>

class BigInt128 {
public:
    BigInt128();
    explicit BigInt128(int64_t val);
    explicit BigInt128(std::string_view sv);
    
    explicit operator int64_t() const;
    explicit operator double() const;
    
    std::string to_string() const;
    
    BigInt128 operator-() const;
    
    BigInt128& operator+=(const BigInt128& rhs);
    BigInt128& operator-=(const BigInt128& rhs);
    BigInt128& operator*=(const BigInt128& rhs);
    BigInt128& operator/=(const BigInt128& rhs);
    
    bool operator==(const BigInt128& rhs) const;
    bool operator!=(const BigInt128& rhs) const;

private:
    uint64_t lo_;
    int64_t hi_;
    
    BigInt128(int64_t hi, uint64_t lo);
    
    bool is_zero() const;
    int get_sign() const;
    BigInt128 absolute() const;
    
    BigInt128 do_add(const BigInt128& rhs) const;
    BigInt128 do_sub(const BigInt128& rhs) const;
    BigInt128 do_mul(const BigInt128& rhs) const;
    BigInt128 do_div(const BigInt128& rhs) const;
    std::pair<BigInt128, BigInt128> divmod_impl(const BigInt128& divisor) const;
    
    friend BigInt128 operator+(BigInt128 lhs, const BigInt128& rhs);
    friend BigInt128 operator-(BigInt128 lhs, const BigInt128& rhs);
    friend BigInt128 operator*(BigInt128 lhs, const BigInt128& rhs);
    friend BigInt128 operator/(BigInt128 lhs, const BigInt128& rhs);
    friend BigInt128 operator<<(const BigInt128& val, int shift);
    friend BigInt128 operator>>(const BigInt128& val, int shift);
    friend bool operator<(const BigInt128& lhs, const BigInt128& rhs);
    friend bool operator>(const BigInt128& lhs, const BigInt128& rhs);
    friend bool operator<=(const BigInt128& lhs, const BigInt128& rhs);
    friend bool operator>=(const BigInt128& lhs, const BigInt128& rhs);
    friend std::ostream& operator<<(std::ostream& os, const BigInt128& val);
};

BigInt128 operator+(BigInt128 lhs, const BigInt128& rhs);
BigInt128 operator-(BigInt128 lhs, const BigInt128& rhs);
BigInt128 operator*(BigInt128 lhs, const BigInt128& rhs);
BigInt128 operator/(BigInt128 lhs, const BigInt128& rhs);

BigInt128 operator<<(const BigInt128& val, int shift);
BigInt128 operator>>(const BigInt128& val, int shift);

bool operator<(const BigInt128& lhs, const BigInt128& rhs);
bool operator>(const BigInt128& lhs, const BigInt128& rhs);
bool operator<=(const BigInt128& lhs, const BigInt128& rhs);
bool operator>=(const BigInt128& lhs, const BigInt128& rhs);

std::ostream& operator<<(std::ostream& os, const BigInt128& val);

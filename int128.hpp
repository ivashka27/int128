#pragma once

#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>

class Int128 {
private:
  int64_t U;
  uint64_t L;

  static std::pair<Int128, Int128> divmod(Int128 dividend, Int128 divisor);

public:
  Int128();
  Int128(int64_t integer);
  Int128(std::string_view str);
  ~Int128() = default;

  explicit operator int64_t() const;
  explicit operator double() const;

  std::string str() const;

  Int128 &operator+=(Int128 const &value);
  Int128 &operator-=(Int128 const &value);
  Int128 &operator*=(Int128 const &value);
  Int128 &operator/=(Int128 const &value);

  Int128 operator-() const;

  bool operator==(Int128 const &value) const;
  bool operator!=(Int128 const &value) const;
  bool operator<(Int128 const &value) const;
  bool operator>=(Int128 const &value) const;

  friend std::ostream &operator<<(std::ostream &os, const Int128 &integer) {
    if (integer == Int128(0)) {
      os << "0";
      return os;
    }
    os << integer.str();
    return os;
  }
};

Int128 operator+(Int128 left, Int128 const &right);
Int128 operator-(Int128 left, Int128 const &right);
Int128 operator*(Int128 left, Int128 const &right);
Int128 operator/(Int128 left, Int128 const &right);

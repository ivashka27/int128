#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>
#include <string_view>

class Int128 {
public:
  Int128();
  explicit Int128(int64_t v);
  explicit Int128(std::string_view s);

  explicit operator int64_t() const;
  explicit operator double() const;

  std::string str() const;

  Int128 operator-() const;

  friend Int128 operator+(const Int128& a, const Int128& b);
  friend Int128 operator-(const Int128& a, const Int128& b);
  friend Int128 operator*(const Int128& a, const Int128& b);
  friend Int128 operator/(const Int128& a, const Int128& b);

  Int128& operator+=(const Int128& other);
  Int128& operator-=(const Int128& other);
  Int128& operator*=(const Int128& other);
  Int128& operator/=(const Int128& other);

  friend bool operator==(const Int128& a, const Int128& b);
  friend bool operator!=(const Int128& a, const Int128& b);

  friend std::ostream& operator<<(std::ostream& os, const Int128& v);

  static Int128 min();
  static Int128 max();

private:
  using Signed = __int128;
  using Unsigned = unsigned __int128;

  explicit Int128(Signed raw, int);

  static Unsigned abs_u128(Signed v);
  static Signed parse(std::string_view s);

  Signed value_{0};
};

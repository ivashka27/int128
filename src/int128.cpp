#include "int128.h"

#include <algorithm>
#include <cctype>
#include <limits>
#include <ostream>
#include <stdexcept>

Int128::Int128() : value_(0) {}

Int128::Int128(int64_t v) : value_(static_cast<Signed>(v)) {}

Int128::Int128(std::string_view s) : value_(parse(s)) {}

Int128::Int128(Signed raw, int) : value_(raw) {}

Int128::operator int64_t() const {
  return static_cast<int64_t>(value_);
}

Int128::operator double() const {
  return static_cast<double>(value_);
}

Int128::Unsigned Int128::abs_u128(Signed v) {
  if (v >= 0) {
    return static_cast<Unsigned>(v);
  }
  return static_cast<Unsigned>(-(v + 1)) + 1;
}

static unsigned __int128 pow2_u128(int bit) {
  return (static_cast<unsigned __int128>(1) << bit);
}

Int128::Signed Int128::parse(std::string_view s) {
  if (s.empty()) {
    return 0;
  }

  size_t i = 0;
  bool neg = false;
  if (s[i] == '+' || s[i] == '-') {
    neg = (s[i] == '-');
    ++i;
  }

  Unsigned mag = 0;
  const Unsigned max_pos = pow2_u128(127) - 1;
  const Unsigned max_neg = pow2_u128(127);
  const Unsigned limit = neg ? max_neg : max_pos;

  for (; i < s.size(); ++i) {
    const unsigned char ch = static_cast<unsigned char>(s[i]);
    if (!std::isdigit(ch)) {
      break;
    }
    const unsigned digit = static_cast<unsigned>(ch - '0');

    if (mag > (limit - digit) / 10) {
      mag = limit;
    } else {
      mag = mag * 10 + digit;
    }
  }

  if (!neg) {
    return static_cast<Signed>(mag);
  }

  if (mag == max_neg) {
    return static_cast<Signed>(mag);
  }
  return -static_cast<Signed>(mag);
}

std::string Int128::str() const {
  if (value_ == 0) {
    return "0";
  }

  const bool neg = value_ < 0;
  Unsigned tmp = abs_u128(value_);

  std::string out;
  while (tmp != 0) {
    const Unsigned q = tmp / 10;
    const Unsigned r = tmp - q * 10;
    out.push_back(static_cast<char>('0' + static_cast<unsigned>(r)));
    tmp = q;
  }
  if (neg) {
    out.push_back('-');
  }
  std::reverse(out.begin(), out.end());
  return out;
}

Int128 Int128::operator-() const {
  return Int128(static_cast<Signed>(-value_), 0);
}

Int128 operator+(const Int128& a, const Int128& b) {
  return Int128(static_cast<Int128::Signed>(a.value_ + b.value_), 0);
}

Int128 operator-(const Int128& a, const Int128& b) {
  return Int128(static_cast<Int128::Signed>(a.value_ - b.value_), 0);
}

Int128 operator*(const Int128& a, const Int128& b) {
  return Int128(static_cast<Int128::Signed>(a.value_ * b.value_), 0);
}

Int128 operator/(const Int128& a, const Int128& b) {
  return Int128(static_cast<Int128::Signed>(a.value_ / b.value_), 0);
}

Int128& Int128::operator+=(const Int128& other) {
  value_ = static_cast<Signed>(value_ + other.value_);
  return *this;
}

Int128& Int128::operator-=(const Int128& other) {
  value_ = static_cast<Signed>(value_ - other.value_);
  return *this;
}

Int128& Int128::operator*=(const Int128& other) {
  value_ = static_cast<Signed>(value_ * other.value_);
  return *this;
}

Int128& Int128::operator/=(const Int128& other) {
  value_ = static_cast<Signed>(value_ / other.value_);
  return *this;
}

bool operator==(const Int128& a, const Int128& b) {
  return a.value_ == b.value_;
}

bool operator!=(const Int128& a, const Int128& b) {
  return !(a == b);
}

std::ostream& operator<<(std::ostream& os, const Int128& v) {
  return os << v.str();
}

Int128 Int128::min() {
  const Unsigned u = pow2_u128(127);
  return Int128(static_cast<Signed>(u), 0);
}

Int128 Int128::max() {
  const Unsigned u = pow2_u128(127) - 1;
  return Int128(static_cast<Signed>(u), 0);
}

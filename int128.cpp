#include "int128.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

Int128::Int128() : U(0), L(0) {}

Int128::Int128(int64_t integer) {
  U = (integer >= 0) ? 0 : -1LL;
  L = static_cast<uint64_t>(integer);
}

Int128::Int128(std::string_view str) {
  U = 0;
  L = 0;
  if (!str.empty()) {
    int i = 0;
    bool is_negative = false;
    if (str[0] == '-') {
      is_negative = true;
      i++;
    }
    for (; i < str.size(); i++) {
      char ch = str[i];
      if (ch < '0' || ch > '9') {
        throw std::invalid_argument("Invalid character in string");
      }
      int digit = ch - '0';
      *this = (*this * Int128(10)) + Int128(digit);
    }
    if (is_negative) {
      *this = -(*this);
    }
  }
}

Int128::operator int64_t() const { return static_cast<int64_t>(L); }

Int128::operator double() const {
  return std::ldexp(static_cast<double>(U), 64) + static_cast<double>(L);
}

std::pair<Int128, Int128> Int128::divmod(Int128 dividend, Int128 divisor) {
  if (divisor == Int128(0)) {
    throw std::domain_error("Division by zero");
  }
  bool neg_dividend = dividend.U < 0;
  bool neg_divisor = divisor.U < 0;

  if (neg_dividend)
    dividend = -dividend;
  if (neg_divisor)
    divisor = -divisor;

  Int128 quotient(0);
  Int128 remainder(0);

  for (int i = 127; i >= 0; i--) {
    remainder.U = (remainder.U << 1) | (remainder.L >> 63);
    remainder.L <<= 1;

    uint64_t bit = 0;
    if (i >= 64) {
      bit = (static_cast<uint64_t>(dividend.U) >> (i - 64)) & 1;
    } else {
      bit = (dividend.L >> i) & 1;
    }
    remainder.L |= bit;

    if (remainder >= divisor) {
      remainder -= divisor;
      if (i >= 64) {
        quotient.U |= (1ULL << (i - 64));
      } else {
        quotient.L |= (1ULL << i);
      }
    }
  }

  if (neg_dividend != neg_divisor && quotient != Int128(0))
    quotient = -quotient;
  if (neg_dividend && remainder != Int128(0))
    remainder = -remainder;

  return {quotient, remainder};
}

std::string Int128::str() const {
  if (*this == Int128(0))
    return "0";
  Int128 temp = *this;
  bool is_neg = false;
  if (temp.U < 0) {
    is_neg = true;
    temp = -temp;
  }
  std::string res = "";
  while (temp != Int128(0)) {
    auto [quot, rem] = divmod(temp, Int128(10));
    int digit = static_cast<int>(static_cast<int64_t>(rem.L));
    res += static_cast<char>('0' + digit);
    temp = quot;
  }
  if (is_neg)
    res += "-";
  std::reverse(res.begin(), res.end());
  return res;
}

Int128 &Int128::operator+=(Int128 const &value) {
  int64_t carry_l = L >= std::numeric_limits<uint64_t>::max() - value.L;

  L += value.L;
  U += value.U + carry_l;

  return *this;
}

Int128 operator+(Int128 left, Int128 const &right) {
  left += right;
  return left;
}

Int128 &Int128::operator-=(Int128 const &value) {
  uint64_t carry_l = (this->L < value.L) ? 1 : 0;
  this->L -= value.L;
  this->U -= (value.U + carry_l);
  return *this;
}

Int128 operator-(Int128 left, Int128 const &right) {
  left -= right;
  return left;
}

Int128 Int128::operator-() const {
  // should be corrrectly inverted
  // just U = -U won't work because of L
  Int128 res;
  res.U = ~U;
  res.L = ~L;
  res += Int128(1);
  return res;
}

Int128 &Int128::operator*=(Int128 const &value) {
  // Using FOIL method
  // quadratic unused

  bool sign_left = U < 0;
  bool sign_right = value.U < 0;
  Int128 a = sign_left ? -(*this) : *this;
  Int128 b = sign_right ? -value : value;

  uint64_t aL = a.L, aU = static_cast<uint64_t>(a.U);
  uint64_t bL = b.L, bU = static_cast<uint64_t>(b.U);

  // split into 4 parts to prevent overflow
  uint64_t L_L = aL & 0xFFFFFFFF;
  uint64_t L_H = aL >> 32;
  uint64_t R_L = bL & 0xFFFFFFFF;
  uint64_t R_H = bL >> 32;

  uint64_t c0 = L_L * R_L;
  uint64_t c1 = L_H * R_L + (c0 >> 32);
  uint64_t c2 = c1 >> 32;
  c1 = (c1 & 0xFFFFFFFF) + L_L * R_H;

  this->L = (c1 << 32) | (c0 & 0xFFFFFFFF);
  this->U = aU * bL + aL * bU + c2 + (c1 >> 32) + L_H * R_H;

  if (sign_left != sign_right) {
    *this = -(*this);
  }
  return *this;
}

Int128 operator*(Int128 left, Int128 const &right) {
  left *= right;
  return left;
}

Int128 &Int128::operator/=(Int128 const &value) {
  auto pair = divmod(*this, value);
  *this = pair.first;
  return *this;
}

Int128 operator/(Int128 left, Int128 const &right) {
  left /= right;
  return left;
}

bool Int128::operator==(Int128 const &value) const {
  return U == value.U && L == value.L;
}

bool Int128::operator!=(Int128 const &value) const { return !(*this == value); }

bool Int128::operator<(Int128 const &value) const {
  if (U != value.U) {
    return U < value.U;
  }
  return L < value.L;
}

bool Int128::operator>=(Int128 const &value) const { return !(*this < value); }

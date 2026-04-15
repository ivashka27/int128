#include "int128.h"

#include <algorithm>
#include <ostream>

namespace {

bool IsDigit(char c) {
    return c >= '0' && c <= '9';
}

}  // namespace

Int128::Int128() : value_(0) {
}

Int128::Int128(int64_t value) : value_(value) {
}

Int128::Int128(std::string_view text) : value_(0) {
    if (text.empty()) {
        return;
    }

    std::size_t pos = 0;
    bool negative = false;

    if (text[pos] == '+' || text[pos] == '-') {
        negative = (text[pos] == '-');
        ++pos;
    }

    unsigned __int128 magnitude = 0;
    bool has_digits = false;
    const unsigned __int128 limit = negative ? kMaxNegativeMagnitude : kMaxPositiveMagnitude;

    for (; pos < text.size(); ++pos) {
        const char c = text[pos];
        if (!IsDigit(c)) {
            break;
        }

        has_digits = true;
        const unsigned digit = static_cast<unsigned>(c - '0');

        // Сначала проверяем, можно ли безопасно добавить следующую цифру,
        // и только потом обновляем число.
        if (magnitude > (limit - digit) / 10) {
            magnitude = limit;
            continue;
        }

        magnitude = magnitude * 10 + digit;
    }

    if (!has_digits) {
        return;
    }

    if (!negative) {
        value_ = static_cast<__int128>(magnitude);
        return;
    }

    if (magnitude == kMaxNegativeMagnitude) {
        value_ = kMinValue;
        return;
    }

    value_ = -static_cast<__int128>(magnitude);
}

Int128::operator int64_t() const {
    return static_cast<int64_t>(value_);
}

Int128::operator double() const {
    return static_cast<double>(value_);
}

std::string Int128::str() const {
    if (value_ == 0) {
        return "0";
    }

    const bool negative = (value_ < 0);
    unsigned __int128 magnitude = 0;

    if (!negative) {
        magnitude = static_cast<unsigned __int128>(value_);
    } else if (value_ == kMinValue) {
        magnitude = kMaxNegativeMagnitude;
    } else {
        magnitude = static_cast<unsigned __int128>(-value_);
    }

    std::string result;
    while (magnitude > 0) {
        const unsigned digit = static_cast<unsigned>(magnitude % 10);
        result.push_back(static_cast<char>('0' + digit));
        magnitude /= 10;
    }

    if (negative) {
        result.push_back('-');
    }

    std::reverse(result.begin(), result.end());
    return result;
}

Int128& Int128::operator+=(const Int128& other) {
    __int128 result = 0;
    if (__builtin_add_overflow(value_, other.value_, &result)) {
        // Если вышли за границы типа, аккуратно упираемся в предел.
        result = (other.value_ >= 0) ? kMaxValue : kMinValue;
    }

    value_ = result;
    return *this;
}

Int128& Int128::operator-=(const Int128& other) {
    __int128 result = 0;
    if (__builtin_sub_overflow(value_, other.value_, &result)) {
        result = (other.value_ >= 0) ? kMinValue : kMaxValue;
    }

    value_ = result;
    return *this;
}

Int128& Int128::operator*=(const Int128& other) {
    __int128 result = 0;
    if (__builtin_mul_overflow(value_, other.value_, &result)) {
        const bool same_sign = (value_ >= 0) == (other.value_ >= 0);
        result = same_sign ? kMaxValue : kMinValue;
    }

    value_ = result;
    return *this;
}

Int128& Int128::operator/=(const Int128& other) {
    if (other.value_ == 0) {
        // ошибки отдельно не обрабатываем, поэтому оставляем значение как есть
        return *this;
    }

    if (value_ == kMinValue && other.value_ == -1) {
        value_ = kMaxValue;
        return *this;
    }

    value_ /= other.value_;
    return *this;
}

Int128 Int128::operator-() const {
    Int128 copy(*this);
    if (copy.value_ == kMinValue) {
        copy.value_ = kMaxValue;
    } else {
        copy.value_ = -copy.value_;
    }
    return copy;
}

Int128 operator+(Int128 left, const Int128& right) {
    left += right;
    return left;
}

Int128 operator-(Int128 left, const Int128& right) {
    left -= right;
    return left;
}

Int128 operator*(Int128 left, const Int128& right) {
    left *= right;
    return left;
}

Int128 operator/(Int128 left, const Int128& right) {
    left /= right;
    return left;
}

bool operator==(const Int128& left, const Int128& right) {
    return left.value_ == right.value_;
}

bool operator!=(const Int128& left, const Int128& right) {
    return !(left == right);
}

std::ostream& operator<<(std::ostream& out, const Int128& value) {
    return out << value.str();
}

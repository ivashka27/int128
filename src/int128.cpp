#include "int128.hpp"

#include <algorithm>
#include <limits>

namespace {

constexpr unsigned __int128 kMinMagnitude = (static_cast<unsigned __int128>(1) << 127);

unsigned __int128 MaxAllowedMagnitude(bool negative) {
    return negative ? kMinMagnitude : (kMinMagnitude - 1);
}

}  // namespace

Int128::Int128() : low_(0), high_(0), negative_(false) {
}

Int128::Int128(int64_t value) : low_(0), high_(0), negative_(value < 0) {
    if (value == std::numeric_limits<int64_t>::min()) {
        const unsigned __int128 magnitude = static_cast<unsigned __int128>(1) << 63;
        low_ = static_cast<uint64_t>(magnitude);
        high_ = static_cast<uint64_t>(magnitude >> 64);
        return;
    }
    const uint64_t abs_value = value < 0 ? static_cast<uint64_t>(-value) : static_cast<uint64_t>(value);
    low_ = abs_value;
    high_ = 0;
    NormalizeZero();
}

Int128::Int128(std::string_view value) : low_(0), high_(0), negative_(false) {
    if (value.empty()) {
        return;
    }

    size_t pos = 0;
    if (value.front() == '-') {
        negative_ = true;
        pos = 1;
    } else if (value.front() == '+') {
        pos = 1;
    }

    unsigned __int128 magnitude = 0;
    for (; pos < value.size(); ++pos) {
        const char c = value[pos];
        if (c < '0' || c > '9') {
            continue;
        }
        magnitude = magnitude * 10 + static_cast<unsigned __int128>(c - '0');
    }

    *this = FromUnsignedMagnitude(magnitude, negative_);
}

Int128::Int128(uint64_t low, uint64_t high, bool negative) : low_(low), high_(high), negative_(negative) {
    NormalizeZero();
}

Int128::operator int64_t() const {
    const unsigned __int128 magnitude = Magnitude();
    constexpr unsigned __int128 kInt64MinMagnitude = static_cast<unsigned __int128>(1) << 63;
    constexpr unsigned __int128 kInt64MaxMagnitude = (static_cast<unsigned __int128>(1) << 63) - 1;

    if (negative_) {
        if (magnitude >= kInt64MinMagnitude) {
            return std::numeric_limits<int64_t>::min();
        }
        return -static_cast<int64_t>(magnitude);
    }

    if (magnitude > kInt64MaxMagnitude) {
        return std::numeric_limits<int64_t>::max();
    }
    return static_cast<int64_t>(magnitude);
}

Int128::operator double() const {
    const double factor = static_cast<double>(std::numeric_limits<uint64_t>::max()) + 1.0;
    const double value = static_cast<double>(high_) * factor + static_cast<double>(low_);
    return negative_ ? -value : value;
}

std::string Int128::str() const {
    if (IsZero()) {
        return "0";
    }

    unsigned __int128 magnitude = Magnitude();
    std::string digits;
    while (magnitude > 0) {
        const unsigned int digit = static_cast<unsigned int>(magnitude % 10);
        digits.push_back(static_cast<char>('0' + digit));
        magnitude /= 10;
    }
    std::reverse(digits.begin(), digits.end());
    if (negative_) {
        digits.insert(digits.begin(), '-');
    }
    return digits;
}

Int128& Int128::operator+=(const Int128& other) {
    const unsigned __int128 lhs_mag = Magnitude();
    const unsigned __int128 rhs_mag = other.Magnitude();

    if (negative_ == other.negative_) {
        return *this = FromUnsignedMagnitude(lhs_mag + rhs_mag, negative_);
    }

    if (lhs_mag >= rhs_mag) {
        return *this = FromUnsignedMagnitude(lhs_mag - rhs_mag, negative_);
    }
    return *this = FromUnsignedMagnitude(rhs_mag - lhs_mag, other.negative_);
}

Int128& Int128::operator-=(const Int128& other) {
    return *this += (-other);
}

Int128& Int128::operator*=(const Int128& other) {
    const unsigned __int128 lhs_mag = Magnitude();
    const unsigned __int128 rhs_mag = other.Magnitude();
    const bool result_negative = negative_ != other.negative_;
    return *this = FromUnsignedMagnitude(lhs_mag * rhs_mag, result_negative);
}

Int128& Int128::operator/=(const Int128& other) {
    const unsigned __int128 rhs_mag = other.Magnitude();
    if (rhs_mag == 0) {
        return *this;
    }
    const unsigned __int128 lhs_mag = Magnitude();
    const bool result_negative = negative_ != other.negative_;
    return *this = FromUnsignedMagnitude(lhs_mag / rhs_mag, result_negative);
}

Int128 Int128::operator-() const {
    if (IsZero()) {
        return *this;
    }
    return Int128(low_, high_, !negative_);
}

Int128 operator+(Int128 lhs, const Int128& rhs) {
    lhs += rhs;
    return lhs;
}

Int128 operator-(Int128 lhs, const Int128& rhs) {
    lhs -= rhs;
    return lhs;
}

Int128 operator*(Int128 lhs, const Int128& rhs) {
    lhs *= rhs;
    return lhs;
}

Int128 operator/(Int128 lhs, const Int128& rhs) {
    lhs /= rhs;
    return lhs;
}

bool operator==(const Int128& lhs, const Int128& rhs) {
    return lhs.low_ == rhs.low_ && lhs.high_ == rhs.high_ && lhs.negative_ == rhs.negative_;
}

bool operator!=(const Int128& lhs, const Int128& rhs) {
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& out, const Int128& value) {
    out << value.str();
    return out;
}

Int128 Int128::FromUnsignedMagnitude(unsigned __int128 magnitude, bool negative) {
    const unsigned __int128 max_magnitude = MaxAllowedMagnitude(negative);
    if (magnitude > max_magnitude) {
        magnitude = max_magnitude;
    }

    Int128 result(
        static_cast<uint64_t>(magnitude),
        static_cast<uint64_t>(magnitude >> 64),
        negative
    );
    result.NormalizeZero();
    return result;
}

unsigned __int128 Int128::Magnitude() const {
    return (static_cast<unsigned __int128>(high_) << 64) | static_cast<unsigned __int128>(low_);
}

bool Int128::IsZero() const {
    return low_ == 0 && high_ == 0;
}

void Int128::NormalizeZero() {
    if (IsZero()) {
        negative_ = false;
    }
}

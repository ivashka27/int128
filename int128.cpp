#include "int128.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {
struct UInt128 {
    uint64_t high = 0;
    uint64_t low = 0;
};

bool is_zero(UInt128 value) {
    return value.high == 0 && value.low == 0;
}

bool less_than(UInt128 a, UInt128 b) {
    if (a.high != b.high) {
        return a.high < b.high;
    }

    return a.low < b.low;
}

bool greater_or_equal(UInt128 a, UInt128 b) {
    return !less_than(a, b);
}

UInt128 add(UInt128 a, UInt128 b) {
    UInt128 result;

    result.low = a.low + b.low;
    result.high = a.high + b.high + (result.low < a.low ? 1 : 0);

    return result;
}

UInt128 subtract(UInt128 a, UInt128 b) {
    UInt128 result;

    result.low = a.low - b.low;
    result.high = a.high - b.high - (a.low < b.low ? 1 : 0);

    return result;
}

UInt128 shift_left_one(UInt128 value) {
    UInt128 result;

    result.high = (value.high << 1) | (value.low >> 63);
    result.low = value.low << 1;

    return result;
}

bool get_bit(UInt128 value, int bit) {
    if (bit < 64) {
        return ((value.low >> bit) & 1ULL) != 0;
    }

    return ((value.high >> (bit - 64)) & 1ULL) != 0;
}

void set_bit(UInt128& value, int bit) {
    if (bit < 64) {
        value.low |= (1ULL << bit);
    } else {
        value.high |= (1ULL << (bit - 64));
    }
}

UInt128 negate_bits(UInt128 value) {
    value.high = ~value.high;
    value.low = ~value.low;

    value.low += 1;

    if (value.low == 0) {
        value.high += 1;
    }

    return value;
}

UInt128 divide_unsigned(UInt128 dividend, UInt128 divisor, UInt128* remainder = nullptr) {
    UInt128 quotient;
    UInt128 current;

    for (int bit = 127; bit >= 0; --bit) {
        current = shift_left_one(current);

        if (get_bit(dividend, bit)) {
            current.low |= 1ULL;
        }

        if (greater_or_equal(current, divisor)) {
            current = subtract(current, divisor);
            set_bit(quotient, bit);
        }
    }

    if (remainder != nullptr) {
        *remainder = current;
    }

    return quotient;
}

UInt128 divide_by_10(UInt128 value, uint32_t& remainder) {
    UInt128 rem;
    UInt128 quotient;
    UInt128 ten{0, 10};

    for (int bit = 127; bit >= 0; --bit) {
        rem = shift_left_one(rem);

        if (get_bit(value, bit)) {
            rem.low |= 1ULL;
        }

        if (greater_or_equal(rem, ten)) {
            rem = subtract(rem, ten);
            set_bit(quotient, bit);
        }
    }

    remainder = static_cast<uint32_t>(rem.low);
    return quotient;
}
}

Int128::Int128() : high(0), low(0) {
}

Int128::Int128(int64_t value)
    : high(value < 0 ? -1 : 0),
      low(static_cast<uint64_t>(value)) {
}

Int128::Int128(int64_t high_part, uint64_t low_part)
    : high(high_part),
      low(low_part) {
}

Int128::Int128(std::string_view value) : high(0), low(0) {
    bool negative = false;
    size_t position = 0;

    if (!value.empty() && value[0] == '-') {
        negative = true;
        position = 1;
    } else if (!value.empty() && value[0] == '+') {
        position = 1;
    }

    for (; position < value.size(); ++position) {
        char c = value[position];

        if (c < '0' || c > '9') {
            continue;
        }

        *this *= Int128(10);
        *this += Int128(static_cast<int64_t>(c - '0'));
    }

    if (negative) {
        *this = -*this;
    }
}

Int128::operator int64_t() const {
    return static_cast<int64_t>(low);
}

Int128::operator double() const {
    UInt128 magnitude;
    bool negative = high < 0;

    if (negative) {
        magnitude = negate_bits({static_cast<uint64_t>(high), low});
    } else {
        magnitude = {static_cast<uint64_t>(high), low};
    }

    double result = std::ldexp(static_cast<double>(magnitude.high), 64);
    result += static_cast<double>(magnitude.low);

    return negative ? -result : result;
}

std::string Int128::str() const {
    UInt128 value;
    bool negative = high < 0;

    if (negative) {
        value = negate_bits({static_cast<uint64_t>(high), low});
    } else {
        value = {static_cast<uint64_t>(high), low};
    }

    if (is_zero(value)) {
        return "0";
    }

    std::string result;

    while (!is_zero(value)) {
        uint32_t digit = 0;
        value = divide_by_10(value, digit);
        result.push_back(static_cast<char>('0' + digit));
    }

    if (negative) {
        result.push_back('-');
    }

    std::reverse(result.begin(), result.end());
    return result;
}

Int128 Int128::operator+() const {
    return *this;
}

Int128 Int128::operator-() const {
    UInt128 result = negate_bits({static_cast<uint64_t>(high), low});
    return Int128(static_cast<int64_t>(result.high), result.low);
}

Int128 Int128::operator+(const Int128& other) const {
    UInt128 result = add(
        {static_cast<uint64_t>(high), low},
        {static_cast<uint64_t>(other.high), other.low}
    );

    return Int128(static_cast<int64_t>(result.high), result.low);
}

Int128 Int128::operator-(const Int128& other) const {
    return *this + (-other);
}

Int128 Int128::operator*(const Int128& other) const {
    UInt128 left{static_cast<uint64_t>(high), low};
    UInt128 right{static_cast<uint64_t>(other.high), other.low};
    UInt128 result;

    for (int bit = 0; bit < 128; ++bit) {
        if (get_bit(right, bit)) {
            result = add(result, left);
        }

        left = shift_left_one(left);
    }

    return Int128(static_cast<int64_t>(result.high), result.low);
}

Int128 Int128::operator/(const Int128& other) const {
    bool negative = (high < 0) != (other.high < 0);

    UInt128 dividend = high < 0
        ? negate_bits({static_cast<uint64_t>(high), low})
        : UInt128{static_cast<uint64_t>(high), low};

    UInt128 divisor = other.high < 0
        ? negate_bits({static_cast<uint64_t>(other.high), other.low})
        : UInt128{static_cast<uint64_t>(other.high), other.low};

    UInt128 quotient = divide_unsigned(dividend, divisor);

    if (negative) {
        quotient = negate_bits(quotient);
    }

    return Int128(static_cast<int64_t>(quotient.high), quotient.low);
}

Int128& Int128::operator+=(const Int128& other) {
    *this = *this + other;
    return *this;
}

Int128& Int128::operator-=(const Int128& other) {
    *this = *this - other;
    return *this;
}

Int128& Int128::operator*=(const Int128& other) {
    *this = *this * other;
    return *this;
}

Int128& Int128::operator/=(const Int128& other) {
    *this = *this / other;
    return *this;
}
bool Int128::operator==(const Int128& other) const {
    return high == other.high && low == other.low;
}
bool Int128::operator!=(const Int128& other) const {
    return !(*this == other);
}
bool Int128::operator<(const Int128& other) const {
    if (high != other.high) {
        return high < other.high;
    }

    return low < other.low;
}
bool Int128::operator<=(const Int128& other) const {
    return *this < other || *this == other;
}
bool Int128::operator>(const Int128& other) const {
    return other < *this;
}
bool Int128::operator>=(const Int128& other) const {
    return other <= *this;
}
std::ostream& operator<<(std::ostream& out, const Int128& value) {
    return out << value.str();
}
std::ostream& operator<<(std::ostream& out, const Expression& expression) {
    expression.print(out);
    return out;
}
Const::Const(const Int128& value) : value(value) {
}
Const::Const(int64_t value) : value(value) {
}
Const::Const(std::string_view value) : value(value) {
}
Int128 Const::eval(const Variables&) const {
    return value;
}
Expression* Const::clone() const {
    return new Const(*this);
}
void Const::print(std::ostream& out) const {
    out << value;
}
Variable::Variable(std::string name) : name(std::move(name)) {
}
Int128 Variable::eval(const Variables& variables) const {
    return variables.at(name);
}
Expression* Variable::clone() const {
    return new Variable(*this);
}
void Variable::print(std::ostream& out) const {
    out << name;
}
Negate::Negate(const Expression& expression)
    : expression(expression.clone()) {
}
Negate::Negate(const Negate& other)
    : expression(other.expression->clone()) {
}
Negate& Negate::operator=(const Negate& other) {
    if (this != &other) {
        expression.reset(other.expression->clone());
    }

    return *this;
}
Int128 Negate::eval(const Variables& variables) const {
    return -expression->eval(variables);
}
Expression* Negate::clone() const {
    return new Negate(*this);
}
void Negate::print(std::ostream& out) const {
    out << "(-" << *expression << ")";
}
BinaryOperation::BinaryOperation(const Expression& left, const Expression& right)
    : left(left.clone()),
      right(right.clone()) {
}
BinaryOperation::BinaryOperation(const BinaryOperation& other)
    : left(other.left->clone()),
      right(other.right->clone()) {
}
BinaryOperation& BinaryOperation::operator=(const BinaryOperation& other) {
    if (this != &other) {
        left.reset(other.left->clone());
        right.reset(other.right->clone());
    }

    return *this;
}
Add::Add(const Expression& left, const Expression& right)
    : BinaryOperation(left, right) {
}
Int128 Add::eval(const Variables& variables) const {
    return left->eval(variables) + right->eval(variables);
}
Expression* Add::clone() const {
    return new Add(*this);
}
void Add::print(std::ostream& out) const {
    out << "(" << *left << " + " << *right << ")";
}
Subtract::Subtract(const Expression& left, const Expression& right)
    : BinaryOperation(left, right) {
}
Int128 Subtract::eval(const Variables& variables) const {
    return left->eval(variables) - right->eval(variables);
}
Expression* Subtract::clone() const {
    return new Subtract(*this);
}
void Subtract::print(std::ostream& out) const {
    out << "(" << *left << " - " << *right << ")";
}
Multiply::Multiply(const Expression& left, const Expression& right)
    : BinaryOperation(left, right) {
}
Int128 Multiply::eval(const Variables& variables) const {
    return left->eval(variables) * right->eval(variables);
}
Expression* Multiply::clone() const {
    return new Multiply(*this);
}
void Multiply::print(std::ostream& out) const {
    out << "(" << *left << " * " << *right << ")";
}
Divide::Divide(const Expression& left, const Expression& right)
    : BinaryOperation(left, right) {
}
Int128 Divide::eval(const Variables& variables) const {
    return left->eval(variables) / right->eval(variables);
}
Expression* Divide::clone() const {
    return new Divide(*this);
}
void Divide::print(std::ostream& out) const {
    out << "(" << *left << " / " << *right << ")";
}
Negate operator-(const Expression& expression) {
    return Negate(expression);
}
Add operator+(const Expression& left, const Expression& right) {
    return Add(left, right);
}
Subtract operator-(const Expression& left, const Expression& right) {
    return Subtract(left, right);
}
Multiply operator*(const Expression& left, const Expression& right) {
    return Multiply(left, right);
}
Divide operator/(const Expression& left, const Expression& right) {
    return Divide(left, right);
}
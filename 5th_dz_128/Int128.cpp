#include "Int128.hpp"

#include <algorithm>
#include <iostream>

Int128::Int128() = default;

Int128::Int128(int64_t value)
    : hi_(value < 0 ? UINT64_MAX : 0),
      lo_(static_cast<uint64_t>(value)) {
}

Int128::Int128(std::string_view sv) {
    *this = from_string(sv);
}

Int128::operator int64_t() const {
    return static_cast<int64_t>(lo_);
}

Int128::operator double() const {
    static constexpr double kTwo64 = 18446744073709551616.0;

    if (!is_negative()) {
        return static_cast<double>(hi_) * kTwo64 + static_cast<double>(lo_);
    }

    const UInt128 mag = abs_bits(*this);
    return -(static_cast<double>(mag.hi) * kTwo64 + static_cast<double>(mag.lo));
}

std::string Int128::str() const {
    if (is_zero()) {
        return "0";
    }

    UInt128 value = abs_bits(*this);
    const UInt128 ten{0, 10};

    std::string digits;
    while (!is_zero_u(value)) {
        const auto [q, r] = divmod_u(value, ten);
        digits.push_back(static_cast<char>('0' + r.lo));
        value = q;
    }

    if (is_negative()) {
        digits.push_back('-');
    }

    std::reverse(digits.begin(), digits.end());
    return digits;
}

Int128& Int128::operator+=(const Int128& other) {
    const uint64_t old_lo = lo_;
    lo_ += other.lo_;
    hi_ += other.hi_ + (lo_ < old_lo ? 1ULL : 0ULL);
    return *this;
}

Int128& Int128::operator-=(const Int128& other) {
    return *this += (-other);
}

Int128& Int128::operator*=(const Int128& other) {
    const bool negative = is_negative() ^ other.is_negative();

    const UInt128 a = abs_bits(*this);
    const UInt128 b = abs_bits(other);
    const UInt128 product = mul_u(a, b);

    *this = from_bits(product);
    if (negative) {
        *this = -(*this);
    }
    return *this;
}

Int128& Int128::operator/=(const Int128& other) {
    const bool negative = is_negative() ^ other.is_negative();

    const UInt128 a = abs_bits(*this);
    const UInt128 b = abs_bits(other);

    const auto [q, _] = divmod_u(a, b);
    *this = from_bits(q);

    if (negative) {
        *this = -(*this);
    }
    return *this;
}

Int128 Int128::operator-() const {
    Int128 result;
    result.hi_ = ~hi_;
    result.lo_ = ~lo_;
    ++result.lo_;
    if (result.lo_ == 0) {
        ++result.hi_;
    }
    return result;
}

Int128 Int128::from_bits(UInt128 bits) {
    Int128 result;
    result.hi_ = bits.hi;
    result.lo_ = bits.lo;
    return result;
}

Int128 Int128::from_string(std::string_view sv) {
    bool negative = false;
    size_t pos = 0;

    if (!sv.empty() && (sv.front() == '+' || sv.front() == '-')) {
        negative = (sv.front() == '-');
        pos = 1;
    }

    Int128 result(0);
    for (; pos < sv.size(); ++pos) {
        const int digit = sv[pos] - '0';
        result = result * Int128(10) + Int128(digit);
    }

    if (negative) {
        result = -result;
    }
    return result;
}

bool Int128::is_negative() const {
    return (hi_ >> 63) != 0;
}

bool Int128::is_zero() const {
    return hi_ == 0 && lo_ == 0;
}

bool Int128::is_zero_u(const UInt128& x) {
    return x.hi == 0 && x.lo == 0;
}

Int128::UInt128 Int128::sub_u(UInt128 a, UInt128 b) {
    UInt128 result;
    result.lo = a.lo - b.lo;
    result.hi = a.hi - b.hi - (a.lo < b.lo ? 1ULL : 0ULL);
    return result;
}

int Int128::cmp_u(const UInt128& a, const UInt128& b) {
    if (a.hi != b.hi) {
        return a.hi < b.hi ? -1 : 1;
    }
    if (a.lo != b.lo) {
        return a.lo < b.lo ? -1 : 1;
    }
    return 0;
}

Int128::UInt128 Int128::shl1(UInt128 x) {
    x.hi = (x.hi << 1) | (x.lo >> 63);
    x.lo <<= 1;
    return x;
}

bool Int128::get_bit(const UInt128& x, int bit) {
    if (bit >= 64) {
        return ((x.hi >> (bit - 64)) & 1ULL) != 0;
    }
    return ((x.lo >> bit) & 1ULL) != 0;
}

void Int128::set_bit(UInt128& x, int bit) {
    if (bit >= 64) {
        x.hi |= (1ULL << (bit - 64));
    } else {
        x.lo |= (1ULL << bit);
    }
}

Int128::UInt128 Int128::twos_complement(UInt128 x) {
    x.hi = ~x.hi;
    x.lo = ~x.lo;
    ++x.lo;
    if (x.lo == 0) {
        ++x.hi;
    }
    return x;
}

Int128::UInt128 Int128::abs_bits(const Int128& x) {
    UInt128 bits{x.hi_, x.lo_};
    if (!x.is_negative()) {
        return bits;
    }
    return twos_complement(bits);
}

Int128::UInt128 Int128::mul_u(const UInt128& a, const UInt128& b) {
    const uint32_t av[4] = {
        static_cast<uint32_t>(a.lo & 0xFFFFFFFFu),
        static_cast<uint32_t>((a.lo >> 32) & 0xFFFFFFFFu),
        static_cast<uint32_t>(a.hi & 0xFFFFFFFFu),
        static_cast<uint32_t>((a.hi >> 32) & 0xFFFFFFFFu)
    };

    const uint32_t bv[4] = {
        static_cast<uint32_t>(b.lo & 0xFFFFFFFFu),
        static_cast<uint32_t>((b.lo >> 32) & 0xFFFFFFFFu),
        static_cast<uint32_t>(b.hi & 0xFFFFFFFFu),
        static_cast<uint32_t>((b.hi >> 32) & 0xFFFFFFFFu)
    };

    uint64_t tmp[8] = {};

    for (int i = 0; i < 4; ++i) {
        uint64_t carry = 0;
        for (int j = 0; j < 4; ++j) {
            const uint64_t cur = tmp[i + j] + static_cast<uint64_t>(av[i]) * bv[j] + carry;
            tmp[i + j] = cur & 0xFFFFFFFFu;
            carry = cur >> 32;
        }
        tmp[i + 4] += carry;
    }

    UInt128 result;
    result.lo = tmp[0] | (tmp[1] << 32);
    result.hi = tmp[2] | (tmp[3] << 32);
    return result;
}

std::pair<Int128::UInt128, Int128::UInt128> Int128::divmod_u(const UInt128& numerator, const UInt128& denominator) {
    UInt128 q{0, 0};
    UInt128 r{0, 0};

    for (int bit = 127; bit >= 0; --bit) {
        r = shl1(r);
        if (get_bit(numerator, bit)) {
            r.lo |= 1ULL;
        }

        if (cmp_u(r, denominator) >= 0) {
            r = sub_u(r, denominator);
            set_bit(q, bit);
        }
    }

    return {q, r};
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
    return lhs.hi_ == rhs.hi_ && lhs.lo_ == rhs.lo_;
}

bool operator!=(const Int128& lhs, const Int128& rhs) {
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& os, const Int128& value) {
    return os << value.str();
}

std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    expr.print(os);
    return os;
}

Const::Const(const Int128& value)
    : value_(value) {
}

Const::Const(int64_t value)
    : value_(value) {
}

Int128 Const::eval(const Variables&) const {
    return value_;
}

Expression* Const::clone() const {
    return new Const(*this);
}

void Const::print(std::ostream& os) const {
    os << value_;
}

Variable::Variable(std::string name)
    : name_(std::move(name)) {
}

Int128 Variable::eval(const Variables& vars) const {
    return vars.at(name_);
}

Expression* Variable::clone() const {
    return new Variable(*this);
}

void Variable::print(std::ostream& os) const {
    os << name_;
}

UnaryExpression::UnaryExpression(const Expression& expr)
    : expr_(expr.clone()) {
}

UnaryExpression::UnaryExpression(const UnaryExpression& other)
    : expr_(other.expr_->clone()) {
}

UnaryExpression& UnaryExpression::operator=(const UnaryExpression& other) {
    if (this != &other) {
        expr_.reset(other.expr_->clone());
    }
    return *this;
}

const Expression& UnaryExpression::expr() const {
    return *expr_;
}

BinaryExpression::BinaryExpression(const Expression& lhs, const Expression& rhs)
    : lhs_(lhs.clone()),
      rhs_(rhs.clone()) {
}

BinaryExpression::BinaryExpression(const BinaryExpression& other)
    : lhs_(other.lhs_->clone()),
      rhs_(other.rhs_->clone()) {
}

BinaryExpression& BinaryExpression::operator=(const BinaryExpression& other) {
    if (this != &other) {
        lhs_.reset(other.lhs_->clone());
        rhs_.reset(other.rhs_->clone());
    }
    return *this;
}

const Expression& BinaryExpression::lhs() const {
    return *lhs_;
}

const Expression& BinaryExpression::rhs() const {
    return *rhs_;
}

Negate::Negate(const Expression& expr)
    : UnaryExpression(expr) {
}

Int128 Negate::eval(const Variables& vars) const {
    return -expr().eval(vars);
}

Expression* Negate::clone() const {
    return new Negate(*this);
}

void Negate::print(std::ostream& os) const {
    os << "(-" << expr() << ")";
}

Add::Add(const Expression& lhs, const Expression& rhs)
    : BinaryExpression(lhs, rhs) {
}

Int128 Add::eval(const Variables& vars) const {
    return lhs().eval(vars) + rhs().eval(vars);
}

Expression* Add::clone() const {
    return new Add(*this);
}

void Add::print(std::ostream& os) const {
    os << "(" << lhs() << " + " << rhs() << ")";
}

Subtract::Subtract(const Expression& lhs, const Expression& rhs)
    : BinaryExpression(lhs, rhs) {
}

Int128 Subtract::eval(const Variables& vars) const {
    return lhs().eval(vars) - rhs().eval(vars);
}

Expression* Subtract::clone() const {
    return new Subtract(*this);
}

void Subtract::print(std::ostream& os) const {
    os << "(" << lhs() << " - " << rhs() << ")";
}

Multiply::Multiply(const Expression& lhs, const Expression& rhs)
    : BinaryExpression(lhs, rhs) {
}

Int128 Multiply::eval(const Variables& vars) const {
    return lhs().eval(vars) * rhs().eval(vars);
}

Expression* Multiply::clone() const {
    return new Multiply(*this);
}

void Multiply::print(std::ostream& os) const {
    os << "(" << lhs() << " * " << rhs() << ")";
}

Divide::Divide(const Expression& lhs, const Expression& rhs)
    : BinaryExpression(lhs, rhs) {
}

Int128 Divide::eval(const Variables& vars) const {
    return lhs().eval(vars) / rhs().eval(vars);
}

Expression* Divide::clone() const {
    return new Divide(*this);
}

void Divide::print(std::ostream& os) const {
    os << "(" << lhs() << " / " << rhs() << ")";
}

Negate operator-(const Expression& expr) {
    return Negate(expr);
}

Add operator+(const Expression& lhs, const Expression& rhs) {
    return Add(lhs, rhs);
}

Subtract operator-(const Expression& lhs, const Expression& rhs) {
    return Subtract(lhs, rhs);
}

Multiply operator*(const Expression& lhs, const Expression& rhs) {
    return Multiply(lhs, rhs);
}

Divide operator/(const Expression& lhs, const Expression& rhs) {
    return Divide(lhs, rhs);
}
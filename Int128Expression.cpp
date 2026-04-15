#include "Int128Expression.hpp"
#include <algorithm>

// Int128 Implementation
Int128::Int128() : value(0) {}
Int128::Int128(int64_t v) : value(v) {}
Int128::Int128(__int128_t v) : value(v) {}

Int128::Int128(std::string_view s) {
    value = 0;
    bool neg = false;
    size_t i = 0;
    if (!s.empty() && s[0] == '-') { neg = true; i = 1; }
    for (; i < s.size(); ++i) value = value * 10 + (s[i] - '0');
    if (neg) value = -value;
}

Int128::operator int64_t() const { return static_cast<int64_t>(value); }
Int128::operator double() const { return static_cast<double>(value); }

std::string Int128::str() const {
    if (value == 0) return "0";
    std::string s;
    __int128_t temp = value < 0 ? -value : value;
    while (temp > 0) { s += (char)('0' + (temp % 10)); temp /= 10; }
    if (value < 0) s += '-';
    std::reverse(s.begin(), s.end());
    return s;
}

Int128 Int128::operator-() const { return Int128(-value); }
Int128& Int128::operator+=(const Int128& o) { value += o.value; return *this; }
Int128& Int128::operator-=(const Int128& o) { value -= o.value; return *this; }
Int128& Int128::operator*=(const Int128& o) { value *= o.value; return *this; }
Int128& Int128::operator/=(const Int128& o) { value /= o.value; return *this; }

bool Int128::operator==(const Int128& o) const { return value == o.value; }
bool Int128::operator!=(const Int128& o) const { return value != o.value; }

Int128 operator+(Int128 a, const Int128& b) { return a += b; }
Int128 operator-(Int128 a, const Int128& b) { return a -= b; }
Int128 operator*(Int128 a, const Int128& b) { return a *= b; }
Int128 operator/(Int128 a, const Int128& b) { return a /= b; }

// Expression Implementation
std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    expr.print(os); return os;
}

Const::Const(Int128 v) : val(v) {}
Int128 Const::eval(const std::map<std::string, Int128>&) const { return val; }
Expression* Const::clone() const { return new Const(val); }
void Const::print(std::ostream& os) const { os << val; }

Variable::Variable(std::string n) : name(std::move(n)) {}
Int128 Variable::eval(const std::map<std::string, Int128>& vars) const { return vars.at(name); }
Expression* Variable::clone() const { return new Variable(name); }
void Variable::print(std::ostream& os) const { os << name; }

Negate::Negate(const Expression& e) : inner(e.clone()) {}
Int128 Negate::eval(const std::map<std::string, Int128>& v) const { return -inner->eval(v); }
Expression* Negate::clone() const { return new Negate(*inner); }
void Negate::print(std::ostream& os) const { os << "(-" << *inner << ")"; }

BinaryExpression::BinaryExpression(const Expression& l, const Expression& r) 
    : left(l.clone()), right(r.clone()) {}

Int128 Add::eval(const std::map<std::string, Int128>& v) const { return left->eval(v) + right->eval(v); }
Expression* Add::clone() const { return new Add(*left, *right); }
void Add::print(std::ostream& os) const { os << "(" << *left << " + " << *right << ")"; }

Int128 Subtract::eval(const std::map<std::string, Int128>& v) const { return left->eval(v) - right->eval(v); }
Expression* Subtract::clone() const { return new Subtract(*left, *right); }
void Subtract::print(std::ostream& os) const { os << "(" << *left << " - " << *right << ")"; }

Int128 Multiply::eval(const std::map<std::string, Int128>& v) const { return left->eval(v) * right->eval(v); }
Expression* Multiply::clone() const { return new Multiply(*left, *right); }
void Multiply::print(std::ostream& os) const { os << "(" << *left << " * " << *right << ")"; }

Int128 Divide::eval(const std::map<std::string, Int128>& v) const { return left->eval(v) / right->eval(v); }
Expression* Divide::clone() const { return new Divide(*left, *right); }
void Divide::print(std::ostream& os) const { os << "(" << *left << " / " << *right << ")"; }

Add operator+(const Expression& l, const Expression& r) { return Add(l, r); }
Subtract operator-(const Expression& l, const Expression& r) { return Subtract(l, r); }
Multiply operator*(const Expression& l, const Expression& r) { return Multiply(l, r); }
Divide operator/(const Expression& l, const Expression& r) { return Divide(l, r); }

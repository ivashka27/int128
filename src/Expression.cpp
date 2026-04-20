#include "Expression.hpp"

std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    expr.print(os);
    return os;
}

Const::Const(Int128 v) : val(v) {}
Int128 Const::eval(const std::map<std::string, Int128>&) const { return val; }
Expression* Const::clone() const { return new Const(*this); }
void Const::print(std::ostream& os) const { os << val; }

Variable::Variable(std::string n) : name(std::move(n)) {}
Int128 Variable::eval(const std::map<std::string, Int128>& vars) const { return vars.at(name); }
Expression* Variable::clone() const { return new Variable(*this); }
void Variable::print(std::ostream& os) const { os << name; }

UnaryExpression::UnaryExpression(const Expression& expr) : operand(expr.clone()) {}
UnaryExpression::~UnaryExpression() { delete operand; }
UnaryExpression::UnaryExpression(const UnaryExpression& other) : operand(other.operand->clone()) {}
UnaryExpression::UnaryExpression(UnaryExpression&& other) noexcept : operand(other.operand) { other.operand = nullptr; }
UnaryExpression& UnaryExpression::operator=(const UnaryExpression& other) {
    if (this != &other) { delete operand; operand = other.operand->clone(); }
    return *this;
}
UnaryExpression& UnaryExpression::operator=(UnaryExpression&& other) noexcept {
    if (this != &other) { delete operand; operand = other.operand; other.operand = nullptr; }
    return *this;
}

Negate::Negate(const Expression& expr) : UnaryExpression(expr) {}
Int128 Negate::eval(const std::map<std::string, Int128>& vars) const { return -operand->eval(vars); }
Expression* Negate::clone() const { return new Negate(*this); }
void Negate::print(std::ostream& os) const { os << "(-"; operand->print(os); os << ")"; }

BinaryExpression::BinaryExpression(const Expression& l, const Expression& r) : left(l.clone()), right(r.clone()) {}
BinaryExpression::~BinaryExpression() { delete left; delete right; }
BinaryExpression::BinaryExpression(const BinaryExpression& other) : left(other.left->clone()), right(other.right->clone()) {}
BinaryExpression::BinaryExpression(BinaryExpression&& other) noexcept : left(other.left), right(other.right) {
    other.left = nullptr; other.right = nullptr;
}
BinaryExpression& BinaryExpression::operator=(const BinaryExpression& other) {
    if (this != &other) {
        delete left; delete right;
        left = other.left->clone();
        right = other.right->clone();
    }
    return *this;
}
BinaryExpression& BinaryExpression::operator=(BinaryExpression&& other) noexcept {
    if (this != &other) {
        delete left; delete right;
        left = other.left; right = other.right;
        other.left = nullptr; other.right = nullptr;
    }
    return *this;
}

Add::Add(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
Int128 Add::eval(const std::map<std::string, Int128>& vars) const { return left->eval(vars) + right->eval(vars); }
Expression* Add::clone() const { return new Add(*this); }
void Add::print(std::ostream& os) const { os << "("; left->print(os); os << " + "; right->print(os); os << ")"; }

Subtract::Subtract(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
Int128 Subtract::eval(const std::map<std::string, Int128>& vars) const { return left->eval(vars) - right->eval(vars); }
Expression* Subtract::clone() const { return new Subtract(*this); }
void Subtract::print(std::ostream& os) const { os << "("; left->print(os); os << " - "; right->print(os); os << ")"; }

Multiply::Multiply(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
Int128 Multiply::eval(const std::map<std::string, Int128>& vars) const { return left->eval(vars) * right->eval(vars); }
Expression* Multiply::clone() const { return new Multiply(*this); }
void Multiply::print(std::ostream& os) const { os << "("; left->print(os); os << " * "; right->print(os); os << ")"; }

Divide::Divide(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
Int128 Divide::eval(const std::map<std::string, Int128>& vars) const { return left->eval(vars) / right->eval(vars); }
Expression* Divide::clone() const { return new Divide(*this); }
void Divide::print(std::ostream& os) const { os << "("; left->print(os); os << " / "; right->print(os); os << ")"; }

Negate operator-(const Expression& expr) { return Negate(expr); }
Add operator+(const Expression& l, const Expression& r) { return Add(l, r); }
Subtract operator-(const Expression& l, const Expression& r) { return Subtract(l, r); }
Multiply operator*(const Expression& l, const Expression& r) { return Multiply(l, r); }
Divide operator/(const Expression& l, const Expression& r) { return Divide(l, r); }
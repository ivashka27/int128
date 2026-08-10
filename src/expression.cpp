#include "expression.hpp"

#include <utility>

std::ostream & operator<<(std::ostream & os, const Expression & expression) {
    expression.print(os);
    return os;
}

Const::Const(const Int128 & value) : value_(value) {}

Const::Const(int64_t value) : value_(value) {}

Int128 Const::eval(const Variables &) const {
    return value_;
}

Expression * Const::clone() const {
    return new Const(*this);
}

void Const::print(std::ostream & os) const {
    os << value_;
}

Variable::Variable(std::string name) : name_(std::move(name)) {}

Int128 Variable::eval(const Variables & values) const {
    auto it = values.find(name_);
    if (it == values.end()) {
        return Int128();
    }
    return it->second;
}

Expression * Variable::clone() const {
    return new Variable(*this);
}

void Variable::print(std::ostream & os) const {
    os << name_;
}

UnaryExpression::UnaryExpression(const Expression & operand)
    : operand_(operand.clone()) {}

UnaryExpression::UnaryExpression(const UnaryExpression & other)
    : operand_(other.operand_->clone()) {}

UnaryExpression & UnaryExpression::operator=(const UnaryExpression & other) {
    if (this != &other) {
        operand_.reset(other.operand_->clone());
    }
    return *this;
}

const Expression & UnaryExpression::operand() const {
    return *operand_;
}

BinaryExpression::BinaryExpression(const Expression & lhs, const Expression & rhs)
    : lhs_(lhs.clone()), rhs_(rhs.clone()) {}

BinaryExpression::BinaryExpression(const BinaryExpression & other)
    : lhs_(other.lhs_->clone()), rhs_(other.rhs_->clone()) {}

BinaryExpression & BinaryExpression::operator=(const BinaryExpression & other) {
    if (this != &other) {
        lhs_.reset(other.lhs_->clone());
        rhs_.reset(other.rhs_->clone());
    }
    return *this;
}

const Expression & BinaryExpression::lhs() const {
    return *lhs_;
}

const Expression & BinaryExpression::rhs() const {
    return *rhs_;
}

Negate::Negate(const Expression & operand) : UnaryExpression(operand) {}

Int128 Negate::eval(const Variables & values) const {
    return -operand().eval(values);
}

Expression * Negate::clone() const {
    return new Negate(*this);
}

void Negate::print(std::ostream & os) const {
    os << "(-" << operand() << ")";
}

Add::Add(const Expression & lhs, const Expression & rhs) : BinaryExpression(lhs, rhs) {}

Int128 Add::eval(const Variables & values) const {
    return lhs().eval(values) + rhs().eval(values);
}

Expression * Add::clone() const {
    return new Add(*this);
}

void Add::print(std::ostream & os) const {
    os << "(" << lhs() << " + " << rhs() << ")";
}

Subtract::Subtract(const Expression & lhs, const Expression & rhs) : BinaryExpression(lhs, rhs) {}

Int128 Subtract::eval(const Variables & values) const {
    return lhs().eval(values) - rhs().eval(values);
}

Expression * Subtract::clone() const {
    return new Subtract(*this);
}

void Subtract::print(std::ostream & os) const {
    os << "(" << lhs() << " - " << rhs() << ")";
}

Multiply::Multiply(const Expression & lhs, const Expression & rhs) : BinaryExpression(lhs, rhs) {}

Int128 Multiply::eval(const Variables & values) const {
    return lhs().eval(values) * rhs().eval(values);
}

Expression * Multiply::clone() const {
    return new Multiply(*this);
}

void Multiply::print(std::ostream & os) const {
    os << "(" << lhs() << " * " << rhs() << ")";
}

Divide::Divide(const Expression & lhs, const Expression & rhs) : BinaryExpression(lhs, rhs) {}

Int128 Divide::eval(const Variables & values) const {
    return lhs().eval(values) / rhs().eval(values);
}

Expression * Divide::clone() const {
    return new Divide(*this);
}

void Divide::print(std::ostream & os) const {
    os << "(" << lhs() << " / " << rhs() << ")";
}

Negate operator-(const Expression & expression) {
    return Negate(expression);
}

Add operator+(const Expression & lhs, const Expression & rhs) {
    return Add(lhs, rhs);
}

Subtract operator-(const Expression & lhs, const Expression & rhs) {
    return Subtract(lhs, rhs);
}

Multiply operator*(const Expression & lhs, const Expression & rhs) {
    return Multiply(lhs, rhs);
}

Divide operator/(const Expression & lhs, const Expression & rhs) {
    return Divide(lhs, rhs);
}

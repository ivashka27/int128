#include "expression.hpp"
#include <iostream>

// Реализация оператора вывода
std::ostream& operator<<(std::ostream& out, const Expression& expr) {
    return expr.print(out);
}

// ============= Const =============
Const::Const(const Int128& val) : value(val) {}
Const::Const(int64_t val) : value(Int128(val)) {}

Int128 Const::eval(const std::unordered_map<std::string, Int128>& /*vars*/) const {
    return value;
}

Expression* Const::clone() const {
    return new Const(value);
}

std::ostream& Const::print(std::ostream& out) const {
    return out << value.str();
}

// ============= Variable =============
Variable::Variable(const std::string& name) : name(name) {}

Int128 Variable::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return vars.at(name);
}

Expression* Variable::clone() const {
    return new Variable(name);
}

std::ostream& Variable::print(std::ostream& out) const {
    return out << name;
}

// ============= Negate =============
Negate::Negate(const Expression& expr) : expr(expr.clone()) {}

Negate::Negate(const Negate& other) : expr(other.expr->clone()) {}

Negate& Negate::operator=(const Negate& other) {
    if (this != &other) {
        expr.reset(other.expr->clone());
    }
    return *this;
}

Int128 Negate::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return -expr->eval(vars);
}

Expression* Negate::clone() const {
    return new Negate(*this);
}

std::ostream& Negate::print(std::ostream& out) const {
    return out << "(-" << *expr << ")";
}

// ============= Add =============
Add::Add(const Expression& left, const Expression& right) 
    : left(left.clone()), right(right.clone()) {}

Add::Add(const Add& other) 
    : left(other.left->clone()), right(other.right->clone()) {}

Add& Add::operator=(const Add& other) {
    if (this != &other) {
        left.reset(other.left->clone());
        right.reset(other.right->clone());
    }
    return *this;
}

Int128 Add::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left->eval(vars) + right->eval(vars);
}

Expression* Add::clone() const {
    return new Add(*this);
}

std::ostream& Add::print(std::ostream& out) const {
    return out << "(" << *left << " + " << *right << ")";
}

// ============= Subtract =============
Subtract::Subtract(const Expression& left, const Expression& right)
    : left(left.clone()), right(right.clone()) {}

Subtract::Subtract(const Subtract& other)
    : left(other.left->clone()), right(other.right->clone()) {}

Subtract& Subtract::operator=(const Subtract& other) {
    if (this != &other) {
        left.reset(other.left->clone());
        right.reset(other.right->clone());
    }
    return *this;
}

Int128 Subtract::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left->eval(vars) - right->eval(vars);
}

Expression* Subtract::clone() const {
    return new Subtract(*this);
}

std::ostream& Subtract::print(std::ostream& out) const {
    return out << "(" << *left << " - " << *right << ")";
}

// ============= Multiply =============
Multiply::Multiply(const Expression& left, const Expression& right)
    : left(left.clone()), right(right.clone()) {}

Multiply::Multiply(const Multiply& other)
    : left(other.left->clone()), right(other.right->clone()) {}

Multiply& Multiply::operator=(const Multiply& other) {
    if (this != &other) {
        left.reset(other.left->clone());
        right.reset(other.right->clone());
    }
    return *this;
}

Int128 Multiply::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left->eval(vars) * right->eval(vars);
}

Expression* Multiply::clone() const {
    return new Multiply(*this);
}

std::ostream& Multiply::print(std::ostream& out) const {
    return out << "(" << *left << " * " << *right << ")";
}

// ============= Divide =============
Divide::Divide(const Expression& left, const Expression& right)
    : left(left.clone()), right(right.clone()) {}

Divide::Divide(const Divide& other)
    : left(other.left->clone()), right(other.right->clone()) {}

Divide& Divide::operator=(const Divide& other) {
    if (this != &other) {
        left.reset(other.left->clone());
        right.reset(other.right->clone());
    }
    return *this;
}

Int128 Divide::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left->eval(vars) / right->eval(vars);
}

Expression* Divide::clone() const {
    return new Divide(*this);
}

std::ostream& Divide::print(std::ostream& out) const {
    return out << "(" << *left << " / " << *right << ")";
}

// ============= Операторы =============
Negate operator-(const Expression& expr) {
    return Negate(expr);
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
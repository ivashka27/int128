#include "../include/Expression.hpp"
#include <stdexcept>

// Const
Const::Const(const Int128& val) : value(val) {}
Int128 Const::eval(const std::map<std::string, Int128>&) const {
    return value;
}
Expression* Const::clone() const {
    return new Const(value);
}

// Variable
Variable::Variable(std::string name) : name(std::move(name)) {}
Int128 Variable::eval(const std::map<std::string, Int128>& vars) const {
    auto it = vars.find(name);
    if (it != vars.end()) return it->second;
    return Int128(0); // если переменная не найдена, возвращаем 0
}
Expression* Variable::clone() const {
    return new Variable(name);
}

// Negate
Negate::Negate(const Expression& expr) : operand(expr.clone()) {}
Negate::~Negate() { delete operand; }
Int128 Negate::eval(const std::map<std::string, Int128>& vars) const {
    return -operand->eval(vars);
}
Expression* Negate::clone() const {
    return new Negate(*operand);
}

// Add
Add::Add(const Expression& l, const Expression& r) : left(l.clone()), right(r.clone()) {}
Add::~Add() { delete left; delete right; }
Int128 Add::eval(const std::map<std::string, Int128>& vars) const {
    return left->eval(vars) + right->eval(vars);
}
Expression* Add::clone() const {
    return new Add(*left, *right);
}

// Subtract
Subtract::Subtract(const Expression& l, const Expression& r) : left(l.clone()), right(r.clone()) {}
Subtract::~Subtract() { delete left; delete right; }
Int128 Subtract::eval(const std::map<std::string, Int128>& vars) const {
    return left->eval(vars) - right->eval(vars);
}
Expression* Subtract::clone() const {
    return new Subtract(*left, *right);
}

// Multiply
Multiply::Multiply(const Expression& l, const Expression& r) : left(l.clone()), right(r.clone()) {}
Multiply::~Multiply() { delete left; delete right; }
Int128 Multiply::eval(const std::map<std::string, Int128>& vars) const {
    return left->eval(vars) * right->eval(vars);
}
Expression* Multiply::clone() const {
    return new Multiply(*left, *right);
}

// Divide
Divide::Divide(const Expression& l, const Expression& r) : left(l.clone()), right(r.clone()) {}
Divide::~Divide() { delete left; delete right; }
Int128 Divide::eval(const std::map<std::string, Int128>& vars) const {
    return left->eval(vars) / right->eval(vars);
}
Expression* Divide::clone() const {
    return new Divide(*left, *right);
}

// Операторы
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
Negate operator-(const Expression& expr) {
    return Negate(expr);
}

// =Вывод выражения
std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    os << "Expression";
    return os;
}
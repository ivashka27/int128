#include "expression.h"
#include <stdexcept>
#include <iostream>

Const::Const(Int128 value) : value_(value) {}

Int128 Const::eval(const std::unordered_map<std::string, Int128>&) const {
    return value_;
}

Expression* Const::clone() const {
    return new Const(value_);
}

void Const::print(std::ostream& os) const {
    os << value_;
}

Variable::Variable(std::string_view name) : name_(name) {}

Int128 Variable::eval(const std::unordered_map<std::string, Int128>& vars) const {
    auto it = vars.find(name_);
    if (it == vars.end()) {
        throw std::out_of_range("Unknown variable: " + name_);
    }
    return it->second;
}

Expression* Variable::clone() const {
    return new Variable(name_);
}

void Variable::print(std::ostream& os) const {
    os << name_;
}

Negate::Negate(Expression* expr) : expr_(expr) {}

Negate::~Negate() {
    delete expr_;
}

Int128 Negate::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return -expr_->eval(vars);
}

Expression* Negate::clone() const {
    return new Negate(expr_->clone());
}

void Negate::print(std::ostream& os) const {
    os << "(-";
    expr_->print(os);
    os << ")";
}

BinaryOp::BinaryOp(Expression* left, Expression* right) 
    : left_(left), right_(right) {}

BinaryOp::~BinaryOp() {
    delete left_;
    delete right_;
}

Add::Add(Expression* left, Expression* right) 
    : BinaryOp(left, right) {}

Int128 Add::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) + right_->eval(vars);
}

Expression* Add::clone() const {
    return new Add(left_->clone(), right_->clone());
}

void Add::print(std::ostream& os) const {
    os << "(";
    left_->print(os);
    os << " + ";
    right_->print(os);
    os << ")";
}

Subtract::Subtract(Expression* left, Expression* right) 
    : BinaryOp(left, right) {}

Int128 Subtract::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) - right_->eval(vars);
}

Expression* Subtract::clone() const {
    return new Subtract(left_->clone(), right_->clone());
}

void Subtract::print(std::ostream& os) const {
    os << "(";
    left_->print(os);
    os << " - ";
    right_->print(os);
    os << ")";
}

Multiply::Multiply(Expression* left, Expression* right) 
    : BinaryOp(left, right) {}

Int128 Multiply::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) * right_->eval(vars);
}

Expression* Multiply::clone() const {
    return new Multiply(left_->clone(), right_->clone());
}

void Multiply::print(std::ostream& os) const {
    os << "(";
    left_->print(os);
    os << " * ";
    right_->print(os);
    os << ")";
}

Divide::Divide(Expression* left, Expression* right) 
    : BinaryOp(left, right) {}

Int128 Divide::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) / right_->eval(vars);
}

Expression* Divide::clone() const {
    return new Divide(left_->clone(), right_->clone());
}

void Divide::print(std::ostream& os) const {
    os << "(";
    left_->print(os);
    os << " / ";
    right_->print(os);
    os << ")";
}

Expression* make_add(Expression* lhs, Expression* rhs) {
    return new Add(lhs, rhs);
}

Expression* make_subtract(Expression* lhs, Expression* rhs) {
    return new Subtract(lhs, rhs);
}

Expression* make_multiply(Expression* lhs, Expression* rhs) {
    return new Multiply(lhs, rhs);
}

Expression* make_divide(Expression* lhs, Expression* rhs) {
    return new Divide(lhs, rhs);
}

Expression* make_negate(Expression* expr) {
    return new Negate(expr);
}

std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    expr.print(os);
    return os;
}
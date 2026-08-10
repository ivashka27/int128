#include "Expression.hpp"

Expression::~Expression() {}

Const::Const(Int128 value) : value_(value) {}
Const::~Const() {}
Int128 Const::eval(const std::map<std::string, Int128>&) const {
    return value_;
}
Expression* Const::clone() const {
    return new Const(*this);
}
void Const::print(std::ostream& os) const {
    os << value_;
}

Variable::Variable(const std::string& name) : name_(name) {}
Variable::~Variable() {}
Int128 Variable::eval(const std::map<std::string, Int128>& vars) const {
    std::map<std::string, Int128>::const_iterator it = vars.find(name_);
    if (it != vars.end())
        return it->second;
    return Int128(0);
}
Expression* Variable::clone() const {
    return new Variable(*this);
}
void Variable::print(std::ostream& os) const {
    os << name_;
}

Negate::Negate(const Expression& expr) {
    expr_ = expr.clone();
}
Negate::~Negate() {
    delete expr_;
}
Int128 Negate::eval(const std::map<std::string, Int128>& vars) const {
    return - expr_->eval(vars);
}
Expression* Negate::clone() const {
    return new Negate(*this);
}
void Negate::print(std::ostream& os) const {
    os << "-(" << *expr_ << ")";
}

Add::Add(const Expression& left, const Expression& right) {
    left_ = left.clone();
    right_ = right.clone();
}
Add::~Add() {
    delete left_;
    delete right_;
}
Int128 Add::eval(const std::map<std::string, Int128>& vars) const {
    return left_->eval(vars) + right_->eval(vars);
}
Expression* Add::clone() const {
    return new Add(*this);
}
void Add::print(std::ostream& os) const {
    os << "(" << *left_ << " + " << *right_ << ")";
}

Subtract::Subtract(const Expression& left, const Expression& right) {
    left_ = left.clone();
    right_ = right.clone();
}
Subtract::~Subtract() {
    delete left_;
    delete right_;
}
Int128 Subtract::eval(const std::map<std::string, Int128>& vars) const {
    return left_->eval(vars) - right_->eval(vars);
}
Expression* Subtract::clone() const {
    return new Subtract(*this);
}
void Subtract::print(std::ostream& os) const {
    os << "(" << *left_ << " - " << *right_ << ")";
}

Multiply::Multiply(const Expression& left, const Expression& right) {
    left_ = left.clone();
    right_ = right.clone();
}
Multiply::~Multiply() {
    delete left_;
    delete right_;
}
Int128 Multiply::eval(const std::map<std::string, Int128>& vars) const {
    return left_->eval(vars) * right_->eval(vars);
}
Expression* Multiply::clone() const {
    return new Multiply(*this);
}
void Multiply::print(std::ostream& os) const {
    os << "(" << *left_ << " * " << *right_ << ")";
}

Divide::Divide(const Expression& left, const Expression& right) {
    left_ = left.clone();
    right_ = right.clone();
}
Divide::~Divide() {
    delete left_;
    delete right_;
}
Int128 Divide::eval(const std::map<std::string, Int128>& vars) const {
    return left_->eval(vars) / right_->eval(vars);
}
Expression* Divide::clone() const {
    return new Divide(*this);
}
void Divide::print(std::ostream& os) const {
    os << "(" << *left_ << " / " << *right_ << ")";
}

Negate operator-(const Expression& e) {
    return Negate(e);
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

std::ostream& operator<<(std::ostream& os, const Expression& e) {
    e.print(os);
    return os;
}
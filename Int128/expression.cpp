#include "expression.hpp"

Const::Const(const Int128& value) : value_(value) {}

Int128 Const::eval(const std::unordered_map<std::string, Int128>&) const {
    return value_;
}

Expression* Const::clone() const {
    return new Const(value_);
}

Variable::Variable(std::string name) : name_(std::move(name)) {}

Int128 Variable::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return vars.at(name_);
}

Expression* Variable::clone() const {
    return new Variable(name_);
}

Negate::Negate(const Expression& expr) {
    expr_ = expr.clone();
}

Int128 Negate::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return -expr_->eval(vars);
}

Expression* Negate::clone() const {
    return new Negate(*expr_);
}

Binary::Binary(const Expression& left, const Expression& right) {
    left_ = left.clone();
    right_ = right.clone();
}

Add::Add(const Expression& left, const Expression& right) : Binary(left, right) {}

Int128 Add::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) + right_->eval(vars);
}

Expression* Add::clone() const {
    return new Add(*left_, *right_);
}

Subtract::Subtract(const Expression& left, const Expression& right) : Binary(left, right) {}

Int128 Subtract::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) - right_->eval(vars);
}

Expression* Subtract::clone() const {
    return new Subtract(*left_, *right_);
}

Multiply::Multiply(const Expression& left, const Expression& right) : Binary(left, right) {}

Int128 Multiply::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) * right_->eval(vars);
}

Expression* Multiply::clone() const {
    return new Multiply(*left_, *right_);
}

Divide::Divide(const Expression& left, const Expression& right) : Binary(left, right) {}

Int128 Divide::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return left_->eval(vars) / right_->eval(vars);
}

Expression* Divide::clone() const {
    return new Divide(*left_, *right_);
}

Expression* operator+(const Expression& a, const Expression& b) {
    return new Add(a, b);
}

Expression* operator-(const Expression& a, const Expression& b) {
    return new Subtract(a, b);
}

Expression* operator*(const Expression& a, const Expression& b) {
    return new Multiply(a, b);
}

Expression* operator/(const Expression& a, const Expression& b) {
    return new Divide(a, b);
}

std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    os << expr.eval({});
    return os;
}
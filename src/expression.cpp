#include "expression.hpp"

#include <ostream>
#include <utility>

Const::Const(Int128 value) : value_(value) {
}

Const::Const(int64_t value) : value_(value) {
}

Int128 Const::eval(const Scope&) const {
    return value_;
}

Const* Const::clone() const {
    return new Const(*this);
}

std::string Const::str() const {
    return value_.str();
}

Variable::Variable(std::string name) : name_(std::move(name)) {
}

Int128 Variable::eval(const Scope& vars) const {
    const auto it = vars.find(name_);
    if (it == vars.end()) {
        return Int128();
    }
    return it->second;
}

Variable* Variable::clone() const {
    return new Variable(*this);
}

std::string Variable::str() const {
    return name_;
}

UnaryExpression::UnaryExpression(const Expression& expr) : operand_(expr.clone()) {
}

UnaryExpression::UnaryExpression(const UnaryExpression& other) : operand_(other.operand_->clone()) {
}

UnaryExpression& UnaryExpression::operator=(const UnaryExpression& other) {
    if (this != &other) {
        operand_.reset(other.operand_->clone());
    }
    return *this;
}

const Expression& UnaryExpression::operand() const {
    return *operand_;
}

BinaryExpression::BinaryExpression(const Expression& lhs, const Expression& rhs)
    : lhs_(lhs.clone()), rhs_(rhs.clone()) {
}

BinaryExpression::BinaryExpression(const BinaryExpression& other)
    : lhs_(other.lhs_->clone()), rhs_(other.rhs_->clone()) {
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

Negate::Negate(const Expression& expr) : UnaryExpression(expr) {
}

Int128 Negate::eval(const Scope& vars) const {
    return -operand().eval(vars);
}

Negate* Negate::clone() const {
    return new Negate(*this);
}

std::string Negate::str() const {
    return "(-" + operand().str() + ")";
}

Add::Add(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {
}

Int128 Add::eval(const Scope& vars) const {
    return lhs().eval(vars) + rhs().eval(vars);
}

Add* Add::clone() const {
    return new Add(*this);
}

std::string Add::str() const {
    return "(" + lhs().str() + " + " + rhs().str() + ")";
}

Subtract::Subtract(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {
}

Int128 Subtract::eval(const Scope& vars) const {
    return lhs().eval(vars) - rhs().eval(vars);
}

Subtract* Subtract::clone() const {
    return new Subtract(*this);
}

std::string Subtract::str() const {
    return "(" + lhs().str() + " - " + rhs().str() + ")";
}

Multiply::Multiply(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {
}

Int128 Multiply::eval(const Scope& vars) const {
    return lhs().eval(vars) * rhs().eval(vars);
}

Multiply* Multiply::clone() const {
    return new Multiply(*this);
}

std::string Multiply::str() const {
    return "(" + lhs().str() + " * " + rhs().str() + ")";
}

Divide::Divide(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {
}

Int128 Divide::eval(const Scope& vars) const {
    return lhs().eval(vars) / rhs().eval(vars);
}

Divide* Divide::clone() const {
    return new Divide(*this);
}

std::string Divide::str() const {
    return "(" + lhs().str() + " / " + rhs().str() + ")";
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

std::ostream& operator<<(std::ostream& out, const Expression& expr) {
    out << expr.str();
    return out;
}

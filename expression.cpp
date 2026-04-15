#include "expression.h"

#include <ostream>
#include <utility>

Int128 Expression::eval(const std::map<std::string, Int128>& values) const {
    Variables converted(values.begin(), values.end());
    return eval(converted);
}

Const::Const(const Int128& value) : value_(value) {
}

Const::Const(int64_t value) : value_(value) {
}

Int128 Const::eval(const Variables& values) const {
    (void)values;
    return value_;
}

Expression* Const::clone() const {
    return new Const(*this);
}

std::string Const::str() const {
    return value_.str();
}

Variable::Variable(std::string_view name) : name_(name) {
}

Int128 Variable::eval(const Variables& values) const {
    const auto it = values.find(name_);
    if (it == values.end()) {
        // Если переменная не задана, возвращаем 0
        // отдельно обрабатывать ошибки не нужно
        return Int128();
    }

    return it->second;
}

Expression* Variable::clone() const {
    return new Variable(*this);
}

std::string Variable::str() const {
    return name_;
}

UnaryExpression::UnaryExpression(const Expression& operand)
    : operand_(operand.clone()) {
}

UnaryExpression::UnaryExpression(const UnaryExpression& other)
    : operand_(other.operand_->clone()) {
}

UnaryExpression& UnaryExpression::operator=(const UnaryExpression& other) {
    if (this == &other) {
        return *this;
    }

    // Копируем через clone, чтобы у каждого объекта было своё поддерево выражения
    operand_.reset(other.operand_->clone());
    return *this;
}

const Expression& UnaryExpression::operand() const {
    return *operand_;
}

BinaryExpression::BinaryExpression(const Expression& left, const Expression& right)
    : left_(left.clone()), right_(right.clone()) {
}

BinaryExpression::BinaryExpression(const BinaryExpression& other)
    : left_(other.left_->clone()), right_(other.right_->clone()) {
}

BinaryExpression& BinaryExpression::operator=(const BinaryExpression& other) {
    if (this == &other) {
        return *this;
    }

    left_.reset(other.left_->clone());
    right_.reset(other.right_->clone());
    return *this;
}

const Expression& BinaryExpression::left() const {
    return *left_;
}

const Expression& BinaryExpression::right() const {
    return *right_;
}

Negate::Negate(const Expression& operand)
    : UnaryExpression(operand) {
}

Int128 Negate::eval(const Variables& values) const {
    return -operand().eval(values);
}

Expression* Negate::clone() const {
    return new Negate(*this);
}

std::string Negate::str() const {
    return "(-" + operand().str() + ")";
}

Add::Add(const Expression& left, const Expression& right)
    : BinaryExpression(left, right) {
}

Int128 Add::eval(const Variables& values) const {
    return left().eval(values) + right().eval(values);
}

Expression* Add::clone() const {
    return new Add(*this);
}

std::string Add::str() const {
    return "(" + left().str() + " + " + right().str() + ")";
}

Subtract::Subtract(const Expression& left, const Expression& right)
    : BinaryExpression(left, right) {
}

Int128 Subtract::eval(const Variables& values) const {
    return left().eval(values) - right().eval(values);
}

Expression* Subtract::clone() const {
    return new Subtract(*this);
}

std::string Subtract::str() const {
    return "(" + left().str() + " - " + right().str() + ")";
}

Multiply::Multiply(const Expression& left, const Expression& right)
    : BinaryExpression(left, right) {
}

Int128 Multiply::eval(const Variables& values) const {
    return left().eval(values) * right().eval(values);
}

Expression* Multiply::clone() const {
    return new Multiply(*this);
}

std::string Multiply::str() const {
    return "(" + left().str() + " * " + right().str() + ")";
}

Divide::Divide(const Expression& left, const Expression& right)
    : BinaryExpression(left, right) {
}

Int128 Divide::eval(const Variables& values) const {
    return left().eval(values) / right().eval(values);
}

Expression* Divide::clone() const {
    return new Divide(*this);
}

std::string Divide::str() const {
    return "(" + left().str() + " / " + right().str() + ")";
}

Negate operator-(const Expression& value) {
    return Negate(value);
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

std::ostream& operator<<(std::ostream& out, const Expression& expression) {
    return out << expression.str();
}

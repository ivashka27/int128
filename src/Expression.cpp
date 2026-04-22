#include "Expression.hpp"

std::ostream& operator<<(std::ostream& out, const Expression& expr) {
    expr.print(out);
    return out;
}

Const::Const(Int128 v) : value_(v) {}

Int128 Const::eval(const std::map<std::string, Int128>&) const {
    return value_;
}

Expression* Const::clone() const {
    return new Const(*this);
}

void Const::print(std::ostream& out) const {
    out << value_;
}

Variable::Variable(std::string id) : id_(std::move(id)) {}

Int128 Variable::eval(const std::map<std::string, Int128>& context) const {
    return context.at(id_);
}

Expression* Variable::clone() const {
    return new Variable(*this);
}

void Variable::print(std::ostream& out) const {
    out << id_;
}

UnaryExpression::UnaryExpression(const Expression& expr) : child_(expr.clone()) {}

UnaryExpression::~UnaryExpression() {
    delete child_;
}

UnaryExpression::UnaryExpression(const UnaryExpression& other) : child_(other.child_->clone()) {}

UnaryExpression::UnaryExpression(UnaryExpression&& other) noexcept : child_(other.child_) {
    other.child_ = nullptr;
}

UnaryExpression& UnaryExpression::operator=(const UnaryExpression& other) {
    if (this != &other) {
        delete child_;
        child_ = other.child_->clone();
    }
    return *this;
}

UnaryExpression& UnaryExpression::operator=(UnaryExpression&& other) noexcept {
    if (this != &other) {
        delete child_;
        child_ = other.child_;
        other.child_ = nullptr;
    }
    return *this;
}

Negate::Negate(const Expression& expr) : UnaryExpression(expr) {}

Int128 Negate::eval(const std::map<std::string, Int128>& context) const {
    return -child_->eval(context);
}

Expression* Negate::clone() const {
    return new Negate(*this);
}

void Negate::print(std::ostream& out) const {
    out << "(-";
    child_->print(out);
    out << ")";
}

BinaryExpression::BinaryExpression(const Expression& left, const Expression& right) 
    : lhs_(left.clone()), rhs_(right.clone()) {}

BinaryExpression::~BinaryExpression() {
    delete lhs_;
    delete rhs_;
}

BinaryExpression::BinaryExpression(const BinaryExpression& other) 
    : lhs_(other.lhs_->clone()), rhs_(other.rhs_->clone()) {}

BinaryExpression::BinaryExpression(BinaryExpression&& other) noexcept 
    : lhs_(other.lhs_), rhs_(other.rhs_) {
    other.lhs_ = nullptr;
    other.rhs_ = nullptr;
}

BinaryExpression& BinaryExpression::operator=(const BinaryExpression& other) {
    if (this != &other) {
        delete lhs_;
        delete rhs_;
        lhs_ = other.lhs_->clone();
        rhs_ = other.rhs_->clone();
    }
    return *this;
}

BinaryExpression& BinaryExpression::operator=(BinaryExpression&& other) noexcept {
    if (this != &other) {
        delete lhs_;
        delete rhs_;
        lhs_ = other.lhs_;
        rhs_ = other.rhs_;
        other.lhs_ = nullptr;
        other.rhs_ = nullptr;
    }
    return *this;
}

Add::Add(const Expression& left, const Expression& right) : BinaryExpression(left, right) {}

Int128 Add::eval(const std::map<std::string, Int128>& context) const {
    return lhs_->eval(context) + rhs_->eval(context);
}

Expression* Add::clone() const {
    return new Add(*this);
}

void Add::print(std::ostream& out) const {
    out << "(";
    lhs_->print(out);
    out << " + ";
    rhs_->print(out);
    out << ")";
}

Subtract::Subtract(const Expression& left, const Expression& right) : BinaryExpression(left, right) {}

Int128 Subtract::eval(const std::map<std::string, Int128>& context) const {
    return lhs_->eval(context) - rhs_->eval(context);
}

Expression* Subtract::clone() const {
    return new Subtract(*this);
}

void Subtract::print(std::ostream& out) const {
    out << "(";
    lhs_->print(out);
    out << " - ";
    rhs_->print(out);
    out << ")";
}

Multiply::Multiply(const Expression& left, const Expression& right) : BinaryExpression(left, right) {}

Int128 Multiply::eval(const std::map<std::string, Int128>& context) const {
    return lhs_->eval(context) * rhs_->eval(context);
}

Expression* Multiply::clone() const {
    return new Multiply(*this);
}

void Multiply::print(std::ostream& out) const {
    out << "(";
    lhs_->print(out);
    out << " * ";
    rhs_->print(out);
    out << ")";
}

Divide::Divide(const Expression& left, const Expression& right) : BinaryExpression(left, right) {}

Int128 Divide::eval(const std::map<std::string, Int128>& context) const {
    return lhs_->eval(context) / rhs_->eval(context);
}

Expression* Divide::clone() const {
    return new Divide(*this);
}

void Divide::print(std::ostream& out) const {
    out << "(";
    lhs_->print(out);
    out << " / ";
    rhs_->print(out);
    out << ")";
}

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
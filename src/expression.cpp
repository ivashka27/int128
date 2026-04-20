#include "expression.h"

#include <ostream>

std::ostream& operator<<(std::ostream& os, const Expression& e) {
  e.print(os);
  return os;
}

Const::Const(const Int128& v) : value_(v) {}
Const::Const(int64_t v) : value_(Int128(v)) {}

Int128 Const::eval(const Vars&) const {
  return value_;
}

std::unique_ptr<Expression> Const::clone() const {
  return std::make_unique<Const>(value_);
}

void Const::print(std::ostream& os) const {
  os << value_;
}

Variable::Variable(std::string name) : name_(std::move(name)) {}

Int128 Variable::eval(const Vars& vars) const {
  return vars.at(name_);
}

std::unique_ptr<Expression> Variable::clone() const {
  return std::make_unique<Variable>(name_);
}

void Variable::print(std::ostream& os) const {
  os << name_;
}

Negate::Negate(const Expression& expr) : expr_(expr.clone()) {}

Int128 Negate::eval(const Vars& vars) const {
  return -expr_->eval(vars);
}

std::unique_ptr<Expression> Negate::clone() const {
  return std::make_unique<Negate>(*expr_);
}

void Negate::print(std::ostream& os) const {
  os << "(-";
  expr_->print(os);
  os << ")";
}

Add::Add(const Expression& lhs, const Expression& rhs)
    : lhs_(lhs.clone()), rhs_(rhs.clone()) {}

Int128 Add::eval(const Vars& vars) const {
  return lhs_->eval(vars) + rhs_->eval(vars);
}

std::unique_ptr<Expression> Add::clone() const {
  return std::make_unique<Add>(*lhs_, *rhs_);
}

void Add::print(std::ostream& os) const {
  os << "(";
  lhs_->print(os);
  os << "+";
  rhs_->print(os);
  os << ")";
}

Subtract::Subtract(const Expression& lhs, const Expression& rhs)
    : lhs_(lhs.clone()), rhs_(rhs.clone()) {}

Int128 Subtract::eval(const Vars& vars) const {
  return lhs_->eval(vars) - rhs_->eval(vars);
}

std::unique_ptr<Expression> Subtract::clone() const {
  return std::make_unique<Subtract>(*lhs_, *rhs_);
}

void Subtract::print(std::ostream& os) const {
  os << "(";
  lhs_->print(os);
  os << "-";
  rhs_->print(os);
  os << ")";
}

Multiply::Multiply(const Expression& lhs, const Expression& rhs)
    : lhs_(lhs.clone()), rhs_(rhs.clone()) {}

Int128 Multiply::eval(const Vars& vars) const {
  return lhs_->eval(vars) * rhs_->eval(vars);
}

std::unique_ptr<Expression> Multiply::clone() const {
  return std::make_unique<Multiply>(*lhs_, *rhs_);
}

void Multiply::print(std::ostream& os) const {
  os << "(";
  lhs_->print(os);
  os << "*";
  rhs_->print(os);
  os << ")";
}

Divide::Divide(const Expression& lhs, const Expression& rhs)
    : lhs_(lhs.clone()), rhs_(rhs.clone()) {}

Int128 Divide::eval(const Vars& vars) const {
  return lhs_->eval(vars) / rhs_->eval(vars);
}

std::unique_ptr<Expression> Divide::clone() const {
  return std::make_unique<Divide>(*lhs_, *rhs_);
}

void Divide::print(std::ostream& os) const {
  os << "(";
  lhs_->print(os);
  os << "/";
  rhs_->print(os);
  os << ")";
}

Negate operator-(const Expression& a) {
  return Negate(a);
}

Add operator+(const Expression& a, const Expression& b) {
  return Add(a, b);
}

Subtract operator-(const Expression& a, const Expression& b) {
  return Subtract(a, b);
}

Multiply operator*(const Expression& a, const Expression& b) {
  return Multiply(a, b);
}

Divide operator/(const Expression& a, const Expression& b) {
  return Divide(a, b);
}

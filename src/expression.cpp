#include "expression.hpp"

std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    expr.print(os);
    return os;
}

Const::Const(Int128 v) : value_(v) {}
Int128 Const::eval(const std::map<std::string, Int128>&) const { return value_; }
std::unique_ptr<Expression> Const::clone() const { return std::make_unique<Const>(value_); }
void Const::print(std::ostream& os) const { os << value_; }

Variable::Variable(std::string name) : name_(std::move(name)) {}
Int128 Variable::eval(const std::map<std::string, Int128>& vars) const { return vars.at(name_); }
std::unique_ptr<Expression> Variable::clone() const { return std::make_unique<Variable>(name_); }
void Variable::print(std::ostream& os) const { os << name_; }

Negate::Negate(const Expression& e) : expr_(e.clone()) {}
Int128 Negate::eval(const std::map<std::string, Int128>& vars) const { return -expr_->eval(vars); }
std::unique_ptr<Expression> Negate::clone() const { return std::make_unique<Negate>(*expr_); }
void Negate::print(std::ostream& os) const { os << "-("; expr_->print(os); os << ")"; }


#define BINARY_OP_IMPL(ClassName, OpSymbol) \
ClassName::ClassName(const Expression& lhs, const Expression& rhs) : lhs_(lhs.clone()), rhs_(rhs.clone()) {} \
Int128 ClassName::eval(const std::map<std::string, Int128>& vars) const { return lhs_->eval(vars) OpSymbol rhs_->eval(vars); } \
std::unique_ptr<Expression> ClassName::clone() const { return std::make_unique<ClassName>(*lhs_, *rhs_); } \
void ClassName::print(std::ostream& os) const { os << "("; lhs_->print(os); os << " " #OpSymbol " "; rhs_->print(os); os << ")"; }

BINARY_OP_IMPL(Add, +)
BINARY_OP_IMPL(Subtract, -)
BINARY_OP_IMPL(Multiply, *)
BINARY_OP_IMPL(Divide, /)


Add operator+(const Expression& lhs, const Expression& rhs) { return Add(lhs, rhs); }
Subtract operator-(const Expression& lhs, const Expression& rhs) { return Subtract(lhs, rhs); }
Multiply operator*(const Expression& lhs, const Expression& rhs) { return Multiply(lhs, rhs); }
Divide operator/(const Expression& lhs, const Expression& rhs) { return Divide(lhs, rhs); }
Negate operator-(const Expression& e) { return Negate(e); }
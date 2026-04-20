#include "../include/Expr.hpp"
#include <stdexcept>

ConstExpr::ConstExpr(const BigInt128& val) : value_(val) {}

BigInt128 ConstExpr::evaluate(const std::map<std::string, BigInt128>&) const {
    return value_;
}

ExprBase* ConstExpr::duplicate() const {
    return new ConstExpr(value_);
}

VarExpr::VarExpr(std::string name) : var_name_(std::move(name)) {}

BigInt128 VarExpr::evaluate(const std::map<std::string, BigInt128>& vars) const {
    auto it = vars.find(var_name_);
    if (it != vars.end()) return it->second;
    return BigInt128(0);
}

ExprBase* VarExpr::duplicate() const {
    return new VarExpr(var_name_);
}

NegExpr::NegExpr(const ExprBase& expr) : operand_(expr.duplicate()) {}

NegExpr::~NegExpr() { delete operand_; }

BigInt128 NegExpr::evaluate(const std::map<std::string, BigInt128>& vars) const {
    return -operand_->evaluate(vars);
}

ExprBase* NegExpr::duplicate() const {
    return new NegExpr(*operand_);
}

AddExpr::AddExpr(const ExprBase& lhs, const ExprBase& rhs) 
    : left_(lhs.duplicate()), right_(rhs.duplicate()) {}

AddExpr::~AddExpr() { delete left_; delete right_; }

BigInt128 AddExpr::evaluate(const std::map<std::string, BigInt128>& vars) const {
    return left_->evaluate(vars) + right_->evaluate(vars);
}

ExprBase* AddExpr::duplicate() const {
    return new AddExpr(*left_, *right_);
}

SubExpr::SubExpr(const ExprBase& lhs, const ExprBase& rhs) 
    : left_(lhs.duplicate()), right_(rhs.duplicate()) {}

SubExpr::~SubExpr() { delete left_; delete right_; }

BigInt128 SubExpr::evaluate(const std::map<std::string, BigInt128>& vars) const {
    return left_->evaluate(vars) - right_->evaluate(vars);
}

ExprBase* SubExpr::duplicate() const {
    return new SubExpr(*left_, *right_);
}

MulExpr::MulExpr(const ExprBase& lhs, const ExprBase& rhs) 
    : left_(lhs.duplicate()), right_(rhs.duplicate()) {}

MulExpr::~MulExpr() { delete left_; delete right_; }

BigInt128 MulExpr::evaluate(const std::map<std::string, BigInt128>& vars) const {
    return left_->evaluate(vars) * right_->evaluate(vars);
}

ExprBase* MulExpr::duplicate() const {
    return new MulExpr(*left_, *right_);
}

DivExpr::DivExpr(const ExprBase& lhs, const ExprBase& rhs) 
    : left_(lhs.duplicate()), right_(rhs.duplicate()) {}

DivExpr::~DivExpr() { delete left_; delete right_; }

BigInt128 DivExpr::evaluate(const std::map<std::string, BigInt128>& vars) const {
    return left_->evaluate(vars) / right_->evaluate(vars);
}

ExprBase* DivExpr::duplicate() const {
    return new DivExpr(*left_, *right_);
}

AddExpr operator+(const ExprBase& lhs, const ExprBase& rhs) {
    return AddExpr(lhs, rhs);
}

SubExpr operator-(const ExprBase& lhs, const ExprBase& rhs) {
    return SubExpr(lhs, rhs);
}

MulExpr operator*(const ExprBase& lhs, const ExprBase& rhs) {
    return MulExpr(lhs, rhs);
}

DivExpr operator/(const ExprBase& lhs, const ExprBase& rhs) {
    return DivExpr(lhs, rhs);
}

NegExpr operator-(const ExprBase& expr) {
    return NegExpr(expr);
}

std::ostream& operator<<(std::ostream& os, const ExprBase&) {
    os << "<Expr>";
    return os;
}

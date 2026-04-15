#include "expression.hpp"

Const::Const(Int128 v) : value(v) {}

Int128 Const::eval(const std::unordered_map<std::string, Int128>&) const {
    return value;
}

ExprPtr Const::clone() const {
    return std::make_unique<Const>(value);
}

std::string Const::str() const {
    return value.str();
}

Variable::Variable(std::string n) : name(std::move(n)) {}

Int128 Variable::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return vars.at(name);
}

ExprPtr Variable::clone() const {
    return std::make_unique<Variable>(name);
}

std::string Variable::str() const {
    return name;
}

Binary::Binary(ExprPtr a, ExprPtr b)
    : l(std::move(a)), r(std::move(b)) {}

Int128 Add::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return l->eval(vars) + r->eval(vars);
}

ExprPtr Add::clone() const {
    return std::make_unique<Add>(l->clone(), r->clone());
}

std::string Add::str() const {
    return "(" + l->str() + "+" + r->str() + ")";
}

Int128 Subtract::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return l->eval(vars) - r->eval(vars);
}

ExprPtr Subtract::clone() const {
    return std::make_unique<Subtract>(l->clone(), r->clone());
}

std::string Subtract::str() const {
    return "(" + l->str() + "-" + r->str() + ")";
}

Int128 Multiply::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return l->eval(vars) * r->eval(vars);
}

ExprPtr Multiply::clone() const {
    return std::make_unique<Multiply>(l->clone(), r->clone());
}

std::string Multiply::str() const {
    return "(" + l->str() + "*" + r->str() + ")";
}

Int128 Divide::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return l->eval(vars) / r->eval(vars);
}

ExprPtr Divide::clone() const {
    return std::make_unique<Divide>(l->clone(), r->clone());
}

std::string Divide::str() const {
    return "(" + l->str() + "/" + r->str() + ")";
}

Negate::Negate(ExprPtr ex) : e(std::move(ex)) {}

Int128 Negate::eval(const std::unordered_map<std::string, Int128>& vars) const {
    return -e->eval(vars);
}

ExprPtr Negate::clone() const {
    return std::make_unique<Negate>(e->clone());
}

std::string Negate::str() const {
    return "(-" + e->str() + ")";
}

ExprPtr operator+(ExprPtr a, ExprPtr b) {
    return std::make_unique<Add>(std::move(a), std::move(b));
}

ExprPtr operator-(ExprPtr a, ExprPtr b) {
    return std::make_unique<Subtract>(std::move(a), std::move(b));
}

ExprPtr operator*(ExprPtr a, ExprPtr b) {
    return std::make_unique<Multiply>(std::move(a), std::move(b));
}

ExprPtr operator/(ExprPtr a, ExprPtr b) {
    return std::make_unique<Divide>(std::move(a), std::move(b));
}

ExprPtr ConstExpr(Int128 v) {
    return std::make_unique<Const>(v);
}

ExprPtr VarExpr(const std::string& name) {
    return std::make_unique<Variable>(name);
}

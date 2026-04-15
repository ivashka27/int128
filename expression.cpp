#include "expression.hpp"

Const::Const(Int128 v) : value(v) {}
Int128 Const::eval(const std::unordered_map<std::string, Int128> &) const {
  return value;
}
Expression *Const::clone() const { return new Const(*this); }
std::string Const::to_string() const { return value.str(); }

Variable::Variable(const std::string &n) : name(n) {}
Int128
Variable::eval(const std::unordered_map<std::string, Int128> &vars) const {
  return vars.at(name);
}
Expression *Variable::clone() const { return new Variable(*this); }
std::string Variable::to_string() const { return name; }

Negate::Negate(const Expression &e) : expr(e.clone()) {}
Negate::Negate(const Negate &other) : expr(other.expr->clone()) {}
Negate &Negate::operator=(const Negate &other) {
  if (this != &other) {
    Expression *new_e = other.expr->clone();
    delete expr;
    expr = new_e;
  }
  return *this;
}
Negate::~Negate() { delete expr; }
Int128 Negate::eval(const std::unordered_map<std::string, Int128> &vars) const {
  return -expr->eval(vars);
}
Expression *Negate::clone() const { return new Negate(*this); }
std::string Negate::to_string() const { return "-(" + expr->to_string() + ")"; }

Add::Add(const Expression &l, const Expression &r)
    : left(l.clone()), right(r.clone()) {}
Add::Add(const Add &other)
    : left(other.left->clone()), right(other.right->clone()) {}
Add &Add::operator=(const Add &other) {
  if (this != &other) {
    Expression *new_l = other.left->clone();
    Expression *new_r = other.right->clone();
    delete left;
    delete right;
    left = new_l;
    right = new_r;
  }
  return *this;
}
Add::~Add() {
  delete left;
  delete right;
}
Int128 Add::eval(const std::unordered_map<std::string, Int128> &vars) const {
  return left->eval(vars) + right->eval(vars);
}
Expression *Add::clone() const { return new Add(*this); }
std::string Add::to_string() const {
  return "(" + left->to_string() + " + " + right->to_string() + ")";
}

Subtract::Subtract(const Expression &l, const Expression &r)
    : left(l.clone()), right(r.clone()) {}
Subtract::Subtract(const Subtract &other)
    : left(other.left->clone()), right(other.right->clone()) {}
Subtract &Subtract::operator=(const Subtract &other) {
  if (this != &other) {
    Expression *new_l = other.left->clone();
    Expression *new_r = other.right->clone();
    delete left;
    delete right;
    left = new_l;
    right = new_r;
  }
  return *this;
}
Subtract::~Subtract() {
  delete left;
  delete right;
}
Int128
Subtract::eval(const std::unordered_map<std::string, Int128> &vars) const {
  return left->eval(vars) - right->eval(vars);
}
Expression *Subtract::clone() const { return new Subtract(*this); }
std::string Subtract::to_string() const {
  return "(" + left->to_string() + " - " + right->to_string() + ")";
}

Multiply::Multiply(const Expression &l, const Expression &r)
    : left(l.clone()), right(r.clone()) {}
Multiply::Multiply(const Multiply &other)
    : left(other.left->clone()), right(other.right->clone()) {}
Multiply &Multiply::operator=(const Multiply &other) {
  if (this != &other) {
    Expression *new_l = other.left->clone();
    Expression *new_r = other.right->clone();
    delete left;
    delete right;
    left = new_l;
    right = new_r;
  }
  return *this;
}
Multiply::~Multiply() {
  delete left;
  delete right;
}
Int128
Multiply::eval(const std::unordered_map<std::string, Int128> &vars) const {
  return left->eval(vars) * right->eval(vars);
}
Expression *Multiply::clone() const { return new Multiply(*this); }
std::string Multiply::to_string() const {
  return "(" + left->to_string() + " * " + right->to_string() + ")";
}

Divide::Divide(const Expression &l, const Expression &r)
    : left(l.clone()), right(r.clone()) {}
Divide::Divide(const Divide &other)
    : left(other.left->clone()), right(other.right->clone()) {}
Divide &Divide::operator=(const Divide &other) {
  if (this != &other) {
    Expression *new_l = other.left->clone();
    Expression *new_r = other.right->clone();
    delete left;
    delete right;
    left = new_l;
    right = new_r;
  }
  return *this;
}
Divide::~Divide() {
  delete left;
  delete right;
}
Int128 Divide::eval(const std::unordered_map<std::string, Int128> &vars) const {
  return left->eval(vars) / right->eval(vars);
}
Expression *Divide::clone() const { return new Divide(*this); }
std::string Divide::to_string() const {
  return "(" + left->to_string() + " / " + right->to_string() + ")";
}

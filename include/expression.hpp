#pragma once
#include "int128.hpp"
#include <map>
#include <string>

class Expression {
public:
    virtual ~Expression() = default;

    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;

    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Expression& e) {
    e.print(os);
    return os;
}
class Const : public Expression {
    Int128 val;
public:
    Const(Int128 v) : val(v) {}
    Int128 eval(const std::map<std::string, Int128>&) const override { return val; }
    Expression* clone() const override { return new Const(val); }
    void print(std::ostream& os) const override { os << val; }
};

class Variable : public Expression {
    std::string name;
public:
    Variable(std::string n) : name(n) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override { return vars.at(name); }
    Expression* clone() const override { return new Variable(name); }
    void print(std::ostream& os) const override { os << name; }
};

class BinaryOp : public Expression {
protected:
    Expression* left, * right;
public:
    BinaryOp(const Expression& l, const Expression& r) : left(l.clone()), right(r.clone()) {}
    ~BinaryOp() { delete left; delete right; }
};

class Add : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& v) const override { return left->eval(v) + right->eval(v); }
    Expression* clone() const override { return new Add(*left, *right); }
    void print(std::ostream& os) const override { os << "(" << *left << " + " << *right << ")"; }
};

class Multiply : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& v) const override { return left->eval(v) * right->eval(v); }
    Expression* clone() const override { return new Multiply(*left, *right); }
    void print(std::ostream& os) const override { os << "(" << *left << " * " << *right << ")"; }
};

class Negate : public Expression {
    Expression* child;
public:
    Negate(const Expression& e) : child(e.clone()) {}
    ~Negate() { delete child; }
    Int128 eval(const std::map<std::string, Int128>& v) const override { return -child->eval(v); }
    Expression* clone() const override { return new Negate(*child); }
    void print(std::ostream& os) const override { os << "-(" << *child << ")"; }
};

class Subtract : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& v) const override { return left->eval(v) - right->eval(v); }
    Expression* clone() const override { return new Subtract(*left, *right); }
    void print(std::ostream& os) const override { os << "(" << *left << " - " << *right << ")"; }
};

class Divide : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& v) const override { return left->eval(v) / right->eval(v); }
    Expression* clone() const override { return new Divide(*left, *right); }
    void print(std::ostream& os) const override { os << "(" << *left << " / " << *right << ")"; }
};

inline Subtract operator-(const Expression& l, const Expression& r) { return Subtract(l, r); }
inline Divide operator/(const Expression& l, const Expression& r) { return Divide(l, r); }
inline Negate operator-(const Expression& e) { return Negate(e); }
inline Add operator+(const Expression& l, const Expression& r) { return Add(l, r); }
inline Multiply operator*(const Expression& l, const Expression& r) { return Multiply(l, r); }
#ifndef EXPRESSION_H
#define EXPRESSION_H

#include "int128.h"
#include <string>
#include <map>
#include <memory>
#include <iostream>
#include <utility> // Добавили для std::move

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    
    friend std::ostream& operator<<(std::ostream& os, const Expression& expr) {
        return os << "Expression";
    }
};

class Const : public Expression {
    Int128 value;
public:
    Const(Int128 val) : value(val) {}
    Const(int64_t val) : value(val) {}

    Int128 eval(const std::map<std::string, Int128>&) const override {
        return value;
    }

    Expression* clone() const override {
        return new Const(value);
    }
};

class Variable : public Expression {
    std::string name;
public:
    Variable(std::string n) : name(std::move(n)) {}

    Int128 eval(const std::map<std::string, Int128>& vars) const override {
        return vars.at(name);
    }

    Expression* clone() const override {
        return new Variable(name);
    }
};

class Negate : public Expression {
    std::unique_ptr<Expression> child;
public:
    Negate(const Expression& expr) : child(expr.clone()) {}
    Negate(std::unique_ptr<Expression> e) : child(std::move(e)) {}

    Int128 eval(const std::map<std::string, Int128>& vars) const override {
        return -child->eval(vars);
    }

    Expression* clone() const override {
        // ИСПРАВЛЕНО: Явно создаем unique_ptr из результата clone()
        return new Negate(std::unique_ptr<Expression>(child->clone()));
    }
};

class BinaryOp : public Expression {
protected:
    std::unique_ptr<Expression> left, right;
public:
    BinaryOp(const Expression& l, const Expression& r) 
        : left(l.clone()), right(r.clone()) {}
};

class Add : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& vars) const override {
        return left->eval(vars) + right->eval(vars);
    }
    Expression* clone() const override { return new Add(*left, *right); }
};

class Subtract : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& vars) const override {
        return left->eval(vars) - right->eval(vars);
    }
    Expression* clone() const override { return new Subtract(*left, *right); }
};

class Multiply : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& vars) const override {
        return left->eval(vars) * right->eval(vars);
    }
    Expression* clone() const override { return new Multiply(*left, *right); }
};

class Divide : public BinaryOp {
public:
    using BinaryOp::BinaryOp;
    Int128 eval(const std::map<std::string, Int128>& vars) const override {
        return left->eval(vars) / right->eval(vars);
    }
    Expression* clone() const override { return new Divide(*left, *right); }
};

inline Add operator+(const Expression& l, const Expression& r) { return Add(l, r); }
inline Subtract operator-(const Expression& l, const Expression& r) { return Subtract(l, r); }
inline Multiply operator*(const Expression& l, const Expression& r) { return Multiply(l, r); }
inline Divide operator/(const Expression& l, const Expression& r) { return Divide(l, r); }
inline Negate operator-(const Expression& e) { return Negate(e); }

#endif

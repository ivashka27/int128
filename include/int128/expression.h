#pragma once

#include "int128.h"

#include <map>
#include <memory>
#include <ostream>
#include <string>
#include <utility>

using Arguments = std::map<std::string, Int128>;

struct Expression {
    virtual Int128 eval(Arguments const& values = {}) const = 0;
    virtual Expression* clone() const = 0;
    virtual std::string str() const = 0;
    virtual ~Expression() = default;

    friend std::ostream& operator<<(std::ostream& out, const Expression& expression);
};

inline std::ostream& operator<<(std::ostream& out, const Expression& expression) {
    out << expression.str();
    return out;
}

struct Const : Expression {
    const Int128 cnst;

    explicit Const(Int128 value)
        : cnst(value) {
    }

    Int128 eval(Arguments const& = {}) const override {
        return cnst;
    }

    Expression* clone() const override {
        return new Const(cnst);
    }

    std::string str() const override {
        return cnst.str();
    }
};

struct Variable : Expression {
    const std::string name;

    explicit Variable(std::string value)
        : name(std::move(value)) {
    }

    Int128 eval(Arguments const& values = {}) const override {
        return values.at(name);
    }

    Expression* clone() const override {
        return new Variable(name);
    }

    std::string str() const override {
        return name;
    }
};

struct BinaryOperation : Expression {
    const std::shared_ptr<Expression> a;
    const std::shared_ptr<Expression> b;
    const char operation;

    BinaryOperation(const Expression& x, const Expression& y, char op)
        : a(x.clone())
        , b(y.clone())
        , operation(op) {
    }

    BinaryOperation(const std::shared_ptr<Expression>& x,
                    const std::shared_ptr<Expression>& y,
                    char op)
        : a(x)
        , b(y)
        , operation(op) {
    }

    std::string str() const override {
        return "(" + a->str() + " " + std::string(1, operation) + " " + b->str() + ")";
    }
};

struct Negate : Expression {
    const std::shared_ptr<Expression> a;

    explicit Negate(const Expression& x)
        : a(x.clone()) {
    }

    explicit Negate(const std::shared_ptr<Expression>& expr)
        : a(expr) {
    }

    Int128 eval(Arguments const& values = {}) const override {
        return -a->eval(values);
    }

    Expression* clone() const override {
        return new Negate(a);
    }

    std::string str() const override {
        return "(-" + a->str() + ")";
    }
};

struct Add : BinaryOperation {
    Add(const Expression& x, const Expression& y)
        : BinaryOperation(x, y, '+') {
    }

    Add(const std::shared_ptr<Expression>& x,
        const std::shared_ptr<Expression>& y)
        : BinaryOperation(x, y, '+') {
    }

    Int128 eval(Arguments const& values = {}) const override {
        return a->eval(values) + b->eval(values);
    }

    Expression* clone() const override {
        return new Add(a, b);
    }
};

struct Subtract : BinaryOperation {
    Subtract(const Expression& x, const Expression& y)
        : BinaryOperation(x, y, '-') {
    }

    Subtract(const std::shared_ptr<Expression>& x,
             const std::shared_ptr<Expression>& y)
        : BinaryOperation(x, y, '-') {
    }

    Int128 eval(Arguments const& values = {}) const override {
        return a->eval(values) - b->eval(values);
    }

    Expression* clone() const override {
        return new Subtract(a, b);
    }
};

struct Multiply : BinaryOperation {
    Multiply(const Expression& x, const Expression& y)
        : BinaryOperation(x, y, '*') {
    }

    Multiply(const std::shared_ptr<Expression>& x,
             const std::shared_ptr<Expression>& y)
        : BinaryOperation(x, y, '*') {
    }

    Int128 eval(Arguments const& values = {}) const override {
        return a->eval(values) * b->eval(values);
    }

    Expression* clone() const override {
        return new Multiply(a, b);
    }
};

struct Divide : BinaryOperation {
    Divide(const Expression& x, const Expression& y)
        : BinaryOperation(x, y, '/') {
    }

    Divide(const std::shared_ptr<Expression>& x,
           const std::shared_ptr<Expression>& y)
        : BinaryOperation(x, y, '/') {
    }

    Int128 eval(Arguments const& values = {}) const override {
        return a->eval(values) / b->eval(values);
    }

    Expression* clone() const override {
        return new Divide(a, b);
    }
};

inline Add operator+(const Expression& a, const Expression& b) {
    return Add(a, b);
}

inline Subtract operator-(const Expression& a, const Expression& b) {
    return Subtract(a, b);
}

inline Multiply operator*(const Expression& a, const Expression& b) {
    return Multiply(a, b);
}

inline Divide operator/(const Expression& a, const Expression& b) {
    return Divide(a, b);
}

inline Negate operator-(const Expression& a) {
    return Negate(a);
}

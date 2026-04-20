#pragma once

#include "Int128.hpp"
#include <map>
#include <string>
#include <iostream>

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Expression& expr);

class Const : public Expression {
    Int128 val;
public:
    explicit Const(Int128 v);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Variable : public Expression {
    std::string name;
public:
    explicit Variable(std::string n);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class UnaryExpression : public Expression {
protected:
    Expression* operand;
public:
    explicit UnaryExpression(const Expression& expr);
    ~UnaryExpression() override;
    UnaryExpression(const UnaryExpression& other);
    UnaryExpression(UnaryExpression&& other) noexcept;
    UnaryExpression& operator=(const UnaryExpression& other);
    UnaryExpression& operator=(UnaryExpression&& other) noexcept;
};

class Negate : public UnaryExpression {
public:
    explicit Negate(const Expression& expr);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class BinaryExpression : public Expression {
protected:
    Expression* left;
    Expression* right;
public:
    BinaryExpression(const Expression& l, const Expression& r);
    ~BinaryExpression() override;
    BinaryExpression(const BinaryExpression& other);
    BinaryExpression(BinaryExpression&& other) noexcept;
    BinaryExpression& operator=(const BinaryExpression& other);
    BinaryExpression& operator=(BinaryExpression&& other) noexcept;
};

class Add : public BinaryExpression {
public:
    Add(const Expression& l, const Expression& r);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Subtract : public BinaryExpression {
public:
    Subtract(const Expression& l, const Expression& r);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Multiply : public BinaryExpression {
public:
    Multiply(const Expression& l, const Expression& r);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Divide : public BinaryExpression {
public:
    Divide(const Expression& l, const Expression& r);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

Negate operator-(const Expression& expr);
Add operator+(const Expression& l, const Expression& r);
Subtract operator-(const Expression& l, const Expression& r);
Multiply operator*(const Expression& l, const Expression& r);
Divide operator/(const Expression& l, const Expression& r);
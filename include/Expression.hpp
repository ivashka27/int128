#pragma once

#include "Int128.hpp"
#include <map>
#include <string>
#include <iostream>
#include <utility>

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& context) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& out) const = 0;
};

std::ostream& operator<<(std::ostream& out, const Expression& expr);

class Const : public Expression {
private:
    Int128 value_;
public:
    explicit Const(Int128 v);
    Int128 eval(const std::map<std::string, Int128>& context) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Variable : public Expression {
private:
    std::string id_;
public:
    explicit Variable(std::string id);
    Int128 eval(const std::map<std::string, Int128>& context) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class UnaryExpression : public Expression {
protected:
    Expression* child_;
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
    Int128 eval(const std::map<std::string, Int128>& context) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class BinaryExpression : public Expression {
protected:
    Expression* lhs_;
    Expression* rhs_;
public:
    BinaryExpression(const Expression& left, const Expression& right);
    ~BinaryExpression() override;
    BinaryExpression(const BinaryExpression& other);
    BinaryExpression(BinaryExpression&& other) noexcept;
    BinaryExpression& operator=(const BinaryExpression& other);
    BinaryExpression& operator=(BinaryExpression&& other) noexcept;
};

class Add : public BinaryExpression {
public:
    Add(const Expression& left, const Expression& right);
    Int128 eval(const std::map<std::string, Int128>& context) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Subtract : public BinaryExpression {
public:
    Subtract(const Expression& left, const Expression& right);
    Int128 eval(const std::map<std::string, Int128>& context) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Multiply : public BinaryExpression {
public:
    Multiply(const Expression& left, const Expression& right);
    Int128 eval(const std::map<std::string, Int128>& context) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Divide : public BinaryExpression {
public:
    Divide(const Expression& left, const Expression& right);
    Int128 eval(const std::map<std::string, Int128>& context) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

Negate operator-(const Expression& expr);
Add operator+(const Expression& left, const Expression& right);
Subtract operator-(const Expression& left, const Expression& right);
Multiply operator*(const Expression& left, const Expression& right);
Divide operator/(const Expression& left, const Expression& right);
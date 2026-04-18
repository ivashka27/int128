#pragma once

#include "int128.h"
#include <map>
#include <memory>
#include <string>

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Expression& expr);

class Const : public Expression {
    Int128 value;
public:
    explicit Const(Int128 v) : value(v) {}
    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Variable : public Expression {
    std::string name;
public:
    explicit Variable(std::string n) : name(std::move(n)) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Negate : public Expression {
    std::unique_ptr<Expression> expr;
public:
    explicit Negate(const Expression& e) : expr(e.clone()) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class BinaryExpression : public Expression {
protected:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    BinaryExpression(const Expression& l, const Expression& r) 
        : left(l.clone()), right(r.clone()) {}
};

class Add : public BinaryExpression {
public:
    Add(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Subtract : public BinaryExpression {
public:
    Subtract(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Multiply : public BinaryExpression {
public:
    Multiply(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Divide : public BinaryExpression {
public:
    Divide(const Expression& l, const Expression& r) : BinaryExpression(l, r) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

Add operator+(const Expression& lhs, const Expression& rhs);
Subtract operator-(const Expression& lhs, const Expression& rhs);
Multiply operator*(const Expression& lhs, const Expression& rhs);
Divide operator/(const Expression& lhs, const Expression& rhs);
Negate operator-(const Expression& e);
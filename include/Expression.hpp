#pragma once

#include "Int128.hpp"
#include <map>
#include <string>
#include <memory>
#include <ostream>

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
};

std::ostream& operator<<(std::ostream& os, const Expression& expr);

class Const : public Expression {
public:
    explicit Const(const Int128& val);
    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
private:
    Int128 value;
};

class Variable : public Expression {
public:
    explicit Variable(std::string name);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    std::string name;
};

class Negate : public Expression {
public:
    explicit Negate(const Expression& expr);
    ~Negate();
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    Expression* operand;
};

class Add : public Expression {
public:
    Add(const Expression& left, const Expression& right);
    ~Add();
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    Expression* left;
    Expression* right;
};

class Subtract : public Expression {
public:
    Subtract(const Expression& left, const Expression& right);
    ~Subtract();
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    Expression* left;
    Expression* right;
};

class Multiply : public Expression {
public:
    Multiply(const Expression& left, const Expression& right);
    ~Multiply();
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    Expression* left;
    Expression* right;
};

class Divide : public Expression {
public:
    Divide(const Expression& left, const Expression& right);
    ~Divide();
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    Expression* left;
    Expression* right;
};

Add operator+(const Expression& lhs, const Expression& rhs);
Subtract operator-(const Expression& lhs, const Expression& rhs);
Multiply operator*(const Expression& lhs, const Expression& rhs);
Divide operator/(const Expression& lhs, const Expression& rhs);
Negate operator-(const Expression& expr);
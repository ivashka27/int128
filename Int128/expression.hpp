#pragma once

#include "int128.hpp"
#include <string>
#include <unordered_map>
#include <ostream>

class Expression {
public:
    virtual ~Expression() = default;

    virtual Int128 eval(const std::unordered_map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
};

class Const : public Expression {
public:
    Const(const Int128& value);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;

private:
    Int128 value_;
};

class Variable : public Expression {
public:
    Variable(std::string name);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;

private:
    std::string name_;
};

class Negate : public Expression {
public:
    Negate(const Expression& expr);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;

private:
    Expression* expr_;
};

class Binary : public Expression {
public:
    Binary(const Expression& left, const Expression& right);

protected:
    Expression* left_;
    Expression* right_;
};

class Add : public Binary {
public:
    Add(const Expression& left, const Expression& right);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
};

class Subtract : public Binary {
public:
    Subtract(const Expression& left, const Expression& right);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
};

class Multiply : public Binary {
public:
    Multiply(const Expression& left, const Expression& right);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
};

class Divide : public Binary {
public:
    Divide(const Expression& left, const Expression& right);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
};

Expression* operator+(const Expression& a, const Expression& b);
Expression* operator-(const Expression& a, const Expression& b);
Expression* operator*(const Expression& a, const Expression& b);
Expression* operator/(const Expression& a, const Expression& b);

std::ostream& operator<<(std::ostream& os, const Expression& expr);
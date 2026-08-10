#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <iostream>
#include "int128.hpp"

class Expression {
public:
    virtual ~Expression() = default;

    virtual Int128 eval(const std::unordered_map<std::string, Int128>& vars) const = 0;
    virtual std::unique_ptr<Expression> clone() const = 0;

    virtual std::string str() const = 0;
};

using ExprPtr = std::unique_ptr<Expression>;

class Const : public Expression {
    Int128 value;

public:
    Const(Int128 v);

    Int128 eval(const std::unordered_map<std::string, Int128>&) const override;
    ExprPtr clone() const override;
    std::string str() const override;
};

class Variable : public Expression {
    std::string name;

public:
    Variable(std::string n);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    ExprPtr clone() const override;
    std::string str() const override;
};

class Binary : public Expression {
protected:
    ExprPtr l, r;

public:
    Binary(ExprPtr a, ExprPtr b);
};

class Add : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    ExprPtr clone() const override;
    std::string str() const override;
};

class Subtract : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    ExprPtr clone() const override;
    std::string str() const override;
};

class Multiply : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    ExprPtr clone() const override;
    std::string str() const override;
};

class Divide : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    ExprPtr clone() const override;
    std::string str() const override;
};

class Negate : public Expression {
    ExprPtr e;

public:
    explicit Negate(ExprPtr ex);

    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    ExprPtr clone() const override;
    std::string str() const override;
};

ExprPtr operator+(ExprPtr a, ExprPtr b);
ExprPtr operator-(ExprPtr a, ExprPtr b);
ExprPtr operator*(ExprPtr a, ExprPtr b);
ExprPtr operator/(ExprPtr a, ExprPtr b);

ExprPtr ConstExpr(Int128 v);
ExprPtr VarExpr(const std::string& name);

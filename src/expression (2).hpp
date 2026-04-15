#pragma once
#include "int128.hpp"
#include <memory>
#include <string>
#include <unordered_map>
#include <ostream>

using VarMap = std::unordered_map<std::string, Int128>;

class Expression
{
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const VarMap &vars) const = 0;
    virtual Expression *clone() const = 0;
    virtual void print(std::ostream &os) const = 0;
};

inline std::ostream &operator<<(std::ostream &os, const Expression &expr)
{
    expr.print(os);
    return os;
}

class Const : public Expression
{
public:
    explicit Const(Int128 value) : value_(value) {}

    Int128 eval(const VarMap &) const override { return value_; }
    Expression *clone() const override { return new Const(value_); }
    void print(std::ostream &os) const override { os << value_; }

private:
    Int128 value_;
};

class Variable : public Expression
{
public:
    explicit Variable(std::string name) : name_(std::move(name)) {}

    Int128 eval(const VarMap &vars) const override { return vars.at(name_); }
    Expression *clone() const override { return new Variable(name_); }
    void print(std::ostream &os) const override { os << name_; }

private:
    std::string name_;
};

class Negate : public Expression
{
public:
    explicit Negate(const Expression &expr) : expr_(expr.clone()) {}

    Int128 eval(const VarMap &vars) const override { return -expr_->eval(vars); }
    Expression *clone() const override { return new Negate(*expr_); }
    void print(std::ostream &os) const override { os << "(-" << *expr_ << ")"; }

private:
    std::unique_ptr<Expression> expr_;
};

class BinaryExpression : public Expression
{
public:
    BinaryExpression(const Expression &lhs, const Expression &rhs)
        : lhs_(lhs.clone()), rhs_(rhs.clone()) {}

protected:
    std::unique_ptr<Expression> lhs_, rhs_;
};

class Add : public BinaryExpression
{
public:
    using BinaryExpression::BinaryExpression;

    Int128 eval(const VarMap &vars) const override { return lhs_->eval(vars) + rhs_->eval(vars); }
    Expression *clone() const override { return new Add(*lhs_, *rhs_); }
    void print(std::ostream &os) const override { os << "(" << *lhs_ << " + " << *rhs_ << ")"; }
};

class Subtract : public BinaryExpression
{
public:
    using BinaryExpression::BinaryExpression;

    Int128 eval(const VarMap &vars) const override { return lhs_->eval(vars) - rhs_->eval(vars); }
    Expression *clone() const override { return new Subtract(*lhs_, *rhs_); }
    void print(std::ostream &os) const override { os << "(" << *lhs_ << " - " << *rhs_ << ")"; }
};

class Multiply : public BinaryExpression
{
public:
    using BinaryExpression::BinaryExpression;

    Int128 eval(const VarMap &vars) const override { return lhs_->eval(vars) * rhs_->eval(vars); }
    Expression *clone() const override { return new Multiply(*lhs_, *rhs_); }
    void print(std::ostream &os) const override { os << "(" << *lhs_ << " * " << *rhs_ << ")"; }
};

class Divide : public BinaryExpression
{
public:
    using BinaryExpression::BinaryExpression;

    Int128 eval(const VarMap &vars) const override { return lhs_->eval(vars) / rhs_->eval(vars); }
    Expression *clone() const override { return new Divide(*lhs_, *rhs_); }
    void print(std::ostream &os) const override { os << "(" << *lhs_ << " / " << *rhs_ << ")"; }
};

inline Add operator+(const Expression &lhs, const Expression &rhs) { return Add(lhs, rhs); }
inline Subtract operator-(const Expression &lhs, const Expression &rhs) { return Subtract(lhs, rhs); }
inline Multiply operator*(const Expression &lhs, const Expression &rhs) { return Multiply(lhs, rhs); }
inline Divide operator/(const Expression &lhs, const Expression &rhs) { return Divide(lhs, rhs); }
inline Negate operator-(const Expression &expr) { return Negate(expr); }

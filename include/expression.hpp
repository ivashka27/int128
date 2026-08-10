#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <iostream>

#include "int128.hpp"


class Expression {
    public:
    using Variables = std::unordered_map<std::string, Int128>;

    virtual ~Expression() = default;

    virtual Int128 eval(const Variables & values) const = 0;
    virtual Expression * clone() const = 0;
    virtual void print(std::ostream & os) const = 0;
};

std::ostream & operator<<(std::ostream & os, const Expression & expression);

class Const : public Expression {
    public:
    explicit Const(const Int128 & value);
    explicit Const(int64_t value);

    Int128 eval(const Variables & values) const override;
    Expression * clone() const override;
    void print(std::ostream & os) const override;

    private:
    Int128 value_;
};

class Variable : public Expression {
    public:
    explicit Variable(std::string name);

    Int128 eval(const Variables & values) const override;
    Expression * clone() const override;
    void print(std::ostream & os) const override;

    private:
    std::string name_;
};

class UnaryExpression : public Expression {
    public:
    explicit UnaryExpression(const Expression & operand);
    UnaryExpression(const UnaryExpression & other);
    UnaryExpression & operator=(const UnaryExpression & other);
    UnaryExpression(UnaryExpression && other) noexcept = default;
    UnaryExpression & operator=(UnaryExpression && other) noexcept = default;
    ~UnaryExpression() override = default;

    protected:
    const Expression & operand() const;

    private:
    std::unique_ptr<Expression> operand_;
};

class BinaryExpression : public Expression {
    public:
    BinaryExpression(const Expression & lhs, const Expression & rhs);
    BinaryExpression(const BinaryExpression & other);
    BinaryExpression & operator=(const BinaryExpression & other);
    BinaryExpression(BinaryExpression && other) noexcept = default;
    BinaryExpression & operator=(BinaryExpression && other) noexcept = default;
    ~BinaryExpression() override = default;

    protected:
    const Expression & lhs() const;
    const Expression & rhs() const;

    private:
    std::unique_ptr<Expression> lhs_;
    std::unique_ptr<Expression> rhs_;
};

class Negate : public UnaryExpression {
    public:
    explicit Negate(const Expression & operand);

    Int128 eval(const Variables & values) const override;
    Expression * clone() const override;
    void print(std::ostream & os) const override;
};

class Add : public BinaryExpression {
    public:
    Add(const Expression & lhs, const Expression & rhs);

    Int128 eval(const Variables & values) const override;
    Expression * clone() const override;
    void print(std::ostream & os) const override;
};

class Subtract : public BinaryExpression {
    public:
    Subtract(const Expression & lhs, const Expression & rhs);

    Int128 eval(const Variables & values) const override;
    Expression * clone() const override;
    void print(std::ostream & os) const override;
};

class Multiply : public BinaryExpression {
    public:
    Multiply(const Expression & lhs, const Expression & rhs);

    Int128 eval(const Variables & values) const override;
    Expression * clone() const override;
    void print(std::ostream & os) const override;
};

class Divide : public BinaryExpression {
    public:
    Divide(const Expression & lhs, const Expression & rhs);

    Int128 eval(const Variables & values) const override;
    Expression * clone() const override;
    void print(std::ostream & os) const override;
};

Negate operator-(const Expression & expression);
Add operator+(const Expression & lhs, const Expression & rhs);
Subtract operator-(const Expression & lhs, const Expression & rhs);
Multiply operator*(const Expression & lhs, const Expression & rhs);
Divide operator/(const Expression & lhs, const Expression & rhs);

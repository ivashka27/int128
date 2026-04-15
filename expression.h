#pragma once

#include "int128.h"

#include <cstdint>
#include <iosfwd>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

class Expression {
public:
    using Variables = std::unordered_map<std::string, Int128>;

    virtual ~Expression() = default;

    virtual Int128 eval(const Variables& values) const = 0;
    Int128 eval(const std::map<std::string, Int128>& values) const;

    virtual Expression* clone() const = 0;
    virtual std::string str() const = 0;
};

class Const final : public Expression {
public:
    explicit Const(const Int128& value);
    explicit Const(int64_t value);

    Int128 eval(const Variables& values) const override;
    Expression* clone() const override;
    std::string str() const override;

private:
    Int128 value_;
};

class Variable final : public Expression {
public:
    explicit Variable(std::string_view name);

    Int128 eval(const Variables& values) const override;
    Expression* clone() const override;
    std::string str() const override;

private:
    std::string name_;
};

class UnaryExpression : public Expression {
public:
    explicit UnaryExpression(const Expression& operand);
    UnaryExpression(const UnaryExpression& other);
    UnaryExpression& operator=(const UnaryExpression& other);
    UnaryExpression(UnaryExpression&& other) noexcept = default;
    UnaryExpression& operator=(UnaryExpression&& other) noexcept = default;
    ~UnaryExpression() override = default;

protected:
    const Expression& operand() const;

private:
    std::unique_ptr<Expression> operand_;
};

class BinaryExpression : public Expression {
public:
    BinaryExpression(const Expression& left, const Expression& right);
    BinaryExpression(const BinaryExpression& other);
    BinaryExpression& operator=(const BinaryExpression& other);
    BinaryExpression(BinaryExpression&& other) noexcept = default;
    BinaryExpression& operator=(BinaryExpression&& other) noexcept = default;
    ~BinaryExpression() override = default;

protected:
    const Expression& left() const;
    const Expression& right() const;

private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;
};

class Negate final : public UnaryExpression {
public:
    explicit Negate(const Expression& operand);

    Int128 eval(const Variables& values) const override;
    Expression* clone() const override;
    std::string str() const override;
};

class Add final : public BinaryExpression {
public:
    Add(const Expression& left, const Expression& right);

    Int128 eval(const Variables& values) const override;
    Expression* clone() const override;
    std::string str() const override;
};

class Subtract final : public BinaryExpression {
public:
    Subtract(const Expression& left, const Expression& right);

    Int128 eval(const Variables& values) const override;
    Expression* clone() const override;
    std::string str() const override;
};

class Multiply final : public BinaryExpression {
public:
    Multiply(const Expression& left, const Expression& right);

    Int128 eval(const Variables& values) const override;
    Expression* clone() const override;
    std::string str() const override;
};

class Divide final : public BinaryExpression {
public:
    Divide(const Expression& left, const Expression& right);

    Int128 eval(const Variables& values) const override;
    Expression* clone() const override;
    std::string str() const override;
};

Negate operator-(const Expression& value);
Add operator+(const Expression& left, const Expression& right);
Subtract operator-(const Expression& left, const Expression& right);
Multiply operator*(const Expression& left, const Expression& right);
Divide operator/(const Expression& left, const Expression& right);

std::ostream& operator<<(std::ostream& out, const Expression& expression);

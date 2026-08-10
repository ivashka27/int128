#pragma once

#include "int128.hpp"

#include <iosfwd>
#include <memory>
#include <string>
#include <unordered_map>

class Expression;
class Const;
class Variable;
class Negate;
class Add;
class Subtract;
class Multiply;
class Divide;

using Scope = std::unordered_map<std::string, Int128>;

class Expression {
public:
    virtual ~Expression() = default;

    virtual Int128 eval(const Scope& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual std::string str() const = 0;
};

class Const : public Expression {
public:
    explicit Const(Int128 value);
    explicit Const(int64_t value);

    Int128 eval(const Scope& vars) const override;
    Const* clone() const override;
    std::string str() const override;

private:
    Int128 value_;
};

class Variable : public Expression {
public:
    explicit Variable(std::string name);

    Int128 eval(const Scope& vars) const override;
    Variable* clone() const override;
    std::string str() const override;

private:
    std::string name_;
};

class UnaryExpression : public Expression {
public:
    explicit UnaryExpression(const Expression& expr);
    UnaryExpression(const UnaryExpression& other);
    UnaryExpression& operator=(const UnaryExpression& other);
    ~UnaryExpression() override = default;

protected:
    const Expression& operand() const;

private:
    std::unique_ptr<Expression> operand_;
};

class BinaryExpression : public Expression {
public:
    BinaryExpression(const Expression& lhs, const Expression& rhs);
    BinaryExpression(const BinaryExpression& other);
    BinaryExpression& operator=(const BinaryExpression& other);
    ~BinaryExpression() override = default;

protected:
    const Expression& lhs() const;
    const Expression& rhs() const;

private:
    std::unique_ptr<Expression> lhs_;
    std::unique_ptr<Expression> rhs_;
};

class Negate : public UnaryExpression {
public:
    explicit Negate(const Expression& expr);

    Int128 eval(const Scope& vars) const override;
    Negate* clone() const override;
    std::string str() const override;
};

class Add : public BinaryExpression {
public:
    Add(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Scope& vars) const override;
    Add* clone() const override;
    std::string str() const override;
};

class Subtract : public BinaryExpression {
public:
    Subtract(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Scope& vars) const override;
    Subtract* clone() const override;
    std::string str() const override;
};

class Multiply : public BinaryExpression {
public:
    Multiply(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Scope& vars) const override;
    Multiply* clone() const override;
    std::string str() const override;
};

class Divide : public BinaryExpression {
public:
    Divide(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Scope& vars) const override;
    Divide* clone() const override;
    std::string str() const override;
};

Negate operator-(const Expression& expr);
Add operator+(const Expression& lhs, const Expression& rhs);
Subtract operator-(const Expression& lhs, const Expression& rhs);
Multiply operator*(const Expression& lhs, const Expression& rhs);
Divide operator/(const Expression& lhs, const Expression& rhs);

std::ostream& operator<<(std::ostream& out, const Expression& expr);

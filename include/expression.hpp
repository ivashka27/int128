#pragma once

#include "int128.hpp"
#include <map>
#include <string>
#include <memory>

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual std::unique_ptr<Expression> clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Expression& expr);

class Const : public Expression {
    Int128 value_;
public:
    Const(Int128 v);
    Int128 eval(const std::map<std::string, Int128>&) const override;
    std::unique_ptr<Expression> clone() const override;
    void print(std::ostream& os) const override;
};

class Variable : public Expression {
    std::string name_;
public:
    Variable(std::string name);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    std::unique_ptr<Expression> clone() const override;
    void print(std::ostream& os) const override;
};

#define BINARY_OP_DECL(ClassName, OpSymbol) \
class ClassName : public Expression { \
    std::unique_ptr<Expression> lhs_, rhs_; \
public: \
    ClassName(const Expression& lhs, const Expression& rhs); \
    Int128 eval(const std::map<std::string, Int128>& vars) const override; \
    std::unique_ptr<Expression> clone() const override; \
    void print(std::ostream& os) const override; \
};

BINARY_OP_DECL(Add, +)
BINARY_OP_DECL(Subtract, -)
BINARY_OP_DECL(Multiply, *)
BINARY_OP_DECL(Divide, /)

class Negate : public Expression {
    std::unique_ptr<Expression> expr_;
public:
    Negate(const Expression& e);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    std::unique_ptr<Expression> clone() const override;
    void print(std::ostream& os) const override;
};

Add operator+(const Expression& lhs, const Expression& rhs);
Subtract operator-(const Expression& lhs, const Expression& rhs);
Multiply operator*(const Expression& lhs, const Expression& rhs);
Divide operator/(const Expression& lhs, const Expression& rhs);
Negate operator-(const Expression& e);
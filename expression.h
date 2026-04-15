#pragma once
#include "int128.h"
#include <string>
#include <string_view>
#include <unordered_map>
#include <ostream>

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::unordered_map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    friend std::ostream& operator<<(std::ostream& os, const Expression& expr);
    virtual void print(std::ostream& os) const = 0;
};

class Const : public Expression {
public:
    explicit Const(Int128 value);
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    void print(std::ostream& os) const override;
    Int128 value_;
};

class Variable : public Expression {
public:
    explicit Variable(std::string_view name);
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    void print(std::ostream& os) const override;
    std::string name_;
};

class Negate : public Expression {
public:
    explicit Negate(Expression* expr);
    ~Negate() override;
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    void print(std::ostream& os) const override;
    Expression* expr_;
};

class BinaryOp : public Expression {
protected:
    BinaryOp(Expression* left, Expression* right);
    ~BinaryOp() override;
    Expression* left_;
    Expression* right_;
};

class Add : public BinaryOp {
public:
    Add(Expression* left, Expression* right);
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    void print(std::ostream& os) const override;
};

class Subtract : public BinaryOp {
public:
    Subtract(Expression* left, Expression* right);
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    void print(std::ostream& os) const override;
};

class Multiply : public BinaryOp {
public:
    Multiply(Expression* left, Expression* right);
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    void print(std::ostream& os) const override;
};

class Divide : public BinaryOp {
public:
    Divide(Expression* left, Expression* right);
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
private:
    void print(std::ostream& os) const override;
};

Expression* make_add(Expression* lhs, Expression* rhs);
Expression* make_subtract(Expression* lhs, Expression* rhs);
Expression* make_multiply(Expression* lhs, Expression* rhs);
Expression* make_divide(Expression* lhs, Expression* rhs);
Expression* make_negate(Expression* expr);

std::ostream& operator<<(std::ostream& os, const Expression& expr);
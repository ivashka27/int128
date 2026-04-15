#pragma once

#include "int128.hpp"
#include <map>
#include <string>
#include <iostream>

class Expression {
public:
    virtual ~Expression();
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
};

class Const : public Expression {
public:
    explicit Const(Int128 value);
    ~Const();
    Int128 eval(const std::map<std::string, Int128>& vars) const;
    Expression* clone() const;
    void print(std::ostream& os) const;
private:
    Int128 value_;
};

class Variable : public Expression {
public:
    explicit Variable(const std::string& name);
    ~Variable();
    Int128 eval(const std::map<std::string, Int128>& vars) const;
    Expression* clone() const;
    void print(std::ostream& os) const;
private:
    std::string name_;
};

class Negate : public Expression {
public:
    explicit Negate(const Expression& expr);
    ~Negate();
    Int128 eval(const std::map<std::string, Int128>& vars) const;
    Expression* clone() const;
    void print(std::ostream& os) const;
private:
    Expression* expr_;
};

class Add : public Expression {
public:
    Add(const Expression& left, const Expression& right);
    ~Add();
    Int128 eval(const std::map<std::string, Int128>& vars) const;
    Expression* clone() const;
    void print(std::ostream& os) const;
private:
    Expression* left_;
    Expression* right_;
};

class Subtract : public Expression {
public:
    Subtract(const Expression& left, const Expression& right);
    ~Subtract();
    Int128 eval(const std::map<std::string, Int128>& vars) const;
    Expression* clone() const;
    void print(std::ostream& os) const;
private:
    Expression* left_;
    Expression* right_;
};

class Multiply : public Expression {
public:
    Multiply(const Expression& left, const Expression& right);
    ~Multiply();
    Int128 eval(const std::map<std::string, Int128>& vars) const;
    Expression* clone() const;
    void print(std::ostream& os) const;
private:
    Expression* left_;
    Expression* right_;
};

class Divide : public Expression {
public:
    Divide(const Expression& left, const Expression& right);
    ~Divide();
    Int128 eval(const std::map<std::string, Int128>& vars) const;
    Expression* clone() const;
    void print(std::ostream& os) const;
private:
    Expression* left_;
    Expression* right_;
};

Negate operator-(const Expression& e);
Add operator+(const Expression& lhs, const Expression& rhs);
Subtract operator-(const Expression& lhs, const Expression& rhs);
Multiply operator*(const Expression& lhs, const Expression& rhs);
Divide operator/(const Expression& lhs, const Expression& rhs);

std::ostream& operator<<(std::ostream& os, const Expression& e);
#pragma once
#include "int128.h"
#include <map>
#include <string>
#include <iostream>

class Expression {
public:
    virtual ~Expression() = default;

    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
};


class Const : public Expression {
    Int128 value;
public:
    Const(Int128 v);
    Const(int64_t v);

    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream&) const override;
};


class Variable : public Expression {
    std::string name;
public:
    Variable(std::string n);

    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream&) const override;
};


class Binary : public Expression {
protected:
    Expression* left;
    Expression* right;

public:
    Binary(const Expression& l, const Expression& r);
    Binary(const Binary&) = delete;
    Binary& operator=(const Binary&) = delete;
    ~Binary();
};


class Add : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream&) const override;
};

class Subtract : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream&) const override;
};

class Multiply : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream&) const override;
};

class Divide : public Binary {
public:
    using Binary::Binary;

    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream&) const override;
};


class Negate : public Expression {
    Expression* expr;

public:
    Negate(const Expression& e);
    ~Negate();

    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream&) const override;
};

std::ostream& operator<<(std::ostream&, const Expression&);



Add operator+(const Expression& a, const Expression& b);
Subtract operator-(const Expression& a, const Expression& b);
Multiply operator*(const Expression& a, const Expression& b);
Divide operator/(const Expression& a, const Expression& b);

Negate operator-(const Expression& e);
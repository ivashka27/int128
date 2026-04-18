#ifndef INT128_EXPRESSION_HPP
#define INT128_EXPRESSION_HPP

#include <iostream>
#include <string>
#include <string_view>
#include <map>
#include <memory>
#include <vector>

// Класс Int128
class Int128 {
private:
    __int128_t value;

public:
    Int128();
    Int128(int64_t v);
    Int128(__int128_t v);
    Int128(std::string_view s);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128 operator-() const;
    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);

    bool operator==(const Int128& other) const;
    bool operator!=(const Int128& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Int128& val);
};

Int128 operator+(Int128 a, const Int128& b);
Int128 operator-(Int128 a, const Int128& b);
Int128 operator*(Int128 a, const Int128& b);
Int128 operator/(Int128 a, const Int128& b);

// Иерархия Expression
class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Expression& expr);
};

class Const : public Expression {
    Int128 val;
public:
    Const(Int128 v);
    Int128 eval(const std::map<std::string, Int128>&) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Variable : public Expression {
    std::string name;
public:
    Variable(std::string n);
    Int128 eval(const std::map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Negate : public Expression {
    std::unique_ptr<Expression> inner;
public:
    Negate(const Expression& e);
    Int128 eval(const std::map<std::string, Int128>& v) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class BinaryExpression : public Expression {
protected:
    std::unique_ptr<Expression> left, right;
public:
    BinaryExpression(const Expression& l, const Expression& r);
};

class Add : public BinaryExpression {
public:
    using BinaryExpression::BinaryExpression;
    Int128 eval(const std::map<std::string, Int128>& v) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Subtract : public BinaryExpression {
public:
    using BinaryExpression::BinaryExpression;
    Int128 eval(const std::map<std::string, Int128>& v) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Multiply : public BinaryExpression {
public:
    using BinaryExpression::BinaryExpression;
    Int128 eval(const std::map<std::string, Int128>& v) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

class Divide : public BinaryExpression {
public:
    using BinaryExpression::BinaryExpression;
    Int128 eval(const std::map<std::string, Int128>& v) const override;
    Expression* clone() const override;
    void print(std::ostream& os) const override;
};

// Операторы для выражений
Add operator+(const Expression& l, const Expression& r);
Subtract operator-(const Expression& l, const Expression& r);
Multiply operator*(const Expression& l, const Expression& r);
Divide operator/(const Expression& l, const Expression& r);

#endif

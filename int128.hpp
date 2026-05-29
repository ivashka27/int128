#ifndef INT128_HPP
#define INT128_HPP
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <string_view>

class Int128 {
private:
    int64_t high;
    uint64_t low;
    Int128(int64_t high_part, uint64_t low_part);
public:
    Int128();
    explicit Int128(int64_t value);
    explicit Int128(std::string_view value);
    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128 operator+() const;
    Int128 operator-() const;
    Int128 operator+(const Int128& other) const;
    Int128 operator-(const Int128& other) const;
    Int128 operator*(const Int128& other) const;
    Int128 operator/(const Int128& other) const;
    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);

    bool operator==(const Int128& other) const;
    bool operator!=(const Int128& other) const;
    bool operator<(const Int128& other) const;
    bool operator<=(const Int128& other) const;
    bool operator>(const Int128& other) const;
    bool operator>=(const Int128& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Int128& value);
};

using Variables = std::map<std::string, Int128>;

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const Variables& variables) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& out) const = 0;
};

std::ostream& operator<<(std::ostream& out, const Expression& expression);
class Const : public Expression {
private:
    Int128 value;
public:
    Const(const Int128& value);
    Const(int64_t value);
    Const(std::string_view value);
    Int128 eval(const Variables& variables) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Variable : public Expression {
private:
    std::string name;
public:
    explicit Variable(std::string name);
    Int128 eval(const Variables& variables) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Negate : public Expression {
private:
    std::unique_ptr<Expression> expression;
public:
    explicit Negate(const Expression& expression);
    Negate(const Negate& other);
    Negate& operator=(const Negate& other);
    Int128 eval(const Variables& variables) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class BinaryOperation : public Expression {
protected:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
public:
    BinaryOperation(const Expression& left, const Expression& right);
    BinaryOperation(const BinaryOperation& other);
    BinaryOperation& operator=(const BinaryOperation& other);
};

class Add : public BinaryOperation {
public:
    Add(const Expression& left, const Expression& right);
    Int128 eval(const Variables& variables) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Subtract : public BinaryOperation {
public:
    Subtract(const Expression& left, const Expression& right);
    Int128 eval(const Variables& variables) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Multiply : public BinaryOperation {
public:
    Multiply(const Expression& left, const Expression& right);
    Int128 eval(const Variables& variables) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

class Divide : public BinaryOperation {
public:
    Divide(const Expression& left, const Expression& right);
    Int128 eval(const Variables& variables) const override;
    Expression* clone() const override;
    void print(std::ostream& out) const override;
};

Negate operator-(const Expression& expression);
Add operator+(const Expression& left, const Expression& right);
Subtract operator-(const Expression& left, const Expression& right);
Multiply operator*(const Expression& left, const Expression& right);
Divide operator/(const Expression& left, const Expression& right);

#endif
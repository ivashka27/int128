#ifndef EXPRESSION_HPP
#define EXPRESSION_HPP

#include "Int128.hpp"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

// Базовый класс Expression
class Expression {
public:
    virtual ~Expression() = default;
    
    // Вычисление выражения с подстановкой переменных
    virtual Int128 eval(const std::unordered_map<std::string, Int128>& vars) const = 0;
    
    // Клонирование выражения
    virtual Expression* clone() const = 0;
    
    // Вывод в поток (через виртуальный метод)
    virtual std::ostream& print(std::ostream& out) const = 0;
    
    // Оператор вывода в поток
    friend std::ostream& operator<<(std::ostream& out, const Expression& expr);
};

// Константа
class Const : public Expression {
private:
    Int128 value;
    
public:
    explicit Const(const Int128& val);
    explicit Const(int64_t val);
    
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    std::ostream& print(std::ostream& out) const override;
};

// Переменная
class Variable : public Expression {
private:
    std::string name;
    
public:
    explicit Variable(const std::string& name);
    
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    std::ostream& print(std::ostream& out) const override;
};

// Унарный минус
class Negate : public Expression {
private:
    std::unique_ptr<Expression> expr;
    
public:
    explicit Negate(const Expression& expr);
    Negate(const Negate& other);
    Negate& operator=(const Negate& other);
    
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    std::ostream& print(std::ostream& out) const override;
};

// Сложение
class Add : public Expression {
private:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    
public:
    Add(const Expression& left, const Expression& right);
    Add(const Add& other);
    Add& operator=(const Add& other);
    
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    std::ostream& print(std::ostream& out) const override;
};

// Вычитание
class Subtract : public Expression {
private:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    
public:
    Subtract(const Expression& left, const Expression& right);
    Subtract(const Subtract& other);
    Subtract& operator=(const Subtract& other);
    
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    std::ostream& print(std::ostream& out) const override;
};

// Умножение
class Multiply : public Expression {
private:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    
public:
    Multiply(const Expression& left, const Expression& right);
    Multiply(const Multiply& other);
    Multiply& operator=(const Multiply& other);
    
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    std::ostream& print(std::ostream& out) const override;
};

// Деление
class Divide : public Expression {
private:
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
    
public:
    Divide(const Expression& left, const Expression& right);
    Divide(const Divide& other);
    Divide& operator=(const Divide& other);
    
    Int128 eval(const std::unordered_map<std::string, Int128>& vars) const override;
    Expression* clone() const override;
    std::ostream& print(std::ostream& out) const override;
};

// Операторы для удобного создания выражений
Negate operator-(const Expression& expr);
Add operator+(const Expression& left, const Expression& right);
Subtract operator-(const Expression& left, const Expression& right);
Multiply operator*(const Expression& left, const Expression& right);
Divide operator/(const Expression& left, const Expression& right);

#endif // EXPRESSION_HPP
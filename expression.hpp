#pragma once
#include "int128.hpp"
#include <string>
#include <unordered_map>
#include <iostream>

class Expression {
public:
  virtual ~Expression() = default;
  virtual Int128 eval(const std::unordered_map<std::string, Int128> &vars) const = 0;
  virtual Expression *clone() const = 0;
  virtual std::string to_string() const = 0;

  friend std::ostream& operator<<(std::ostream& os, const Expression& expr) {
      return os << expr.to_string();
  }
};

class Const : public Expression {
private:
  Int128 value;

public:
  Const(Int128 v);
  Int128 eval(const std::unordered_map<std::string, Int128> &vars) const override;
  Expression *clone() const override;
  std::string to_string() const override;
};

class Variable : public Expression {
private:
  std::string name;

public:
  Variable(const std::string &n);
  Int128 eval(const std::unordered_map<std::string, Int128> &vars) const override;
  Expression *clone() const override;
  std::string to_string() const override;
};

class Negate : public Expression {
private:
  Expression *expr;

public:
  Negate(const Expression &e);
  Negate(const Negate &other);
  Negate &operator=(const Negate &other);
  ~Negate() override;

  Int128 eval(const std::unordered_map<std::string, Int128> &vars) const override;
  Expression *clone() const override;
  std::string to_string() const override;
};

class Add : public Expression {
private:
  Expression *left;
  Expression *right;

public:
  Add(const Expression &l, const Expression &r);
  Add(const Add &other);
  Add &operator=(const Add &other);
  ~Add() override;

  Int128 eval(const std::unordered_map<std::string, Int128> &vars) const override;
  Expression *clone() const override;
  std::string to_string() const override;
};

class Subtract : public Expression {
private:
  Expression *left;
  Expression *right;

public:
  Subtract(const Expression &l, const Expression &r);
  Subtract(const Subtract &other);
  Subtract &operator=(const Subtract &other);
  ~Subtract() override;

  Int128 eval(const std::unordered_map<std::string, Int128> &vars) const override;
  Expression *clone() const override;
  std::string to_string() const override;
};

class Multiply : public Expression {
private:
  Expression *left;
  Expression *right;

public:
  Multiply(const Expression &l, const Expression &r);
  Multiply(const Multiply &other);
  Multiply &operator=(const Multiply &other);
  ~Multiply() override;

  Int128 eval(const std::unordered_map<std::string, Int128> &vars) const override;
  Expression *clone() const override;
  std::string to_string() const override;
};

class Divide : public Expression {
private:
  Expression *left;
  Expression *right;

public:
  Divide(const Expression &l, const Expression &r);
  Divide(const Divide &other);
  Divide &operator=(const Divide &other);
  ~Divide() override;

  Int128 eval(const std::unordered_map<std::string, Int128> &vars) const override;
  Expression *clone() const override;
  std::string to_string() const override;
};

inline Add operator+(const Expression& l, const Expression& r) { return Add(l, r); }
inline Subtract operator-(const Expression& l, const Expression& r) { return Subtract(l, r); }
inline Multiply operator*(const Expression& l, const Expression& r) { return Multiply(l, r); }
inline Divide operator/(const Expression& l, const Expression& r) { return Divide(l, r); }
inline Negate operator-(const Expression& e) { return Negate(e); }

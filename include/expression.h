#pragma once

#include "int128.h"

#include <iosfwd>
#include <memory>
#include <string>
#include <unordered_map>

class Expression {
public:
  using Vars = std::unordered_map<std::string, Int128>;

  virtual ~Expression() = default;

  virtual Int128 eval(const Vars& vars) const = 0;
  virtual std::unique_ptr<Expression> clone() const = 0;
  virtual void print(std::ostream& os) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Expression& e);

class Const final : public Expression {
public:
  explicit Const(const Int128& v);
  explicit Const(int64_t v);

  Int128 eval(const Vars& vars) const override;
  std::unique_ptr<Expression> clone() const override;
  void print(std::ostream& os) const override;

private:
  Int128 value_;
};

class Variable final : public Expression {
public:
  explicit Variable(std::string name);

  Int128 eval(const Vars& vars) const override;
  std::unique_ptr<Expression> clone() const override;
  void print(std::ostream& os) const override;

private:
  std::string name_;
};

class Negate final : public Expression {
public:
  explicit Negate(const Expression& expr);

  Int128 eval(const Vars& vars) const override;
  std::unique_ptr<Expression> clone() const override;
  void print(std::ostream& os) const override;

private:
  std::unique_ptr<Expression> expr_;
};

class Add final : public Expression {
public:
  Add(const Expression& lhs, const Expression& rhs);

  Int128 eval(const Vars& vars) const override;
  std::unique_ptr<Expression> clone() const override;
  void print(std::ostream& os) const override;

private:
  std::unique_ptr<Expression> lhs_;
  std::unique_ptr<Expression> rhs_;
};

class Subtract final : public Expression {
public:
  Subtract(const Expression& lhs, const Expression& rhs);

  Int128 eval(const Vars& vars) const override;
  std::unique_ptr<Expression> clone() const override;
  void print(std::ostream& os) const override;

private:
  std::unique_ptr<Expression> lhs_;
  std::unique_ptr<Expression> rhs_;
};

class Multiply final : public Expression {
public:
  Multiply(const Expression& lhs, const Expression& rhs);

  Int128 eval(const Vars& vars) const override;
  std::unique_ptr<Expression> clone() const override;
  void print(std::ostream& os) const override;

private:
  std::unique_ptr<Expression> lhs_;
  std::unique_ptr<Expression> rhs_;
};

class Divide final : public Expression {
public:
  Divide(const Expression& lhs, const Expression& rhs);

  Int128 eval(const Vars& vars) const override;
  std::unique_ptr<Expression> clone() const override;
  void print(std::ostream& os) const override;

private:
  std::unique_ptr<Expression> lhs_;
  std::unique_ptr<Expression> rhs_;
};

Negate operator-(const Expression& a);
Add operator+(const Expression& a, const Expression& b);
Subtract operator-(const Expression& a, const Expression& b);
Multiply operator*(const Expression& a, const Expression& b);
Divide operator/(const Expression& a, const Expression& b);

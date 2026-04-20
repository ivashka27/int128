#pragma once

#include "int128.h"

#include <memory>
#include <ostream>
#include <string>
#include <unordered_map>
#include <utility>

class Expression {
public:
    using Context = std::unordered_map<std::string, Int128>;

    virtual ~Expression() = default;

    virtual Int128 eval(const Context& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    expr.print(os);
    return os;
}

class Const final : public Expression {
public:
    explicit Const(const Int128& value) : value_(value) {}
    explicit Const(int64_t value) : value_(value) {}
    explicit Const(std::string_view value) : value_(Int128(value)) {}

    Int128 eval(const Context&) const override {
        return value_;
    }

    Expression* clone() const override {
        return new Const(*this);
    }

    void print(std::ostream& os) const override {
        os << value_;
    }

private:
    Int128 value_;
};

class Variable final : public Expression {
public:
    explicit Variable(std::string name) : name_(std::move(name)) {}

    Int128 eval(const Context& vars) const override {
        return vars.at(name_);
    }

    Expression* clone() const override {
        return new Variable(*this);
    }

    void print(std::ostream& os) const override {
        os << name_;
    }

private:
    std::string name_;
};

class UnaryExpression : public Expression {
public:
    explicit UnaryExpression(const Expression& expr)
        : expr_(expr.clone()) {}

    UnaryExpression(const UnaryExpression& other)
        : expr_(other.expr_->clone()) {}

    UnaryExpression& operator=(const UnaryExpression& other) {
        if (this != &other) {
            expr_.reset(other.expr_->clone());
        }
        return *this;
    }

protected:
    const Expression& expr() const {
        return *expr_;
    }

private:
    std::unique_ptr<Expression> expr_;
};

class BinaryExpression : public Expression {
public:
    BinaryExpression(const Expression& lhs, const Expression& rhs)
        : lhs_(lhs.clone()), rhs_(rhs.clone()) {}

    BinaryExpression(const BinaryExpression& other)
        : lhs_(other.lhs_->clone()), rhs_(other.rhs_->clone()) {}

    BinaryExpression& operator=(const BinaryExpression& other) {
        if (this != &other) {
            lhs_.reset(other.lhs_->clone());
            rhs_.reset(other.rhs_->clone());
        }
        return *this;
    }

protected:
    const Expression& lhs() const {
        return *lhs_;
    }

    const Expression& rhs() const {
        return *rhs_;
    }

private:
    std::unique_ptr<Expression> lhs_;
    std::unique_ptr<Expression> rhs_;
};

class Negate final : public UnaryExpression {
public:
    explicit Negate(const Expression& expr) : UnaryExpression(expr) {}

    Int128 eval(const Context& vars) const override {
        return -expr().eval(vars);
    }

    Expression* clone() const override {
        return new Negate(*this);
    }

    void print(std::ostream& os) const override {
        os << "(-" << expr() << ")";
    }
};

class Add final : public BinaryExpression {
public:
    Add(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {}

    Int128 eval(const Context& vars) const override {
        return lhs().eval(vars) + rhs().eval(vars);
    }

    Expression* clone() const override {
        return new Add(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << lhs() << " + " << rhs() << ")";
    }
};

class Subtract final : public BinaryExpression {
public:
    Subtract(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {}

    Int128 eval(const Context& vars) const override {
        return lhs().eval(vars) - rhs().eval(vars);
    }

    Expression* clone() const override {
        return new Subtract(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << lhs() << " - " << rhs() << ")";
    }
};

class Multiply final : public BinaryExpression {
public:
    Multiply(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {}

    Int128 eval(const Context& vars) const override {
        return lhs().eval(vars) * rhs().eval(vars);
    }

    Expression* clone() const override {
        return new Multiply(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << lhs() << " * " << rhs() << ")";
    }
};

class Divide final : public BinaryExpression {
public:
    Divide(const Expression& lhs, const Expression& rhs) : BinaryExpression(lhs, rhs) {}

    Int128 eval(const Context& vars) const override {
        return lhs().eval(vars) / rhs().eval(vars);
    }

    Expression* clone() const override {
        return new Divide(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << lhs() << " / " << rhs() << ")";
    }
};

inline Negate operator-(const Expression& expr) {
    return Negate(expr);
}

inline Add operator+(const Expression& lhs, const Expression& rhs) {
    return Add(lhs, rhs);
}

inline Subtract operator-(const Expression& lhs, const Expression& rhs) {
    return Subtract(lhs, rhs);
}

inline Multiply operator*(const Expression& lhs, const Expression& rhs) {
    return Multiply(lhs, rhs);
}

inline Divide operator/(const Expression& lhs, const Expression& rhs) {
    return Divide(lhs, rhs);
}

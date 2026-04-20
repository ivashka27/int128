#pragma once

#include "BigInt128.hpp"
#include <map>
#include <string>
#include <memory>
#include <ostream>

class ExprBase {
public:
    virtual ~ExprBase() = default;
    virtual BigInt128 evaluate(const std::map<std::string, BigInt128>& vars) const = 0;
    virtual ExprBase* duplicate() const = 0;
};

std::ostream& operator<<(std::ostream& os, const ExprBase& expr);

class ConstExpr : public ExprBase {
public:
    explicit ConstExpr(const BigInt128& val);
    BigInt128 evaluate(const std::map<std::string, BigInt128>&) const override;
    ExprBase* duplicate() const override;
private:
    BigInt128 value_;
};

class VarExpr : public ExprBase {
public:
    explicit VarExpr(std::string name);
    BigInt128 evaluate(const std::map<std::string, BigInt128>& vars) const override;
    ExprBase* duplicate() const override;
private:
    std::string var_name_;
};

class NegExpr : public ExprBase {
public:
    explicit NegExpr(const ExprBase& expr);
    ~NegExpr() override;
    BigInt128 evaluate(const std::map<std::string, BigInt128>& vars) const override;
    ExprBase* duplicate() const override;
private:
    ExprBase* operand_;
};

class AddExpr : public ExprBase {
public:
    AddExpr(const ExprBase& lhs, const ExprBase& rhs);
    ~AddExpr() override;
    BigInt128 evaluate(const std::map<std::string, BigInt128>& vars) const override;
    ExprBase* duplicate() const override;
private:
    ExprBase* left_;
    ExprBase* right_;
};

class SubExpr : public ExprBase {
public:
    SubExpr(const ExprBase& lhs, const ExprBase& rhs);
    ~SubExpr() override;
    BigInt128 evaluate(const std::map<std::string, BigInt128>& vars) const override;
    ExprBase* duplicate() const override;
private:
    ExprBase* left_;
    ExprBase* right_;
};

class MulExpr : public ExprBase {
public:
    MulExpr(const ExprBase& lhs, const ExprBase& rhs);
    ~MulExpr() override;
    BigInt128 evaluate(const std::map<std::string, BigInt128>& vars) const override;
    ExprBase* duplicate() const override;
private:
    ExprBase* left_;
    ExprBase* right_;
};

class DivExpr : public ExprBase {
public:
    DivExpr(const ExprBase& lhs, const ExprBase& rhs);
    ~DivExpr() override;
    BigInt128 evaluate(const std::map<std::string, BigInt128>& vars) const override;
    ExprBase* duplicate() const override;
private:
    ExprBase* left_;
    ExprBase* right_;
};

AddExpr operator+(const ExprBase& lhs, const ExprBase& rhs);
SubExpr operator-(const ExprBase& lhs, const ExprBase& rhs);
MulExpr operator*(const ExprBase& lhs, const ExprBase& rhs);
DivExpr operator/(const ExprBase& lhs, const ExprBase& rhs);
NegExpr operator-(const ExprBase& expr);

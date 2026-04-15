#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

class Int128 {
public:
    Int128();
    Int128(int64_t value);
    Int128(std::string_view sv);

    explicit operator int64_t() const;
    explicit operator double() const;

    std::string str() const;

    Int128& operator+=(const Int128& other);
    Int128& operator-=(const Int128& other);
    Int128& operator*=(const Int128& other);
    Int128& operator/=(const Int128& other);

    Int128 operator-() const;

    friend Int128 operator+(Int128 lhs, const Int128& rhs);
    friend Int128 operator-(Int128 lhs, const Int128& rhs);
    friend Int128 operator*(Int128 lhs, const Int128& rhs);
    friend Int128 operator/(Int128 lhs, const Int128& rhs);

    friend bool operator==(const Int128& lhs, const Int128& rhs);
    friend bool operator!=(const Int128& lhs, const Int128& rhs);

    friend std::ostream& operator<<(std::ostream& os, const Int128& value);

private:
    struct UInt128 {
        uint64_t hi = 0;
        uint64_t lo = 0;
    };

    uint64_t hi_ = 0;
    uint64_t lo_ = 0;

    static Int128 from_bits(UInt128 bits);
    static Int128 from_string(std::string_view sv);

    bool is_negative() const;
    bool is_zero() const;

    static bool is_zero_u(const UInt128& x);
    static UInt128 sub_u(UInt128 a, UInt128 b);
    static int cmp_u(const UInt128& a, const UInt128& b);
    static UInt128 shl1(UInt128 x);
    static bool get_bit(const UInt128& x, int bit);
    static void set_bit(UInt128& x, int bit);
    static UInt128 twos_complement(UInt128 x);
    static UInt128 abs_bits(const Int128& x);
    static UInt128 mul_u(const UInt128& a, const UInt128& b);
    static std::pair<UInt128, UInt128> divmod_u(const UInt128& numerator, const UInt128& denominator);
};

Int128 operator+(Int128 lhs, const Int128& rhs);
Int128 operator-(Int128 lhs, const Int128& rhs);
Int128 operator*(Int128 lhs, const Int128& rhs);
Int128 operator/(Int128 lhs, const Int128& rhs);

bool operator==(const Int128& lhs, const Int128& rhs);
bool operator!=(const Int128& lhs, const Int128& rhs);

std::ostream& operator<<(std::ostream& os, const Int128& value);

class Expression {
public:
    using Variables = std::unordered_map<std::string, Int128>;

    virtual ~Expression() = default;

    virtual Int128 eval(const Variables& vars) const = 0;
    virtual Expression* clone() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Expression& expr);

protected:
    virtual void print(std::ostream& os) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Expression& expr);

class Const final : public Expression {
public:
    explicit Const(const Int128& value);
    explicit Const(int64_t value);

    Int128 eval(const Variables& vars) const override;
    Expression* clone() const override;

protected:
    void print(std::ostream& os) const override;

private:
    Int128 value_;
};

class Variable final : public Expression {
public:
    explicit Variable(std::string name);

    Int128 eval(const Variables& vars) const override;
    Expression* clone() const override;

protected:
    void print(std::ostream& os) const override;

private:
    std::string name_;
};

class UnaryExpression : public Expression {
public:
    explicit UnaryExpression(const Expression& expr);
    UnaryExpression(const UnaryExpression& other);
    UnaryExpression& operator=(const UnaryExpression& other);
    UnaryExpression(UnaryExpression&&) noexcept = default;
    UnaryExpression& operator=(UnaryExpression&&) noexcept = default;
    ~UnaryExpression() override = default;

protected:
    const Expression& expr() const;

private:
    std::unique_ptr<Expression> expr_;
};

class BinaryExpression : public Expression {
public:
    BinaryExpression(const Expression& lhs, const Expression& rhs);
    BinaryExpression(const BinaryExpression& other);
    BinaryExpression& operator=(const BinaryExpression& other);
    BinaryExpression(BinaryExpression&&) noexcept = default;
    BinaryExpression& operator=(BinaryExpression&&) noexcept = default;
    ~BinaryExpression() override = default;

protected:
    const Expression& lhs() const;
    const Expression& rhs() const;

private:
    std::unique_ptr<Expression> lhs_;
    std::unique_ptr<Expression> rhs_;
};

class Negate final : public UnaryExpression {
public:
    explicit Negate(const Expression& expr);

    Int128 eval(const Variables& vars) const override;
    Expression* clone() const override;

protected:
    void print(std::ostream& os) const override;
};

class Add final : public BinaryExpression {
public:
    Add(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Variables& vars) const override;
    Expression* clone() const override;

protected:
    void print(std::ostream& os) const override;
};

class Subtract final : public BinaryExpression {
public:
    Subtract(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Variables& vars) const override;
    Expression* clone() const override;

protected:
    void print(std::ostream& os) const override;
};

class Multiply final : public BinaryExpression {
public:
    Multiply(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Variables& vars) const override;
    Expression* clone() const override;

protected:
    void print(std::ostream& os) const override;
};

class Divide final : public BinaryExpression {
public:
    Divide(const Expression& lhs, const Expression& rhs);

    Int128 eval(const Variables& vars) const override;
    Expression* clone() const override;

protected:
    void print(std::ostream& os) const override;
};

Negate operator-(const Expression& expr);
Add operator+(const Expression& lhs, const Expression& rhs);
Subtract operator-(const Expression& lhs, const Expression& rhs);
Multiply operator*(const Expression& lhs, const Expression& rhs);
Divide operator/(const Expression& lhs, const Expression& rhs);
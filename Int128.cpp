#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <map>
#include <memory>

class Int128 {
private:
    int64_t most_significant_bits;
    uint64_t least_significant_bits ;

    static void multiply(uint64_t a, uint64_t b, uint64_t& res_for_most_significant_bits, uint64_t& res_for_least_significant_bits) {
        uint64_t a_least_significant_bits = (uint32_t)a, a_most_significant_bits = a >> 32;
        uint64_t b_least_significant_bits = (uint32_t)b, b_most_significant_bits = b >> 32;
        uint64_t product0 = a_least_significant_bits * b_least_significant_bits;
        uint64_t product1 = a_least_significant_bits * b_most_significant_bits;
        uint64_t product2 = a_most_significant_bits * b_least_significant_bits;
        uint64_t product3 = a_most_significant_bits * b_most_significant_bits;
        uint64_t carry_to_most_significant_bits = ((product0 >> 32) + (uint32_t)product1 + (uint32_t)product2) >> 32;
        res_for_least_significant_bits = product0 + (product1 << 32) + (product2 << 32);
        res_for_most_significant_bits = product3 + (product1 >> 32) + (product2 >> 32) + carry_to_most_significant_bits;
    }

public:
    //Конструирование без аргументов
    Int128() : most_significant_bits(0), least_significant_bits(0) {}

    //Конструирование от int64_t
    Int128(int64_t value) : most_significant_bits(value < 0 ? -1 : 0), least_significant_bits(static_cast<uint64_t>(value)) {}

    //Конструирование от std::string_view
    Int128(std::string_view number_string) : most_significant_bits(0), least_significant_bits(0) {
        bool negative = false;
        size_t i = 0;
        if (!number_string.empty() && number_string[0] == '-') {
            negative = true;
            i = 1;
        }
        for (; i < number_string.size(); ++i) {
            *this *= 10;
            *this += (number_string[i] - '0');
        }
        if (negative) *this = -*this;
    }
    //Явное приведение к int_64t
    explicit operator int64_t() const { return static_cast<int64_t>(least_significant_bits); }

    //Явное приведение к double
    explicit operator double() const {
        return static_cast<double>(most_significant_bits) * 18446744073709551616.0 + static_cast<double>(least_significant_bits);
    }

    //Перевод в строку: std::string str()
    std::string str() const {
        if (most_significant_bits == 0 && least_significant_bits == 0) return "0";
        std::string res;
        Int128 remaining_value = most_significant_bits < 0 ? -*this : *this;
        while (!(remaining_value.most_significant_bits == 0 && remaining_value.least_significant_bits == 0)) {
            res += std::to_string(remaining_value.least_significant_bits % 10); 
            remaining_value /= 10;
        }
        if (most_significant_bits < 0) res += '-';
        std::reverse(res.begin(), res.end());
        return res;
    }

    // Сложение: +, +=
    Int128& operator+=(const Int128& other) {
        uint64_t old_least_significant_bits = least_significant_bits;
        least_significant_bits += other.least_significant_bits;
        most_significant_bits += other.most_significant_bits + (least_significant_bits < old_least_significant_bits ? 1 : 0);
        return *this;
    }

    // Вычитание: -, -=
    Int128& operator-=(const Int128& other) {
        return *this += (-other);
    }
    
    // Умножение: *, *=
    Int128& operator*=(const Int128& other) {
        bool is_res_neg = (most_significant_bits < 0) ^ (other.most_significant_bits < 0);
        Int128 a = most_significant_bits < 0 ? -*this : *this;
        Int128 b = other.most_significant_bits < 0 ? -other : other;

        uint64_t carry_to_high, final_least_significant_bits;
        multiply(a.least_significant_bits, b.least_significant_bits, carry_to_high, final_least_significant_bits);
        least_significant_bits = final_least_significant_bits;
        most_significant_bits = carry_to_high + a.least_significant_bits * b.most_significant_bits + a.most_significant_bits * b.least_significant_bits;

        if (is_res_neg) *this = -*this;
        return *this;
    }

    //Деление: /, /=
    Int128& operator/=(const Int128& other) {
        double a = (double)*this;
        double b = (double)other;
        *this = Int128(static_cast<int64_t>(a / b));
        return *this;
    }

    // Унарный минус: -
    Int128 operator-() const {
        Int128 res;
        res.least_significant_bits = ~least_significant_bits + 1;
        res.most_significant_bits = ~most_significant_bits + (res.least_significant_bits == 0 ? 1 : 0);
        return res;
    }

    friend Int128 operator+(Int128 a, const Int128& b) { return a += b; }
    friend Int128 operator-(Int128 a, const Int128& b) { return a -= b; }
    friend Int128 operator*(Int128 a, const Int128& b) { return a *= b; }
    friend Int128 operator/(Int128 a, const Int128& b) { return a /= b; }

    //Сравнение на равенство: ==, !=
    friend bool operator==(const Int128& a, const Int128& b) { return a.most_significant_bits == b.most_significant_bits && a.least_significant_bits == b.least_significant_bits; }
    friend bool operator!=(const Int128& a, const Int128& b) { return !(a == b); }

    //Вывод в поток: <<
    friend std::ostream& operator<<(std::ostream& os, const Int128& value) {
        return os << (value.most_significant_bits < 0 ? "-" : "") << std::abs(value.most_significant_bits) << value.least_significant_bits;
    }
};

class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::map<std::string, Int128>& vars) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(std::ostream& os) const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Expression& expr) {
        expr.print(os);
        return os;
    }
};

class Const : public Expression {
    Int128 value;
public:
    Const(Int128 v) : value(v) {}
    Int128 eval(const std::map<std::string, Int128>&) const override { return value; }
    Expression* clone() const override { return new Const(value); }
    void print(std::ostream& os) const override { os << value.str(); }
};

class Variable : public Expression {
    std::string name;
public:
    Variable(std::string n) : name(std::move(n)) {}
    Int128 eval(const std::map<std::string, Int128>& vars) const override {
        return vars.at(name);
    }
    Expression* clone() const override { return new Variable(name); }
    void print(std::ostream& os) const override { os << name; }
};

class BinaryOperation : public Expression {
protected:
    std::unique_ptr<Expression> left, right;
    char op;
public:
    BinaryOperation(const Expression& l, const Expression& r, char o)
        : left(l.clone()), right(r.clone()), op(o) {}
    void print(std::ostream& os) const override {
        os << "(" << *left << " " << op << " " << *right << ")";
    }
};

class Add : public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;
    Add(const Expression& l, const Expression& r) : BinaryOperation(l, r, '+') {}
    Int128 eval(const std::map<std::string, Int128>& v) const override {
        return left->eval(v) + right->eval(v);
    }
    Expression* clone() const override { return new Add(*left, *right); }
};

class Multiply : public BinaryOperation {
public:
    Multiply(const Expression& l, const Expression& r) : BinaryOperation(l, r, '*') {}
    Int128 eval(const std::map<std::string, Int128>& v) const override {
        return left->eval(v) * right->eval(v);
    }
    Expression* clone() const override { return new Multiply(*left, *right); }
};


// expression.h

#include "int128.h"  // ← был .cpp, исправлено на .h

#include <map>
#include <string>
#include <ostream>

// Отображение имя переменной → значение
using VarMap = std::map<std::string, Int128>;

// ============================================================
// Базовый класс
// ============================================================
class Expression {
public:
    virtual ~Expression() = default;

    virtual Int128 eval(const VarMap& vars) const = 0;

    // ← ВОЗВРАЩАЕМ СЫРОЙ УКАЗАТЕЛЬ, не unique_ptr
    virtual Expression* clone() const = 0;

    virtual void print(std::ostream& os) const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Expression& e) {
        e.print(os);
        return os;
    }
};

// ============================================================
// Константа
// ============================================================
class Const : public Expression {
    Int128 value_;
public:
    explicit Const(Int128 v) : value_(v) {}

    Int128 eval(const VarMap&) const override { return value_; }

    Expression* clone() const override {
        return new Const(value_);  // ← new, не make_unique
    }

    void print(std::ostream& os) const override { os << value_; }
};

// ============================================================
// Переменная
// ============================================================
class Variable : public Expression {
    std::string name_;
public:
    explicit Variable(std::string name) : name_(std::move(name)) {}

    Int128 eval(const VarMap& vars) const override {
        auto it = vars.find(name_);
        return (it != vars.end()) ? it->second : Int128(0);  // ← безопасный доступ
    }

    Expression* clone() const override {
        return new Variable(name_);
    }

    void print(std::ostream& os) const override { os << name_; }
};

// ============================================================
// Унарный минус (с правилом трёх для сырых указателей)
// ============================================================
class Negate : public Expression {
    Expression* arg_;  // ← сырой указатель

public:
    explicit Negate(const Expression& e) : arg_(e.clone()) {}

    // Копирующий конструктор
    Negate(const Negate& o) : arg_(o.arg_->clone()) {}

    // Оператор присваивания
    Negate& operator=(const Negate& o) {
        if (this != &o) {
            delete arg_;
            arg_ = o.arg_->clone();
        }
        return *this;
    }

    ~Negate() override { delete arg_; }  // ← освобождаем память

    Int128 eval(const VarMap& vars) const override {
        return -arg_->eval(vars);
    }

    Expression* clone() const override {
        return new Negate(*this);
    }

    void print(std::ostream& os) const override {
        os << "(-" << *arg_ << ")";
    }
};

// ============================================================
// Базовый класс для бинарных операций (с правилом трёх)
// ============================================================
class BinaryExpr : public Expression {
protected:
    Expression* left_;
    Expression* right_;

    BinaryExpr(const Expression& l, const Expression& r)
        : left_(l.clone()), right_(r.clone()) {}

    // Копирующий конструктор
    BinaryExpr(const BinaryExpr& o)
        : left_(o.left_->clone()), right_(o.right_->clone()) {}

    // Оператор присваивания
    BinaryExpr& operator=(const BinaryExpr& o) {
        if (this != &o) {
            delete left_; delete right_;
            left_ = o.left_->clone();
            right_ = o.right_->clone();
        }
        return *this;
    }

    ~BinaryExpr() override {  // ← деструктор
        delete left_;
        delete right_;
    }

public:
    Expression* left() const { return left_; }
    Expression* right() const { return right_; }
};

// ============================================================
// Сложение
// ============================================================
class Add : public BinaryExpr {
public:
    Add(const Expression& l, const Expression& r) : BinaryExpr(l, r) {}
    Add(const Add& o) : BinaryExpr(o) {}  // копирующий конструктор

    Int128 eval(const VarMap& v) const override {
        return left()->eval(v) + right()->eval(v);
    }

    Expression* clone() const override {
        return new Add(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << *left() << " + " << *right() << ")";
    }
};

// ============================================================
// Вычитание
// ============================================================
class Subtract : public BinaryExpr {
public:
    Subtract(const Expression& l, const Expression& r) : BinaryExpr(l, r) {}
    Subtract(const Subtract& o) : BinaryExpr(o) {}

    Int128 eval(const VarMap& v) const override {
        return left()->eval(v) - right()->eval(v);
    }

    Expression* clone() const override {
        return new Subtract(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << *left() << " - " << *right() << ")";
    }
};

// ============================================================
// Умножение
// ============================================================
class Multiply : public BinaryExpr {
public:
    Multiply(const Expression& l, const Expression& r) : BinaryExpr(l, r) {}
    Multiply(const Multiply& o) : BinaryExpr(o) {}

    Int128 eval(const VarMap& v) const override {
        return left()->eval(v) * right()->eval(v);
    }

    Expression* clone() const override {
        return new Multiply(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << *left() << " * " << *right() << ")";
    }
};

// ============================================================
// Деление
// ============================================================
class Divide : public BinaryExpr {
public:
    Divide(const Expression& l, const Expression& r) : BinaryExpr(l, r) {}
    Divide(const Divide& o) : BinaryExpr(o) {}

    Int128 eval(const VarMap& v) const override {
        return left()->eval(v) / right()->eval(v);
    }

    Expression* clone() const override {
        return new Divide(*this);
    }

    void print(std::ostream& os) const override {
        os << "(" << *left() << " / " << *right() << ")";
    }
};

// ============================================================
// Свободные операторы
// ============================================================
inline Add      operator+(const Expression& a, const Expression& b) { return Add(a, b); }
inline Subtract operator-(const Expression& a, const Expression& b) { return Subtract(a, b); }
inline Multiply operator*(const Expression& a, const Expression& b) { return Multiply(a, b); }
inline Divide   operator/(const Expression& a, const Expression& b) { return Divide(a, b); }
inline Negate   operator-(const Expression& a)                       { return Negate(a); }

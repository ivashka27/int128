#include <bits/stdc++.h>
using namespace std;

struct Int128 {
    __int128 x;

    Int128() : x(0) {}
    Int128(int64_t v) : x(v) {}

    Int128(string_view s) {
        x = 0;
        bool neg = false;
        int i = 0;
        if (s[0] == '-') {
            neg = true;
            i++;
        }
        for (; i < (int)s.size(); i++) {
            x = x * 10 + (s[i] - '0');
        }
        if (neg) x = -x;
    }

    explicit operator int64_t() const {
        return (int64_t)x;
    }

    explicit operator double() const {
        return (double)x;
    }

    string str() const {
        __int128 t = x;
        if (t == 0) return "0";
        bool neg = false;
        if (t < 0) {
            neg = true;
            t = -t;
        }
        string s;
        while (t) {
            s += char('0' + t % 10);
            t /= 10;
        }
        if (neg) s += '-';
        reverse(s.begin(), s.end());
        return s;
    }

    Int128 operator+(const Int128& o) const { return Int128(x + o.x); }
    Int128 operator-(const Int128& o) const { return Int128(x - o.x); }
    Int128 operator*(const Int128& o) const { return Int128(x * o.x); }
    Int128 operator/(const Int128& o) const { return Int128(x / o.x); }

    Int128& operator+=(const Int128& o) { x += o.x; return *this; }
    Int128& operator-=(const Int128& o) { x -= o.x; return *this; }
    Int128& operator*=(const Int128& o) { x *= o.x; return *this; }
    Int128& operator/=(const Int128& o) { x /= o.x; return *this; }

    Int128 operator-() const { return Int128(-x); }

    bool operator==(const Int128& o) const { return x == o.x; }
    bool operator!=(const Int128& o) const { return x != o.x; }

    friend ostream& operator<<(ostream& out, const Int128& v) {
        return out << v.str();
    }
};

struct Expression {
    virtual ~Expression() {}
    virtual Int128 eval(const map<string, Int128>& m) const = 0;
    virtual Expression* clone() const = 0;
    virtual void print(ostream& o) const = 0;
};

ostream& operator<<(ostream& o, const Expression& e) {
    e.print(o);
    return o;
}

struct Const : Expression {
    Int128 v;
    Const(Int128 x) : v(x) {}

    Int128 eval(const map<string, Int128>&) const override {
        return v;
    }

    Expression* clone() const override {
        return new Const(v);
    }

    void print(ostream& o) const override {
        o << v;
    }
};

struct Variable : Expression {
    string n;
    Variable(string s) : n(s) {}

    Int128 eval(const map<string, Int128>& m) const override {
        return m.at(n);
    }

    Expression* clone() const override {
        return new Variable(n);
    }

    void print(ostream& o) const override {
        o << n;
    }
};

struct Bin : Expression {
    Expression* l, * r;
    Bin(const Expression& a, const Expression& b) {
        l = a.clone();
        r = b.clone();
    }
    ~Bin() { delete l; delete r; }
};

struct Add : Bin {
    using Bin::Bin;
    Int128 eval(const map<string, Int128>& m) const override {
        return l->eval(m) + r->eval(m);
    }
    Expression* clone() const override {
        return new Add(*l, *r);
    }
    void print(ostream& o) const override {
        o << "(" << *l << "+" << *r << ")";
    }
};

struct Sub : Bin {
    using Bin::Bin;
    Int128 eval(const map<string, Int128>& m) const override {
        return l->eval(m) - r->eval(m);
    }
    Expression* clone() const override {
        return new Sub(*l, *r);
    }
    void print(ostream& o) const override {
        o << "(" << *l << "-" << *r << ")";
    }
};

struct Mul : Bin {
    using Bin::Bin;
    Int128 eval(const map<string, Int128>& m) const override {
        return l->eval(m) * r->eval(m);
    }
    Expression* clone() const override {
        return new Mul(*l, *r);
    }
    void print(ostream& o) const override {
        o << "(" << *l << "*" << *r << ")";
    }
};

struct Div : Bin {
    using Bin::Bin;
    Int128 eval(const map<string, Int128>& m) const override {
        return l->eval(m) / r->eval(m);
    }
    Expression* clone() const override {
        return new Div(*l,


            r);
    }
    void print(ostream& o) const override {
        o << "(" << *l << "/" << *r << ")";
    }
};

struct Neg : Expression {
    Expression* e;
    Neg(const Expression& x) { e = x.clone(); }
    ~Neg() { delete e; }

    Int128 eval(const map<string, Int128>& m) const override {
        return -e->eval(m);
    }

    Expression* clone() const override {
        return new Neg(*e);
    }

    void print(ostream& o) const override {
        o << "(-" << *e << ")";
    }
};

Add operator+(const Expression& a, const Expression& b) { return Add(a, b); }
Sub operator-(const Expression& a, const Expression& b) { return Sub(a, b); }
Mul operator*(const Expression& a, const Expression& b) { return Mul(a, b); }
Div operator/(const Expression& a, const Expression& b) { return Div(a, b); }
Neg operator-(const Expression& a) { return Neg(a); }*
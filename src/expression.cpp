#include "expression.h"
#include <stdexcept>

std::ostream& operator<<(std::ostream& os, const Expression& expr) {
    expr.print(os);
    return os;
}

Int128 Const::eval(const std::map<std::string, Int128>&) const { 
    return value; 
}

Expression* Const::clone() const { 
    return new Const(value); 
}

void Const::print(std::ostream& os) const { 
    os << value.str(); 
}

Int128 Variable::eval(const std::map<std::string, Int128>& vars) const { 
    auto it = vars.find(name);
    if (it == vars.end()) {
        throw std::runtime_error("Variable not found: " + name);
    }
    return it->second;
}

Expression* Variable::clone() const { 
    return new Variable(name); 
}

void Variable::print(std::ostream& os) const { 
    os << name; 
}

Int128 Negate::eval(const std::map<std::string, Int128>& vars) const { 
    return -expr->eval(vars); 
}

Expression* Negate::clone() const { 
    return new Negate(*expr); 
}

void Negate::print(std::ostream& os) const { 
    os << "-" << *expr;
}

Int128 Add::eval(const std::map<std::string, Int128>& v) const { 
    return left->eval(v) + right->eval(v); 
}

Expression* Add::clone() const { 
    return new Add(*left, *right); 
}

void Add::print(std::ostream& os) const { 
    os << "(" << *left << " + " << *right << ")"; 
}

Int128 Subtract::eval(const std::map<std::string, Int128>& v) const { 
    return left->eval(v) - right->eval(v); 
}

Expression* Subtract::clone() const { 
    return new Subtract(*left, *right); 
}

void Subtract::print(std::ostream& os) const { 
    os << "(" << *left << " - " << *right << ")"; 
}

Int128 Multiply::eval(const std::map<std::string, Int128>& v) const { 
    return left->eval(v) * right->eval(v); 
}

Expression* Multiply::clone() const { 
    return new Multiply(*left, *right); 
}

void Multiply::print(std::ostream& os) const { 
    os << "(" << *left << " * " << *right << ")"; 
}

Int128 Divide::eval(const std::map<std::string, Int128>& v) const { 
    return left->eval(v) / right->eval(v); 
}

Expression* Divide::clone() const { 
    return new Divide(*left, *right); 
}

void Divide::print(std::ostream& os) const { 
    os << "(" << *left << " / " << *right << ")"; 
}

Add operator+(const Expression& lhs, const Expression& rhs) { 
    return Add(lhs, rhs); 
}

Subtract operator-(const Expression& lhs, const Expression& rhs) { 
    return Subtract(lhs, rhs); 
}

Multiply operator*(const Expression& lhs, const Expression& rhs) { 
    return Multiply(lhs, rhs); 
}

Divide operator/(const Expression& lhs, const Expression& rhs) { 
    return Divide(lhs, rhs); 
}

Negate operator-(const Expression& e) { 
    return Negate(e); 
}
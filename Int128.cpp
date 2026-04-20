#include <string>
#include <unordered_map>
#include <memory>
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <cstdint>

class Int128 {
private:
    uint64_t low_;
    uint64_t high_;

    Int128(uint64_t low, uint64_t high) : low_(low), high_(high) {}

    bool is_negative() const {
        return (high_ & 0x8000000000000000ULL) != 0;
    }

    

public:
    Int128() : low_(0), high_(0) {}

    Int128(int64_t value) {
        if (value >= 0) {
            low_ = static_cast<uint64_t>(value);
            high_ = 0;
        }
        else {
            low_ = static_cast<uint64_t>(value);
            high_ = 0xFFFFFFFFFFFFFFFFULL;
        }
    }

    Int128(std::string_view str) {
        bool negative = false;
        size_t start = 0;

        if (str[0] == '-') {
            negative = true;
            start = 1;
        }

        low_ = 0;
        high_ = 0;

        for (size_t i = start; i < str.size(); ++i) {
            if (str[i] < '0' || str[i] > '9') {
                throw std::invalid_argument("Invalid number string");
            }
            *this = *this * Int128(10) + Int128(static_cast<int64_t>(str[i] - '0'));
        }

        if (negative) {
            *this = -(*this);
        }
    }

    explicit operator int64_t() const {
        return static_cast<int64_t>(low_);
    }

    explicit operator double() const {
        if (high_ == 0 && low_ == 0) return 0.0;

        bool negative = is_negative();
        Int128 abs_val = negative ? -(*this) : *this;

        double result = 0.0;
        result += static_cast<double>(abs_val.high_) * 18446744073709551616.0; // 2^64
        result += static_cast<double>(abs_val.low_);

        return negative ? -result : result;
    }

    std::string str() const {
        if (low_ == 0 && high_ == 0) return "0";

        bool negative = is_negative();
        Int128 abs_val = negative ? -(*this) : *this;

        std::string result;
        Int128 temp = abs_val;
        Int128 ten(10);

        while (temp != Int128(0)) {
            Int128 remainder = temp % ten;
            char digit = static_cast<char>(static_cast<int64_t>(remainder) + '0');
            result.push_back(digit);
            temp = temp / ten;
        }

        if (negative) {
            result.push_back('-');
        }

        std::reverse(result.begin(), result.end());
        return result;
    }

    Int128 operator+(const Int128& other) const {
        uint64_t new_low = low_ + other.low_;
        uint64_t new_high = high_ + other.high_ + (new_low < low_ ? 1 : 0);
        return Int128(new_low, new_high);
    }

    Int128& operator+=(const Int128& other) {
        *this = *this + other;
        return *this;
    }

    Int128 operator-(const Int128& other) const {
        return *this + (-other);
    }

    Int128& operator-=(const Int128& other) {
        *this = *this - other;
        return *this;
    }

    Int128 operator*(const Int128& other) const {
        uint64_t a_low = low_ & 0xFFFFFFFF;
        uint64_t a_high = low_ >> 32;
        uint64_t b_low = other.low_ & 0xFFFFFFFF;
        uint64_t b_high = other.low_ >> 32;

        uint64_t c0 = a_low * b_low;
        uint64_t c1 = a_low * b_high;
        uint64_t c2 = a_high * b_low;
        uint64_t c3 = a_high * b_high;

        uint64_t low = c0 + ((c1 + c2) << 32);
        uint64_t carry = (c0 >> 32) + (c1 >> 32) + (c2 >> 32) + c3 +
            ((c1 + c2) >> 32) + ((low < c0) ? 1 : 0);

        uint64_t high = carry + high_ * other.low_ + low_ * other.high_ + high_ * other.high_;

        return Int128(low, high);
    }

    Int128& operator*=(const Int128& other) {
        *this = *this * other;
        return *this;
    }

    Int128 operator/(const Int128& other) const {
        if (other == Int128(0)) {
            throw std::runtime_error("Division by zero");
        }

        bool negative = (is_negative() != other.is_negative());
        Int128 dividend = is_negative() ? -(*this) : *this;
        Int128 divisor = other.is_negative() ? -other : other;

        if (dividend < divisor) {
            return Int128(0);
        }

        Int128 quotient(0);
        Int128 remainder(0);

        for (int i = 127; i >= 0; --i) {
            remainder = remainder << 1;
            remainder = remainder + ((dividend >> i) & Int128(1));

            if (remainder >= divisor) {
                remainder = remainder - divisor;
                quotient = quotient + (Int128(1) << i);
            }
        }

        return negative ? -quotient : quotient;
    }

    Int128& operator/=(const Int128& other) {
        *this = *this / other;
        return *this;
    }

    Int128 operator-() const {
        if (low_ == 0 && high_ == 0) return Int128(0);
        return Int128(~low_ + 1, ~high_ + (low_ == 0 ? 1 : 0));
    }

    bool operator==(const Int128& other) const {
        return low_ == other.low_ && high_ == other.high_;
    }

    bool operator!=(const Int128& other) const {
        return !(*this == other);
    }

    bool operator<(const Int128& other) const {
        if (high_ == other.high_) {
            return low_ < other.low_;
        }
        return high_ < other.high_;
    }

    bool operator>=(const Int128& other) const {
        return !(*this < other);
    }

    Int128 operator<<(int shift) const {
        if (shift == 0) return *this;
        if (shift >= 128) return Int128(0, 0);

        uint64_t new_low, new_high;
        if (shift < 64) {
            new_low = low_ << shift;
            new_high = (high_ << shift) | (low_ >> (64 - shift));
        }
        else {
            new_low = 0;
            new_high = low_ << (shift - 64);
        }
        return Int128(new_low, new_high);
    }

    Int128 operator>>(int shift) const {
        if (shift == 0) return *this;
        if (shift >= 128) return Int128(0, 0);

        uint64_t new_low, new_high;
        if (shift < 64) {
            new_low = (low_ >> shift) | (high_ << (64 - shift));
            new_high = high_ >> shift;
        }
        else {
            new_low = high_ >> (shift - 64);
            new_high = 0;
        }
        return Int128(new_low, new_high);
    }

    Int128 operator%(const Int128& other) const {
        return *this - (*this / other) * other;
    }

    friend std::ostream& operator<<(std::ostream& os, const Int128& value) {
        os << value.str();
        return os;
    }
};

inline Int128 operator+(int64_t lhs, const Int128& rhs) {
    return Int128(lhs) + rhs;
}

inline Int128 operator-(int64_t lhs, const Int128& rhs) {
    return Int128(lhs) - rhs;
}

inline Int128 operator*(int64_t lhs, const Int128& rhs) {
    return Int128(lhs) * rhs;
}

inline Int128 operator/(int64_t lhs, const Int128& rhs) {
    return Int128(lhs) / rhs;
}





class Expression {
public:
    virtual ~Expression() = default;
    virtual Int128 eval(const std::unordered_map<std::string, Int128>& variables) const = 0;
    virtual std::unique_ptr<Expression> clone() const = 0;
    virtual std::string to_string() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Expression& expr) {
        os << expr.to_string();
        return os;
    }
};

class Const : public Expression {
private:
    Int128 value_;

public:
    explicit Const(const Int128& value) : value_(value) {}

    Int128 eval(const std::unordered_map<std::string, Int128>&) const override {
        return value_;
    }

    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Const>(*this);
    }

    std::string to_string() const override {
        return value_.str();
    }
};

class Variable : public Expression {
private:
    std::string name_;

public:
    explicit Variable(const std::string& name) : name_(name) {}

    Int128 eval(const std::unordered_map<std::string, Int128>& variables) const override {
        return variables.at(name_);
    }

    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Variable>(*this);
    }

    std::string to_string() const override {
        return name_;
    }
};

class Negate : public Expression {
private:
    std::unique_ptr<Expression> expr_;

public:
    explicit Negate(std::unique_ptr<Expression> expr) : expr_(std::move(expr)) {}

    Negate(const Expression& expr) : expr_(expr.clone()) {}

    Int128 eval(const std::unordered_map<std::string, Int128>& variables) const override {
        return -expr_->eval(variables);
    }

    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Negate>(expr_->clone());
    }

    std::string to_string() const override {
        return "(-" + expr_->to_string() + ")";
    }
};

class Add : public Expression {
private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;

public:
    Add(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {
    }

    Add(const Expression& left, const Expression& right)
        : left_(left.clone()), right_(right.clone()) {
    }

    Int128 eval(const std::unordered_map<std::string, Int128>& variables) const override {
        return left_->eval(variables) + right_->eval(variables);
    }

    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Add>(left_->clone(), right_->clone());
    }

    std::string to_string() const override {
        return "(" + left_->to_string() + " + " + right_->to_string() + ")";
    }
};

class Subtract : public Expression {
private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;

public:
    Subtract(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {
    }

    Subtract(const Expression& left, const Expression& right)
        : left_(left.clone()), right_(right.clone()) {
    }

    Int128 eval(const std::unordered_map<std::string, Int128>& variables) const override {
        return left_->eval(variables) - right_->eval(variables);
    }

    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Subtract>(left_->clone(), right_->clone());
    }

    std::string to_string() const override {
        return "(" + left_->to_string() + " - " + right_->to_string() + ")";
    }
};

class Multiply : public Expression {
private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;

public:
    Multiply(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {
    }

    Multiply(const Expression& left, const Expression& right)
        : left_(left.clone()), right_(right.clone()) {
    }

    Int128 eval(const std::unordered_map<std::string, Int128>& variables) const override {
        return left_->eval(variables) * right_->eval(variables);
    }

    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Multiply>(left_->clone(), right_->clone());
    }

    std::string to_string() const override {
        return "(" + left_->to_string() + " * " + right_->to_string() + ")";
    }
};

class Divide : public Expression {
private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;

public:
    Divide(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {
    }

    Divide(const Expression& left, const Expression& right)
        : left_(left.clone()), right_(right.clone()) {
    }

    Int128 eval(const std::unordered_map<std::string, Int128>& variables) const override {
        return left_->eval(variables) / right_->eval(variables);
    }

    std::unique_ptr<Expression> clone() const override {
        return std::make_unique<Divide>(left_->clone(), right_->clone());
    }

    std::string to_string() const override {
        return "(" + left_->to_string() + " / " + right_->to_string() + ")";
    }
};

inline std::unique_ptr<Expression> operator-(std::unique_ptr<Expression> expr) {
    return std::make_unique<Negate>(std::move(expr));
}

inline std::unique_ptr<Expression> operator+(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) {
    return std::make_unique<Add>(std::move(left), std::move(right));
}

inline std::unique_ptr<Expression> operator-(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) {
    return std::make_unique<Subtract>(std::move(left), std::move(right));
}

inline std::unique_ptr<Expression> operator*(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) {
    return std::make_unique<Multiply>(std::move(left), std::move(right));
}

inline std::unique_ptr<Expression> operator/(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) {
    return std::make_unique<Divide>(std::move(left), std::move(right));
}

inline std::unique_ptr<Expression> operator+(const Int128& left, const Expression& right) {
    return std::make_unique<Add>(std::make_unique<Const>(left), right.clone());
}

inline std::unique_ptr<Expression> operator+(const Expression& left, const Int128& right) {
    return std::make_unique<Add>(left.clone(), std::make_unique<Const>(right));
}

inline std::unique_ptr<Expression> operator-(const Int128& left, const Expression& right) {
    return std::make_unique<Subtract>(std::make_unique<Const>(left), right.clone());
}

inline std::unique_ptr<Expression> operator-(const Expression& left, const Int128& right) {
    return std::make_unique<Subtract>(left.clone(), std::make_unique<Const>(right));
}

inline std::unique_ptr<Expression> operator*(const Int128& left, const Expression& right) {
    return std::make_unique<Multiply>(std::make_unique<Const>(left), right.clone());
}

inline std::unique_ptr<Expression> operator*(const Expression& left, const Int128& right) {
    return std::make_unique<Multiply>(left.clone(), std::make_unique<Const>(right));
}

inline std::unique_ptr<Expression> operator/(const Int128& left, const Expression& right) {
    return std::make_unique<Divide>(std::make_unique<Const>(left), right.clone());
}

inline std::unique_ptr<Expression> operator/(const Expression& left, const Int128& right) {
    return std::make_unique<Divide>(left.clone(), std::make_unique<Const>(right));
}

inline std::unique_ptr<Expression> operator+(const char* left, const Expression& right) {
    return std::make_unique<Add>(std::make_unique<Variable>(left), right.clone());
}

inline std::unique_ptr<Expression> operator+(const Expression& left, const char* right) {
    return std::make_unique<Add>(left.clone(), std::make_unique<Variable>(right));
}

inline std::unique_ptr<Expression> operator-(const char* left, const Expression& right) {
    return std::make_unique<Subtract>(std::make_unique<Variable>(left), right.clone());
}

inline std::unique_ptr<Expression> operator-(const Expression& left, const char* right) {
    return std::make_unique<Subtract>(left.clone(), std::make_unique<Variable>(right));
}

inline std::unique_ptr<Expression> operator*(const char* left, const Expression& right) {
    return std::make_unique<Multiply>(std::make_unique<Variable>(left), right.clone());
}

inline std::unique_ptr<Expression> operator*(const Expression& left, const char* right) {
    return std::make_unique<Multiply>(left.clone(), std::make_unique<Variable>(right));
}

inline std::unique_ptr<Expression> operator/(const char* left, const Expression& right) {
    return std::make_unique<Divide>(std::make_unique<Variable>(left), right.clone());
}

inline std::unique_ptr<Expression> operator/(const Expression& left, const char* right) {
    return std::make_unique<Divide>(left.clone(), std::make_unique<Variable>(right));
}
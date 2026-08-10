#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>
#include <string_view>

class Int128 {
public:
    Int128();
    Int128(int64_t value);
    explicit Int128(std::string_view value);
    Int128(uint64_t low, uint64_t high, bool negative = false);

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

    friend std::ostream& operator<<(std::ostream& out, const Int128& value);

private:
    uint64_t low_;
    uint64_t high_;
    bool negative_;

    // Вспомогательные методы для работы с абсолютным значением
    int CompareMagnitude(const Int128& other) const;       // сравнение |this| и |other|
    void AddMagnitude(const Int128& other);                // |this| += |other|
    void SubtractMagnitude(const Int128& other);           // |this| -= |other| (предполагает |this| >= |other|)
    void MultiplyMagnitude(const Int128& other, uint64_t& res_high, uint64_t& res_low) const;
    void DivideMagnitude(const Int128& divisor, Int128& quotient, Int128& remainder) const;

    void NormalizeZero();                                  // убирает -0
    bool IsZero() const;
    void ClampToRange();                                   // ограничивает значением по модулю
};

using int128 = Int128;
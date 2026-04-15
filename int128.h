#include <algorithm>
#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>

// Знаковое 128-битное целое в дополнении до двух.
// Диапазон: [-2^127, 2^127 - 1].
// Представление: value = hi_ * 2^64 + lo_  (lo_ — беззнаковая часть).
class Int128 {
    int64_t  hi_;   // старшие 64 бита (знаковые)
    uint64_t lo_;   // младшие 64 бита (беззнаковые)

    // Приватный конструктор из «сырых» частей
    constexpr Int128(int64_t hi, uint64_t lo) noexcept : hi_(hi), lo_(lo) {}

    // ---- Вспомогательные методы ----

    bool isNeg() const noexcept { return hi_ < 0; }

    // Логический (беззнаковый) сдвиг влево на 1 бит
    Int128 ushl1() const noexcept {
        uint64_t new_hi = (static_cast<uint64_t>(hi_) << 1) | (lo_ >> 63);
        return Int128(static_cast<int64_t>(new_hi), lo_ << 1);
    }

    // Бит n (0 = LSB) в беззнаковой интерпретации числа
    int ubit(int n) const noexcept {
        if (n < 64)
            return static_cast<int>((lo_ >> n) & 1u);
        return static_cast<int>((static_cast<uint64_t>(hi_) >> (n - 64)) & 1u);
    }

    // Копия с установленным битом n (беззнаковая интерпретация)
    Int128 usetBit(int n) const noexcept {
        if (n < 64)
            return Int128(hi_, lo_ | (1ULL << n));
        return Int128(hi_ | static_cast<int64_t>(1ULL << (n - 64)), lo_);
    }

    // Беззнаковое сравнение (hi_ и lo_ трактуются как uint64_t)
    bool ult(const Int128& o) const noexcept {
        uint64_t ah = static_cast<uint64_t>(hi_);
        uint64_t bh = static_cast<uint64_t>(o.hi_);
        return (ah != bh) ? (ah < bh) : (lo_ < o.lo_);
    }
    bool ugeq(const Int128& o) const noexcept { return !ult(o); }

    // Беззнаковое умножение 64×64 → 128. Возвращает {старшие 64, младшие 64}.
    static std::pair<uint64_t, uint64_t> mul64(uint64_t a, uint64_t b) noexcept {
        uint64_t a0 = a & 0xFFFFFFFFu, a1 = a >> 32;
        uint64_t b0 = b & 0xFFFFFFFFu, b1 = b >> 32;
        uint64_t p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
        uint64_t mid = (p00 >> 32) + (p01 & 0xFFFFFFFFu) + (p10 & 0xFFFFFFFFu);
        return {p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32),
                (p00 & 0xFFFFFFFFu) | (mid << 32)};
    }

    // Беззнаковое деление с остатком (оба аргумента должны быть неотрицательны).
    // Алгоритм: поразрядное двоичное длинное деление.
    static std::pair<Int128, Int128> udivmod(Int128 a, const Int128& b) noexcept {
        Int128 q(0LL), r(0LL);
        for (int i = 127; i >= 0; --i) {
            r = r.ushl1();
            if (a.ubit(i))
                r = Int128(r.hi_, r.lo_ | 1u); // вдвинуть очередной бит делимого
            if (r.ugeq(b)) {
                r = r - b;
                q = q.usetBit(i);
            }
        }
        return {q, r};
    }

public:
    // ---- Конструкторы ----

    constexpr Int128() noexcept : hi_(0), lo_(0) {}

    // От int64_t: знаковое расширение в старшие биты
    constexpr Int128(int64_t v) noexcept
        : hi_(v >> 63), lo_(static_cast<uint64_t>(v)) {}

    // От строкового представления в десятичной системе (допустим ведущий «-»)
    Int128(std::string_view s) : Int128() {
        if (s.empty()) return;
        bool neg = (s[0] == '-');
        for (size_t i = neg ? 1 : 0; i < s.size(); ++i)
            *this = *this * Int128(10LL) + Int128(static_cast<int64_t>(s[i] - '0'));
        if (neg) *this = -*this;
    }

    // ---- Явные приведения ----

    // Усечение до младших 64 бит (переинтерпретация как знакового)
    explicit operator int64_t() const noexcept {
        return static_cast<int64_t>(lo_);
    }

    // Приближённое приведение к double
    explicit operator double() const noexcept {
        constexpr double kTwo64 = 1.8446744073709551616e19; // 2^64
        return static_cast<double>(hi_) * kTwo64 + static_cast<double>(lo_);
    }

    // ---- Перевод в строку ----

    std::string str() const {
        if (hi_ == 0 && lo_ == 0u)
            return "0";

        bool neg = isNeg();
        Int128 val = neg ? -*this : *this; // val > 0 гарантировано

        std::string result;
        const Int128 ten(10LL);
        while (val != Int128(0LL)) {
            auto [q, r] = udivmod(val, ten);
            result += static_cast<char>('0' + static_cast<int>(static_cast<int64_t>(r)));
            val = q;
        }
        if (neg) result += '-';
        std::reverse(result.begin(), result.end());
        return result;
    }

    // ---- Арифметические операторы ----

    // Унарный минус: отрицание в дополнении до двух
    Int128 operator-() const noexcept {
        uint64_t lo    = ~lo_ + 1u;
        uint64_t carry = (lo_ == 0u) ? 1u : 0u;
        uint64_t hi    = ~static_cast<uint64_t>(hi_) + carry;
        return Int128(static_cast<int64_t>(hi), lo);
    }

    // Сложение (через беззнаковую арифметику во избежание UB знакового переполнения)
    Int128 operator+(const Int128& o) const noexcept {
        uint64_t lo    = lo_ + o.lo_;
        uint64_t carry = (lo < lo_) ? 1u : 0u;
        uint64_t hi    = static_cast<uint64_t>(hi_)
                       + static_cast<uint64_t>(o.hi_) + carry;
        return Int128(static_cast<int64_t>(hi), lo);
    }
    Int128& operator+=(const Int128& o) noexcept { return *this = *this + o; }

    Int128 operator-(const Int128& o) const noexcept { return *this + (-o); }
    Int128& operator-=(const Int128& o) noexcept { return *this = *this - o; }

    // Умножение: работаем с модулями, знак фиксируем в конце
    Int128 operator*(const Int128& o) const noexcept {
        bool neg = isNeg() ^ o.isNeg();
        Int128 a = isNeg() ? -*this : *this;
        Int128 b = o.isNeg() ?     -o :     o;
        // a, b >= 0, поэтому hi_ безопасно приводить к uint64_t
        auto [mhi, mlo] = mul64(a.lo_, b.lo_);
        uint64_t rhi = mhi
                     + static_cast<uint64_t>(a.hi_) * b.lo_
                     + a.lo_ * static_cast<uint64_t>(b.hi_);
        Int128 result(static_cast<int64_t>(rhi), mlo);
        return neg ? -result : result;
    }
    Int128& operator*=(const Int128& o) noexcept { return *this = *this * o; }

    // Деление: усечение к нулю (семантика стандарта C++)
    Int128 operator/(const Int128& o) const noexcept {
        bool neg = isNeg() ^ o.isNeg();
        Int128 a = isNeg() ? -*this : *this;
        Int128 b = o.isNeg() ?     -o :     o;
        auto [q, r] = udivmod(a, b);
        (void)r;
        return neg ? -q : q;
    }
    Int128& operator/=(const Int128& o) noexcept { return *this = *this / o; }

    // ---- Сравнение ----

    bool operator==(const Int128& o) const noexcept {
        return hi_ == o.hi_ && lo_ == o.lo_;
    }
    bool operator!=(const Int128& o) const noexcept { return !(*this == o); }

    // Знаковое сравнение: hi_ сравниваются как int64_t, lo_ — как uint64_t
    bool operator<(const Int128& o) const noexcept {
        return (hi_ != o.hi_) ? (hi_ < o.hi_) : (lo_ < o.lo_);
    }
    bool operator<=(const Int128& o) const noexcept { return !(o < *this); }
    bool operator>(const Int128& o) const noexcept  { return o < *this; }
    bool operator>=(const Int128& o) const noexcept { return !(*this < o); }

    // ---- Вывод в поток ----

    friend std::ostream& operator<<(std::ostream& os, const Int128& v) {
        return os << v.str();
    }
};

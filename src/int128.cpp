#include "int128.hpp"

#include <algorithm>
#include <limits>
#include <cctype>
#include <climits>
#include <stdexcept>

// ========== Вспомогательные константы ==========
// Максимальное абсолютное значение для положительных чисел: 2^127 - 1
constexpr uint64_t kMaxPosHigh = 0x7FFFFFFFFFFFFFFFULL;
constexpr uint64_t kMaxPosLow  = 0xFFFFFFFFFFFFFFFFULL;
// Максимальное абсолютное значение для отрицательных чисел: 2^127
constexpr uint64_t kMaxNegHigh = 0x8000000000000000ULL;
constexpr uint64_t kMaxNegLow  = 0x0000000000000000ULL;

// ========== Реализация Int128 ==========

Int128::Int128() : low_(0), high_(0), negative_(false) {}

Int128::Int128(int64_t value) : low_(0), high_(0), negative_(value < 0) {
    if (value == INT64_MIN) {
        // -2^63
        low_ = 0;
        high_ = 0x8000000000000000ULL;
        return;
    }
    uint64_t abs_val = value < 0 ? static_cast<uint64_t>(-value) : static_cast<uint64_t>(value);
    low_ = abs_val;
    high_ = 0;
    NormalizeZero();
}

Int128::Int128(uint64_t low, uint64_t high, bool negative)
    : low_(low), high_(high), negative_(negative) {
    NormalizeZero();
    ClampToRange();
}

Int128::Int128(std::string_view value) : low_(0), high_(0), negative_(false) {
    if (value.empty()) return;

    size_t pos = 0;
    if (value.front() == '-') {
        negative_ = true;
        pos = 1;
    } else if (value.front() == '+') {
        pos = 1;
    }

    // Умножаем текущее значение на 10 и добавляем цифру, используя high/low
    uint64_t temp_high = 0;
    uint64_t temp_low  = 0;

    for (; pos < value.size(); ++pos) {
        char c = value[pos];
        if (c < '0' || c > '9') continue;
        uint64_t digit = static_cast<uint64_t>(c - '0');

        // Умножение на 10: (temp_high, temp_low) * 10
        uint64_t new_low = temp_low * 10;
        uint64_t carry = 0;
        if (temp_low > UINT64_MAX / 10) {
            carry = temp_low / (UINT64_MAX / 10);
        }
        uint64_t new_high = temp_high * 10 + carry;

        // Прибавляем цифру
        temp_low = new_low + digit;
        if (temp_low < new_low) {
            ++new_high;
        }
        temp_high = new_high;
    }

    low_  = temp_low;
    high_ = temp_high;
    ClampToRange();
    NormalizeZero();
}

void Int128::NormalizeZero() {
    if (low_ == 0 && high_ == 0) {
        negative_ = false;
    }
}

bool Int128::IsZero() const {
    return low_ == 0 && high_ == 0;
}

void Int128::ClampToRange() {
    if (negative_) {
        if (high_ > kMaxNegHigh || (high_ == kMaxNegHigh && low_ > kMaxNegLow)) {
            high_ = kMaxNegHigh;
            low_  = kMaxNegLow;
        }
    } else {
        if (high_ > kMaxPosHigh || (high_ == kMaxPosHigh && low_ > kMaxPosLow)) {
            high_ = kMaxPosHigh;
            low_  = kMaxPosLow;
        }
    }
}

int Int128::CompareMagnitude(const Int128& other) const {
    if (high_ != other.high_) return high_ < other.high_ ? -1 : 1;
    if (low_  != other.low_)  return low_  < other.low_  ? -1 : 1;
    return 0;
}

void Int128::AddMagnitude(const Int128& other) {
    uint64_t sum_low = low_ + other.low_;
    uint64_t carry = (sum_low < low_) ? 1 : 0;
    uint64_t sum_high = high_ + other.high_ + carry;
    low_  = sum_low;
    high_ = sum_high;
}

void Int128::SubtractMagnitude(const Int128& other) {
    uint64_t diff_low = low_ - other.low_;
    uint64_t borrow = (low_ < other.low_) ? 1 : 0;
    uint64_t diff_high = high_ - other.high_ - borrow;
    low_  = diff_low;
    high_ = diff_high;
}

void Int128::MultiplyMagnitude(const Int128& other, uint64_t& res_high, uint64_t& res_low) const {
    // Разбиваем на 32-битные половинки
    uint64_t a0 = low_ & 0xFFFFFFFF;
    uint64_t a1 = low_ >> 32;
    uint64_t a2 = high_ & 0xFFFFFFFF;
    uint64_t a3 = high_ >> 32;

    uint64_t b0 = other.low_ & 0xFFFFFFFF;
    uint64_t b1 = other.low_ >> 32;
    uint64_t b2 = other.high_ & 0xFFFFFFFF;
    uint64_t b3 = other.high_ >> 32;

    // Вычисляем частичные произведения
    uint64_t r0 = a0 * b0;
    uint64_t r1 = a0 * b1 + a1 * b0;
    uint64_t r2 = a0 * b2 + a1 * b1 + a2 * b0;
    uint64_t r3 = a0 * b3 + a1 * b2 + a2 * b1 + a3 * b0;
    uint64_t r4 = a1 * b3 + a2 * b2 + a3 * b1;
    uint64_t r5 = a2 * b3 + a3 * b2;
    uint64_t r6 = a3 * b3;

    // Теперь собираем результат в 128 бит (младшие 128 бит 256-битного произведения)
    // Используем 64-битный аккумулятор с переносами
    uint64_t low_part = r0;
    uint64_t high_part = (r1 << 32) + (r0 >> 32);
    uint64_t carry = (high_part < (r1 << 32)) ? 1 : 0;

    // Добавляем r2 (сдвиг 32)
    high_part += (r2 << 32);
    carry += (high_part < (r2 << 32)) ? 1 : 0;

    // Добавляем r3 (без сдвига)
    high_part += r3;
    carry += (high_part < r3) ? 1 : 0;

    // Добавляем r4 (сдвиг 32)
    high_part += (r4 << 32);
    carry += (high_part < (r4 << 32)) ? 1 : 0;

    // Добавляем r5 (сдвиг 32)
    high_part += (r5 << 32);
    carry += (high_part < (r5 << 32)) ? 1 : 0;

    // Добавляем r6 (без сдвига)
    high_part += r6;
    // Переносы выше 128 бит игнорируем (отбрасываем старшие биты)

    res_low  = low_part;
    res_high = high_part;
}

void Int128::DivideMagnitude(const Int128& divisor, Int128& quotient, Int128& remainder) const {
    // Бинарное деление (поразрядное) для 128-битных чисел
    quotient = Int128(0);
    remainder = Int128(0);

    Int128 dividend = *this;   // копия модуля
    Int128 div = divisor;      // копия модуля делителя

    // Проходим по битам от старшего к младшему
    for (int i = 127; i >= 0; --i) {
        // remainder <<= 1
        uint64_t rem_high = remainder.high_;
        uint64_t rem_low  = remainder.low_;
        uint64_t new_rem_low = rem_low << 1;
        uint64_t new_rem_high = (rem_high << 1) | (rem_low >> 63);
        remainder.low_ = new_rem_low;
        remainder.high_ = new_rem_high;

        // Взять i-й бит делимого и добавить в младший бит остатка
        uint64_t bit;
        if (i >= 64) {
            bit = (dividend.high_ >> (i - 64)) & 1;
        } else {
            bit = (dividend.low_ >> i) & 1;
        }
        if (bit) {
            remainder.low_ |= 1;
        }

        // Если остаток >= делитель, вычитаем и устанавливаем бит частного
        if (remainder.CompareMagnitude(div) >= 0) {
            remainder.SubtractMagnitude(div);
            if (i >= 64) {
                quotient.high_ |= (1ULL << (i - 64));
            } else {
                quotient.low_ |= (1ULL << i);
            }
        }
    }
    quotient.NormalizeZero();
    remainder.NormalizeZero();
}

Int128::operator int64_t() const {
    if (IsZero()) return 0;
    if (negative_) {
        if (high_ == 0 && low_ <= 0x8000000000000000ULL) {
            if (low_ == 0x8000000000000000ULL) return INT64_MIN;
            return -static_cast<int64_t>(low_);
        }
        return INT64_MIN;
    } else {
        if (high_ == 0 && low_ <= INT64_MAX) {
            return static_cast<int64_t>(low_);
        }
        return INT64_MAX;
    }
}

Int128::operator double() const {
    double factor = static_cast<double>(UINT64_MAX) + 1.0;
    double value = static_cast<double>(high_) * factor + static_cast<double>(low_);
    return negative_ ? -value : value;
}

std::string Int128::str() const {
    if (IsZero()) return "0";

    // Работаем с копией модуля
    uint64_t temp_high = high_;
    uint64_t temp_low  = low_;
    bool is_neg = negative_;

    std::string digits;
    while (temp_high != 0 || temp_low != 0) {
        // Делим (temp_high, temp_low) на 10, получаем остаток
        uint64_t remainder = 0;
        uint64_t new_high = temp_high / 10;
        remainder = temp_high % 10;

        // Объединяем remainder с temp_low (как 128-битное число)
        uint64_t low_part = temp_low;
        // Вычисляем new_low и новый remainder
        // Используем деление 64-битного числа, составленного из двух частей
        // (remainder << 64) + low_part
        // Но у нас нет 128-битного типа, поэтому разбиваем на 32-битные
        uint64_t r = remainder;
        uint64_t low_high = (r << 32) | (low_part >> 32);
        uint64_t low_low  = low_part & 0xFFFFFFFF;

        uint64_t q_high = low_high / 10;
        remainder = low_high % 10;
        uint64_t q_low = ((remainder << 32) | low_low) / 10;
        remainder = ((remainder << 32) | low_low) % 10;

        uint64_t new_low = (q_high << 32) | q_low;

        digits.push_back(static_cast<char>('0' + remainder));
        temp_high = new_high;
        temp_low  = new_low;
    }

    std::reverse(digits.begin(), digits.end());
    if (is_neg) digits.insert(digits.begin(), '-');
    return digits;
}

Int128 Int128::operator-() const {
    if (IsZero()) return *this;
    return Int128(low_, high_, !negative_);
}

Int128& Int128::operator+=(const Int128& other) {
    if (negative_ == other.negative_) {
        // Одинаковые знаки: складываем модули
        AddMagnitude(other);
        ClampToRange();
    } else {
        // Разные знаки: вычитаем модули
        int cmp = CompareMagnitude(other);
        if (cmp > 0) {
            SubtractMagnitude(other);
            // знак остаётся текущим
        } else if (cmp < 0) {
            Int128 tmp = other;
            tmp.SubtractMagnitude(*this);
            low_  = tmp.low_;
            high_ = tmp.high_;
            negative_ = other.negative_;
        } else {
            // равны по модулю -> результат 0
            low_ = high_ = 0;
            negative_ = false;
        }
        ClampToRange();
    }
    NormalizeZero();
    return *this;
}

Int128& Int128::operator-=(const Int128& other) {
    return *this += (-other);
}

Int128& Int128::operator*=(const Int128& other) {
    uint64_t res_high, res_low;
    MultiplyMagnitude(other, res_high, res_low);
    low_  = res_low;
    high_ = res_high;
    negative_ = negative_ != other.negative_;
    ClampToRange();
    NormalizeZero();
    return *this;
}

Int128& Int128::operator/=(const Int128& other) {
    if (other.IsZero()) {
        // деление на ноль – ничего не делаем (по заданию обработка не требуется)
        return *this;
    }
    Int128 quotient, remainder;
    DivideMagnitude(other, quotient, remainder);
    quotient.negative_ = negative_ != other.negative_;
    *this = quotient;
    NormalizeZero();
    return *this;
}

Int128 operator+(Int128 lhs, const Int128& rhs) {
    lhs += rhs;
    return lhs;
}

Int128 operator-(Int128 lhs, const Int128& rhs) {
    lhs -= rhs;
    return lhs;
}

Int128 operator*(Int128 lhs, const Int128& rhs) {
    lhs *= rhs;
    return lhs;
}

Int128 operator/(Int128 lhs, const Int128& rhs) {
    lhs /= rhs;
    return lhs;
}

bool operator==(const Int128& lhs, const Int128& rhs) {
    return lhs.low_ == rhs.low_ && lhs.high_ == rhs.high_ && lhs.negative_ == rhs.negative_;
}

bool operator!=(const Int128& lhs, const Int128& rhs) {
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& out, const Int128& value) {
    out << value.str();
    return out;
}
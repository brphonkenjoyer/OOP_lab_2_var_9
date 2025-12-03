#include "eleven.hpp"
#include <algorithm> // std::max

// ================= вспомогательные =====================

unsigned char Eleven::char_to_digit(char c)
{
    if (c >= '0' && c <= '9')
        return static_cast<unsigned char>(c - '0');
    if (c == 'A' || c == 'a')
        return 10;

    throw std::invalid_argument("Bad digit for base 11");
}

char Eleven::digit_to_char(unsigned char d)
{
    if (d <= 9)  return static_cast<char>('0' + d);
    if (d == 10) return 'A';

    throw std::invalid_argument("Digit out of range for base 11");
}

void Eleven::trim_leading_zeros()
{
    if (size_ == 0) return;

    std::size_t last_non_zero = size_;
    while (last_non_zero > 0 && digits_[last_non_zero - 1] == 0)
        --last_non_zero;

    if (last_non_zero == 0) {
        // число == 0 -> оставляем один ноль
        if (size_ == 1) return;
        delete[] digits_;
        size_   = 1;
        digits_ = new unsigned char[1]{0};
    } else if (last_non_zero < size_) {
        unsigned char* tmp = new unsigned char[last_non_zero];
        for (std::size_t i = 0; i < last_non_zero; ++i)
            tmp[i] = digits_[i];

        delete[] digits_;
        digits_ = tmp;
        size_   = last_non_zero;
    }
}

int Eleven::compare(const Eleven& other) const
{
    // сначала по длине
    if (size_ < other.size_) return -1;
    if (size_ > other.size_) return 1;

    // длина одинакова – сравниваем с конца (старшая цифра)
    for (std::size_t i = 0; i < size_; ++i) {
        unsigned char d1 = digits_[size_ - 1 - i];
        unsigned char d2 = other.digits_[other.size_ - 1 - i];
        if (d1 < d2) return -1;
        if (d1 > d2) return 1;
    }
    return 0;
}

// ================= конструкторы / деструктор =================

Eleven::Eleven()
    : size_(1), digits_(new unsigned char[1]{0})  // число 0
{}

Eleven::Eleven(const std::string& str)
    : size_(0), digits_(nullptr)
{
    if (str.empty())
        throw std::invalid_argument("Empty string");

    size_   = str.size();
    digits_ = new unsigned char[size_];

    // записываем в перевёрнутом порядке: младшая цифра в индексе 0
    for (std::size_t i = 0; i < size_; ++i) {
        char c = str[str.size() - 1 - i];
        digits_[i] = char_to_digit(c);
    }

    trim_leading_zeros();
}

Eleven::Eleven(std::size_t size, unsigned char digit)
    : size_(0), digits_(nullptr)
{
    if (digit > 10)
        throw std::invalid_argument("Digit must be 0..10 for base 11");

    if (size == 0) {
        // пусть пустой размер считается нулём
        size_   = 1;
        digits_ = new unsigned char[1]{0};
        return;
    }

    size_   = size;
    digits_ = new unsigned char[size_];
    for (std::size_t i = 0; i < size_; ++i)
        digits_[i] = digit;

    trim_leading_zeros();
}

Eleven::Eleven(std::initializer_list<unsigned char> list)
    : size_(list.size()), digits_(nullptr)
{
    if (size_ == 0) {
        size_   = 1;
        digits_ = new unsigned char[1]{0};
        return;
    }

    digits_ = new unsigned char[size_];
    std::size_t i = 0;
    for (unsigned char d : list) {
        if (d > 10)
            throw std::invalid_argument("Digit must be 0..10 for base 11");
        digits_[i++] = d; // тут порядок "как есть": {5,10} -> младшая=5, старшая=10
    }

    trim_leading_zeros();
}

Eleven::Eleven(const Eleven& other)
    : size_(other.size_), digits_(nullptr)
{
    digits_ = new unsigned char[size_];
    for (std::size_t i = 0; i < size_; ++i)
        digits_[i] = other.digits_[i];
}

Eleven::Eleven(Eleven&& other) noexcept
    : size_(other.size_), digits_(other.digits_)
{
    other.size_   = 0;
    other.digits_ = nullptr;
}

Eleven::~Eleven() noexcept
{
    delete[] digits_;
}

Eleven& Eleven::operator=(const Eleven& other)
{
    if (this == &other) return *this;

    Eleven tmp(other);   // копия
    // swap руками
    std::swap(size_,   tmp.size_);
    std::swap(digits_, tmp.digits_);
    return *this;
}

Eleven& Eleven::operator=(Eleven&& other) noexcept
{
    if (this == &other) return *this;

    delete[] digits_;
    size_   = other.size_;
    digits_ = other.digits_;

    other.size_   = 0;
    other.digits_ = nullptr;
    return *this;
}

// ================= сервис =================

std::string Eleven::to_string() const
{
    if (size_ == 0) return "0";

    std::string s;
    s.reserve(size_);

    // идём от старшей цифры к младшей
    for (std::size_t i = 0; i < size_; ++i) {
        unsigned char d = digits_[size_ - 1 - i];
        s.push_back(digit_to_char(d));
    }
    return s;
}

// ================= арифметика =================

Eleven Eleven::add(const Eleven& other) const
{
    std::size_t n1 = size_;
    std::size_t n2 = other.size_;
    std::size_t n  = std::max(n1, n2);

    unsigned char* res = new unsigned char[n + 1]{0};
    unsigned int carry = 0;

    for (std::size_t i = 0; i < n; ++i) {
        unsigned int d1 = (i < n1 ? digits_[i] : 0);
        unsigned int d2 = (i < n2 ? other.digits_[i] : 0);
        unsigned int sum = d1 + d2 + carry;

        res[i] = static_cast<unsigned char>(sum % 11);
        carry  = sum / 11;
    }

    if (carry > 0)
        res[n] = static_cast<unsigned char>(carry);
    else
        --n; // лишний старший ноль не нужен

    Eleven result;
    delete[] result.digits_;

    result.size_   = n + 1;
    result.digits_ = res;
    result.trim_leading_zeros();
    return result;
}

Eleven Eleven::subtract(const Eleven& other) const
{
    if (compare(other) < 0)
        throw std::logic_error("Negative result in Eleven::subtract");

    std::size_t n1 = size_;
    std::size_t n2 = other.size_;

    unsigned char* res = new unsigned char[n1]{0};
    int borrow = 0;

    for (std::size_t i = 0; i < n1; ++i) {
        int d1 = static_cast<int>(digits_[i]) - borrow;
        int d2 = (i < n2 ? static_cast<int>(other.digits_[i]) : 0);

        if (d1 < d2) {
            d1 += 11;
            borrow = 1;
        } else {
            borrow = 0;
        }

        int diff = d1 - d2;
        res[i] = static_cast<unsigned char>(diff);
    }

    Eleven result;
    delete[] result.digits_;

    result.size_   = n1;
    result.digits_ = res;
    result.trim_leading_zeros();
    return result;
}

// ================= сравнения =================

bool Eleven::is_equal_to(const Eleven& other) const
{
    return compare(other) == 0;
}

bool Eleven::is_greater_than(const Eleven& other) const
{
    return compare(other) > 0;
}

bool Eleven::is_less_than(const Eleven& other) const
{
    return compare(other) < 0;
}
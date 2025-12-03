#pragma once

#include <cstddef>
#include <initializer_list>
#include <string>
#include <stdexcept>

class Eleven
{
private:
    std::size_t    size_;    // количество цифр
    unsigned char* digits_;  // динамический массив цифр (основание 11)
    // цифры: 0..10, младшая в индексе 0

    // --- вспомогательные ---
    static unsigned char char_to_digit(char c);     // '0'..'9','A' -> 0..10
    static char          digit_to_char(unsigned char d); // 0..10 -> '0'..'9','A'
    void trim_leading_zeros();                      // убрать ведущие нули
    int  compare(const Eleven& other) const;        // -1,0,1

public:
    // --------- конструкторы / деструктор ---------

    // 0
    Eleven();

    // из строки, например "A5", "10A"
    explicit Eleven(const std::string& str);

    // "fill"-конструктор: size одинаковых цифр digit
    // digit должен быть 0..10, иначе std::invalid_argument
    Eleven(std::size_t size, unsigned char digit);

    // из списка цифр {5,10} (младшая цифра первая: {5,10} == "A5")
    Eleven(std::initializer_list<unsigned char> list);

    // big five
    Eleven(const Eleven& other);            // копирующий
    Eleven(Eleven&& other) noexcept;        // перемещающий
    ~Eleven() noexcept;                     // деструктор

    Eleven& operator=(const Eleven& other); // копирующее присваивание
    Eleven& operator=(Eleven&& other) noexcept; // перемещающее присваивание

    // --------- сервис ---------

    // строковое представление (старшая цифра слева)
    std::string to_string() const;

    // просто удобный метод под тесты: вернуть копию
    Eleven copy() const { return *this; }

    // --------- арифметика (объект не меняют!) ---------

    // this + other
    Eleven add(const Eleven& other) const;

    // this - other.
    // Если this < other -> std::logic_error (чтобы не уходить в "отрицательные")
    Eleven subtract(const Eleven& other) const;

    // --------- сравнение ---------

    bool is_equal_to(const Eleven& other) const;
    bool is_greater_than(const Eleven& other) const;
    bool is_less_than(const Eleven& other) const;
};

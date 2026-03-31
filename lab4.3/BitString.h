#pragma once
#include "Array.h"

class BitString : public Array {
public:
    // Реальний розмір масиву задається як аргумент конструктора ініціалізації
    BitString(int size, unsigned char init_val = 0);

    //перевизначивши віртуальну функцію додавання
    Array* add(const Array& other) const override;

    // традиційні операції: and, or, xor, not.
    BitString operator&(const BitString& other) const; // and
    BitString operator|(const BitString& other) const; // or
    BitString operator^(const BitString& other) const; // xor
    BitString operator~() const;                       // not

    // зсув ліворуч та зсув праворуч
    BitString operator<<(int shift) const;
    BitString operator>>(int shift) const;

    void print() const override;
};
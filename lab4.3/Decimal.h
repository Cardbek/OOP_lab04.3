#pragma once
#include "Array.h"

class Decimal : public Array {
private:
    bool sign;

public:
    // Реальний розмір масиву задається як аргумент конструктора ініціалізації
    Decimal(int size, unsigned char init_val = 0, bool is_negative = false);

    // перевизначивши віртуальну функцію додавання
    Array* add(const Array& other) const override;

    //  арифметичні операції та порівняння
    Decimal operator+(const Decimal& other) const;
    bool operator==(const Decimal& other) const;

    void print() const override;
};
#pragma once
#include <iostream>
#include <stdexcept>
#include <algorithm>

class Array {
protected:
    static const int MAX_SIZE = 100;

    unsigned char arr[MAX_SIZE];

    // поле для зберігання кількості елементів поточного об’єкту
    int count;

    // перевірку на входження до діапазону
    bool rangeCheck(int index) const;

public:
    // конструктор ініціалізації (задає кількість і початкове значення, за умовчанням 0)
    Array(int size, unsigned char init_val = 0);
    virtual ~Array() = default;

    // метод доступу до елементу, перевантаживши операцію індексування []
    unsigned char& operator[](int index);
    const unsigned char& operator[](int index) const;

    // віртуальну функцію по-елементного додавання масивів
    virtual Array* add(const Array& other) const;

    virtual void print() const;
    int getSize() const;
};
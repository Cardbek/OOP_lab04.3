#include <iostream>
#include <typeinfo>
#include <windows.h>
#include "Decimal.h"
#include "BitString.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::cout << "=== Демонстрація поліморфізму ===\n";

    // поліморфні об’єкти (вказівники базового класу вказують на похідні)
    Array* ptr_dec1 = new Decimal(4, 9); // 9999
    Array* ptr_dec2 = new Decimal(2, 1); // 11

    Array* ptr_bit1 = new BitString(3, 1); // 111 (2)
    Array* ptr_bit2 = new BitString(2, 1); // 11 (2)

    // виводити справжній тип поліморфних об’єктів
    std::cout << "Справжній тип ptr_dec1: " << typeid(*ptr_dec1).name() << "\n";
    std::cout << "Справжній тип ptr_bit1: " << typeid(*ptr_bit1).name() << "\n\n";

    // всі варіанти виклику віртуальних функцій
    Array* res_dec = ptr_dec1->add(*ptr_dec2); // Викличеться Decimal::add
    std::cout << "Додавання Decimal (9999 + 11): ";
    res_dec->print();
    std::cout << "\n";

    Array* res_bit = ptr_bit1->add(*ptr_bit2); // Викличеться BitString::add
    std::cout << "Додавання BitString (111 + 11): ";
    res_bit->print();
    std::cout << "\n\n";

    std::cout << "=== Демонстрація операцій BitString ===\n";
    BitString b1(4, 1); // 1111
    BitString b2(4, 0); // 0000
    b2[0] = 1; b2[2] = 1; // 0101

    std::cout << "b1: "; b1.print(); std::cout << "\n";
    std::cout << "b2: "; b2.print(); std::cout << "\n";

    BitString b_xor = b1 ^ b2;
    std::cout << "b1 ^ b2: "; b_xor.print(); std::cout << "\n";

    BitString b_shift = b1 << 2;
    std::cout << "b1 << 2: "; b_shift.print(); std::cout << "\n";

    delete ptr_dec1; delete ptr_dec2; delete res_dec;
    delete ptr_bit1; delete ptr_bit2; delete res_bit;

    return 0;
}
#include "Decimal.h"

Decimal::Decimal(int size, unsigned char init_val, bool is_negative)
// Молодша цифра має менший індекс ( з 0-го елемента)
    : Array(size, init_val % 10), sign(is_negative) {
}

Array* Decimal::add(const Array& other) const {
    const Decimal* d2 = dynamic_cast<const Decimal*>(&other);
    if (!d2) throw std::invalid_argument("Несумісний тип для додавання до Decimal");

    int new_count = std::max(count, d2->count);
    Decimal* result = new Decimal(new_count, 0, sign);

    //  «довгу» арифметику
    int carry = 0;
    for (int i = 0; i < new_count || carry; ++i) {
        if (i >= MAX_SIZE) break;

        int sum = carry;
        if (i < count) sum += arr[i];
        if (i < d2->count) sum += d2->arr[i];

        if (i >= result->count) result->count = i + 1;

        result->arr[i] = sum % 10; // десяткова система
        carry = sum / 10;
    }
    return result;
}

Decimal Decimal::operator+(const Decimal& other) const {
    Array* temp = this->add(other);
    Decimal res = *dynamic_cast<Decimal*>(temp);
    delete temp;
    return res;
}

bool Decimal::operator==(const Decimal& other) const {
    if (sign != other.sign || count != other.count) return false;
    for (int i = 0; i < count; ++i) {
        if (arr[i] != other.arr[i]) return false;
    }
    return true;
}

void Decimal::print() const {
    if (count == 0) { std::cout << "0"; return; }
    if (sign) std::cout << "-";
    for (int i = count - 1; i >= 0; --i) std::cout << (int)arr[i];
}
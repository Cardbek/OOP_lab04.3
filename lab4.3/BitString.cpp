#include "BitString.h"

BitString::BitString(int size, unsigned char init_val)
// кожен елемент  приймає значення 0 або 1
    : Array(size, init_val > 0 ? 1 : 0) {
}

Array* BitString::add(const Array& other) const {
    const BitString* b2 = dynamic_cast<const BitString*>(&other);
    if (!b2) throw std::invalid_argument("Несумісний тип для додавання до BitString");

    int new_count = std::max(count, b2->count);
    BitString* result = new BitString(new_count);

    // «Довга» арифметика для двійкових чисел
    int carry = 0;
    for (int i = 0; i < new_count || carry; ++i) {
        if (i >= MAX_SIZE) break;

        int sum = carry;
        if (i < count) sum += arr[i];
        if (i < b2->count) sum += b2->arr[i];

        if (i >= result->count) result->count = i + 1;

        result->arr[i] = sum % 2; // двійкова система
        carry = sum / 2;
    }
    return result;
}

BitString BitString::operator&(const BitString& other) const {
    int new_count = std::max(count, other.count);
    BitString res(new_count);
    for (int i = 0; i < new_count; ++i) {
        unsigned char v1 = (i < count) ? arr[i] : 0;
        unsigned char v2 = (i < other.count) ? other.arr[i] : 0;
        res.arr[i] = v1 & v2;
    }
    return res;
}

BitString BitString::operator|(const BitString& other) const {
    int new_count = std::max(count, other.count);
    BitString res(new_count);
    for (int i = 0; i < new_count; ++i) {
        unsigned char v1 = (i < count) ? arr[i] : 0;
        unsigned char v2 = (i < other.count) ? other.arr[i] : 0;
        res.arr[i] = v1 | v2;
    }
    return res;
}

BitString BitString::operator^(const BitString& other) const {
    int new_count = std::max(count, other.count);
    BitString res(new_count);
    for (int i = 0; i < new_count; ++i) {
        unsigned char v1 = (i < count) ? arr[i] : 0;
        unsigned char v2 = (i < other.count) ? other.arr[i] : 0;
        res.arr[i] = v1 ^ v2;
    }
    return res;
}

BitString BitString::operator~() const {
    BitString res(count);
    for (int i = 0; i < count; ++i) res.arr[i] = arr[i] ? 0 : 1;
    return res;
}

BitString BitString::operator<<(int shift) const {
    BitString res(std::min(count + shift, MAX_SIZE));
    for (int i = 0; i < res.count; ++i) {
        if (i < shift) res.arr[i] = 0;
        else res.arr[i] = arr[i - shift];
    }
    return res;
}

BitString BitString::operator>>(int shift) const {
    if (shift >= count) return BitString(1, 0);
    BitString res(count - shift);
    for (int i = 0; i < res.count; ++i) {
        res.arr[i] = arr[i + shift];
    }
    return res;
}

void BitString::print() const {
    for (int i = count - 1; i >= 0; --i) std::cout << (int)arr[i];
}
#include "Array.h"

bool Array::rangeCheck(int index) const {
    return index >= 0 && index < count;
}

Array::Array(int size, unsigned char init_val) {
    count = std::min(size, MAX_SIZE);
    count = std::max(0, count);
    for (int i = 0; i < count; ++i) arr[i] = init_val;
    for (int i = count; i < MAX_SIZE; ++i) arr[i] = 0;
}

unsigned char& Array::operator[](int index) {
    // перевірка індексу на допустимість
    if (!rangeCheck(index)) throw std::out_of_range("Помилка: Індекс поза межами масиву");
    return arr[index];
}

const unsigned char& Array::operator[](int index) const {
    if (!rangeCheck(index)) throw std::out_of_range("Помилка: Індекс поза межами масиву");
    return arr[index];
}

Array* Array::add(const Array& other) const {
    int new_count = std::max(count, other.count);
    Array* result = new Array(new_count);
    for (int i = 0; i < new_count; ++i) {
        unsigned char val1 = (i < count) ? arr[i] : 0;
        unsigned char val2 = (i < other.count) ? other.arr[i] : 0;
        result->arr[i] = val1 + val2;
    }
    return result;
}

void Array::print() const {
    std::cout << "[ ";
    for (int i = count - 1; i >= 0; --i) std::cout << (int)arr[i] << " ";
    std::cout << "]";
}

int Array::getSize() const { return count; }
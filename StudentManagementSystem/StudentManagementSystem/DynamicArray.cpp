#include "DynamicArray.h"
#include <stdexcept>

DynamicArray::DynamicArray(int initialCapacity) {
    capacity = (initialCapacity > 0) ? initialCapacity : 8;
    size = 0;
    data = new Student[capacity];
}

// Copy Constructor بيعمل Deep Copy عشان النسخ ميشاورش على نفس مكان الذاكرة
DynamicArray::DynamicArray(const DynamicArray& other) {
    capacity = other.capacity;
    size = other.size;
    data = new Student[capacity];
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
}

// Assignment Operator بيمنع الـ Memory Leak وبيعالج نسخ الكائن لنفسه
DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this == &other) {
        return *this;
    }

    delete[] data;

    capacity = other.capacity;
    size = other.size;
    data = new Student[capacity];
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
    return *this;
}

DynamicArray::~DynamicArray() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

void DynamicArray::resize() {
    int newCapacity = capacity * 2;
    Student* newData = new Student[newCapacity];

    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void DynamicArray::push(const Student& s) {
    if (size == capacity) {
        resize();
    }
    data[size] = s;
    size++;
}

Student DynamicArray::get(int index) const {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of bounds in DynamicArray::get()");
    }
    return data[index];
}

// دالة مساعدة بنحتاجها وقت الترتيب المؤقت في البحث الثنائي
void DynamicArray::set(int index, const Student& s) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Index out of bounds in DynamicArray::set()");
    }
    data[index] = s;
}

int DynamicArray::getSize() const {
    return size;
}

bool DynamicArray::isEmpty() const {
    return size == 0;
}

int DynamicArray::binarySearchById(int targetId) const {
    if (isEmpty()) {
        return -1;
    }

    int low = 0;
    int high = size - 1;

    while (low <= high) {
        // بنحسب النص بالطريقة دي عشان نتفادى الـ Integer Overflow
        int mid = low + (high - low) / 2;

        if (data[mid].id == targetId) {
            return mid;
        }
        else if (data[mid].id < targetId) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return -1;
}
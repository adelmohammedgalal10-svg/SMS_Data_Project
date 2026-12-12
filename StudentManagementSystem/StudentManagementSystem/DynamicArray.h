#pragma once
#include "Student.h"

class DynamicArray {
private:
    Student* data;
    int capacity;
    int size;

    // بتضاعف مساحة المصفوفة في الـ Heap لما تتملي
    void resize();

public:
    DynamicArray(int initialCapacity = 8);
    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);
    ~DynamicArray();

    void push(const Student& s);
    Student get(int index) const;
    void set(int index, const Student& s);
    int getSize() const;
    bool isEmpty() const;
    int binarySearchById(int targetId) const;
};
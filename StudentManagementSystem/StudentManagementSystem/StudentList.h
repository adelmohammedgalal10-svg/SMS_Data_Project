#pragma once
#include <string>
#include "Student.h"
#include "DynamicArray.h"

class StudentList {
private:
    Node* head;
    Node* tail;
    int count;

    Node* splitList(Node* source);
    Node* mergeSortedLists(Node* left, Node* right, bool byGPA);
    Node* mergeSortRec(Node* node, bool byGPA);
    void updateTail();

public:
    StudentList();
    ~StudentList();

    void searchByName(const std::string& keyword) const;
    DynamicArray toDynamicArray() const;
    bool binarySearchById(int id, Student& foundOut) const;

    bool isEmpty() const;
    int getSize() const;
    Node* linearSearchById(int id) const;

    // القيم الافتراضية هنا بس ومش هنكررها في ملف الـ cpp
    bool addStudent(const Student& s, bool silent = false);
    bool removeStudent(int id, Student* deletedOut = nullptr, bool silent = false);
    bool updateStudent(int id, const std::string& newName, double newGpa, const std::string& newDept, Student* oldDataOut = nullptr, bool silent = false);
    void display() const;

    void sortByGPA(bool silent = false);
    void sortById(bool silent = false);
    DynamicArray getTopK(int k) const;
    void displayTopK(int k) const;
};
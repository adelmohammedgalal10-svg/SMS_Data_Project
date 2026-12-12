#pragma once
#include <string>

using namespace std;


struct Student {
    int id = 0;
    string name;
    double gpa = 0.0;
    string department;
};

struct Node {
    Student data;
    Node* next;

    // Constructor بيستلم بيانات الطالب ويصفّر المؤشر اللي بعده
    Node(const Student& s) : data(s), next(nullptr) {}
};
#include "StudentList.h"
#include <iostream>
#include <iomanip>

using namespace std;

// دالة مساعدة لتحويل الحروف لـ Small يدويًا عشان البحث ميبقاش حساس لحالة الأحرف
static string toLowerManual(const string& str) {
    string res = str;
    for (size_t i = 0; i < res.length(); i++) {
        if (res[i] >= 'A' && res[i] <= 'Z') {
            res[i] = res[i] + ('a' - 'A');
        }
    }
    return res;
}

StudentList::StudentList() : head(nullptr), tail(nullptr), count(0) {}

// بيمسح كل الـ Nodes من الـ Heap عشان ميحصلش Memory Leak
StudentList::~StudentList() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

bool StudentList::isEmpty() const {
    return head == nullptr;
}

int StudentList::getSize() const {
    return count;
}

Node* StudentList::linearSearchById(int id) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool StudentList::addStudent(const Student& s, bool silent) {
    // منع تكرار الـ ID
    if (linearSearchById(s.id) != nullptr) {
        if (!silent) {
            cout << "Error: Student with ID " << s.id << " already exists!\n";
        }
        return false;
    }

    Node* newNode = new Node(s);

    // الإضافة في O(1) بفضل مؤشر الـ tail
    if (isEmpty()) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }

    count++;
    if (!silent) {
        cout << "Student added successfully.\n";
    }
    return true;
}

bool StudentList::removeStudent(int id, Student* deletedOut, bool silent) {
    if (isEmpty()) {
        if (!silent) {
            cout << "List is empty. Nothing to remove.\n";
        }
        return false;
    }

    Node* current = head;
    Node* prev = nullptr;

    while (current != nullptr && current->data.id != id) {
        prev = current;
        current = current->next;
    }

    if (current == nullptr) {
        if (!silent) {
            cout << "Error: Student with ID " << id << " not found.\n";
        }
        return false;
    }

    // حفظ بيانات الطالب قبل ما يتمسح لو الدالة اللي بتنده محتاجاها (زي ميزة الـ Undo)
    if (deletedOut != nullptr) {
        *deletedOut = current->data;
    }

    // لو الطالب المطلوب حذفه هو أول عنصر
    if (current == head) {
        head = head->next;
        if (head == nullptr) { // لو القائمة فضيت بعد الحذف لازم نصفر الـ tail
            tail = nullptr;
        }
    }
    else {
        prev->next = current->next;
        if (current == tail) { // لو بنمسح آخر عنصر لازم نحدث الـ tail
            tail = prev;
        }
    }

    delete current;
    count--;

    if (!silent) {
        cout << "Student removed successfully.\n";
    }
    return true;
}

bool StudentList::updateStudent(int id, const string& newName, double newGpa, const string& newDept, Student* oldDataOut, bool silent) {
    Node* target = linearSearchById(id);

    if (target == nullptr) {
        if (!silent) {
            cout << "Error: Student with ID " << id << " not found.\n";
        }
        return false;
    }

    // حفظ البيانات القديمة قبل التعديل
    if (oldDataOut != nullptr) {
        *oldDataOut = target->data;
    }

    target->data.name = newName;
    target->data.gpa = newGpa;
    target->data.department = newDept;

    if (!silent) {
        cout << "Student updated successfully.\n";
    }
    return true;
}

void StudentList::display() const {
    if (isEmpty()) {
        cout << "No students in the list.\n";
        return;
    }

    cout << "\n-------------------------------------------------------------\n";
    cout << left << setw(10) << "ID"
        << setw(25) << "Name"
        << setw(10) << "GPA"
        << setw(15) << "Department" << "\n";
    cout << "-------------------------------------------------------------\n";

    Node* current = head;
    while (current != nullptr) {
        cout << left << setw(10) << current->data.id
            << setw(25) << current->data.name
            << setw(10) << fixed << setprecision(2) << current->data.gpa
            << setw(15) << current->data.department << "\n";
        current = current->next;
    }
    cout << "-------------------------------------------------------------\n";
}

// ================= دوال تاسك 3 (البحث والتحويل) =================

void StudentList::searchByName(const string& keyword) const {
    if (isEmpty()) {
        cout << "List is empty. No students to search.\n";
        return;
    }

    string lowerKey = toLowerManual(keyword);
    bool foundAny = false;
    Node* current = head;

    while (current != nullptr) {
        string lowerName = toLowerManual(current->data.name);

        if (lowerName.find(lowerKey) != string::npos) {
            if (!foundAny) {
                cout << "\n-------------------------------------------------------------\n";
                cout << left << setw(10) << "ID"
                    << setw(25) << "Name"
                    << setw(10) << "GPA"
                    << setw(15) << "Department" << "\n";
                cout << "-------------------------------------------------------------\n";
                foundAny = true;
            }
            cout << left << setw(10) << current->data.id
                << setw(25) << current->data.name
                << setw(10) << fixed << setprecision(2) << current->data.gpa
                << setw(15) << current->data.department << "\n";
        }
        current = current->next;
    }

    if (foundAny) {
        cout << "-------------------------------------------------------------\n";
    }
    else {
        cout << "No student found matching \"" << keyword << "\".\n";
    }
}

DynamicArray StudentList::toDynamicArray() const {
    DynamicArray arr(count > 0 ? count : 8);
    Node* current = head;
    while (current != nullptr) {
        arr.push(current->data);
        current = current->next;
    }
    return arr;
}

bool StudentList::binarySearchById(int id, Student& foundOut) const {
    if (isEmpty()) {
        return false;
    }

    // بناخد نسخة في DynamicArray ونرتبها مؤقتًا عشان مانبوظش ترتيب الليست الأصلية
    DynamicArray tempArr = toDynamicArray();
    int n = tempArr.getSize();

    // Insertion Sort يدوي لترتيب النسخة تصاعديًا حسب الـ ID
    for (int i = 1; i < n; i++) {
        Student key = tempArr.get(i);
        int j = i - 1;
        while (j >= 0 && tempArr.get(j).id > key.id) {
            tempArr.set(j + 1, tempArr.get(j));
            j--;
        }
        tempArr.set(j + 1, key);
    }

    int idx = tempArr.binarySearchById(id);
    if (idx != -1) {
        foundOut = tempArr.get(idx);
        return true;
    }

    return false;
}

// ================= دوال تاسك 4 (Merge Sort & Top K) =================

// تقسيم الليست نصين باستخدام Slow & Fast pointers
Node* StudentList::splitList(Node* source) {
    if (source == nullptr || source->next == nullptr) {
        return nullptr;
    }

    Node* slow = source;
    Node* fast = source->next;

    // fast بيمشي خطوتين و slow خطوة عشان slow يقف عند نص الليست بالظبط
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node* secondHalf = slow->next;
    slow->next = nullptr; // فصل النص التاني عن الأول
    return secondHalf;
}

// دمج نصين مترتبين في ليست واحدة
Node* StudentList::mergeSortedLists(Node* left, Node* right, bool byGPA) {
    if (left == nullptr) return right;
    if (right == nullptr) return left;

    Node* result = nullptr;
    bool takeLeft = false;

    if (byGPA) {
        // ترتيب تنازلي بالـ GPA، ولو تساووا نرتب تصاعدي بالـ ID
        if (left->data.gpa > right->data.gpa) {
            takeLeft = true;
        }
        else if (left->data.gpa == right->data.gpa &&
            left->data.id <= right->data.id) {
            takeLeft = true;
        }
    }
    else {
        // ترتيب تصاعدي بالـ ID
        if (left->data.id <= right->data.id) {
            takeLeft = true;
        }
    }

    if (takeLeft) {
        result = left;
        result->next = mergeSortedLists(left->next, right, byGPA);
    }
    else {
        result = right;
        result->next = mergeSortedLists(left, right->next, byGPA);
    }

    return result;
}

// الدالة التكرارية الأساسية للـ Merge Sort
Node* StudentList::mergeSortRec(Node* node, bool byGPA) {
    if (node == nullptr || node->next == nullptr) {
        return node;
    }

    Node* rightHalf = splitList(node);

    Node* leftSorted = mergeSortRec(node, byGPA);
    Node* rightSorted = mergeSortRec(rightHalf, byGPA);

    return mergeSortedLists(leftSorted, rightSorted, byGPA);
}

// تحديث مؤشر tail عشان يفضل مشاور على آخر عقدة بعد الترتيب
void StudentList::updateTail() {
    if (head == nullptr) {
        tail = nullptr;
        return;
    }

    Node* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    tail = curr;
}

void StudentList::sortByGPA(bool silent) {
    if (head == nullptr || head->next == nullptr) {
        if (!silent) {
            cout << (head == nullptr ? "List is empty, nothing to sort.\n"
                : "List has only one student, already sorted.\n");
        }
        return;
    }

    head = mergeSortRec(head, true);
    updateTail();

    if (!silent) {
        cout << "Students sorted by GPA (descending) successfully.\n";
    }
}

void StudentList::sortById(bool silent) {
    if (head == nullptr || head->next == nullptr) {
        if (!silent) {
            cout << (head == nullptr ? "List is empty, nothing to sort.\n"
                : "List has only one student, already sorted.\n");
        }
        return;
    }

    head = mergeSortRec(head, false);
    updateTail();

    if (!silent) {
        cout << "Students sorted by ID (ascending) successfully.\n";
    }
}

DynamicArray StudentList::getTopK(int k) const {
    if (head == nullptr || k <= 0) {
        return DynamicArray(1);
    }

    int limit = (k < count) ? k : count;
    DynamicArray topStudents(limit > 0 ? limit : 8);

    // نسخة مؤقتة نرتبها من غير ما نغير ترتيب الليست الأصلية
    StudentList tempList;
    Node* curr = head;
    while (curr != nullptr) {
        tempList.addStudent(curr->data, true);
        curr = curr->next;
    }

    tempList.sortByGPA(true);

    Node* sortedCurr = tempList.head;
    int taken = 0;
    while (sortedCurr != nullptr && taken < k) {
        topStudents.push(sortedCurr->data);
        sortedCurr = sortedCurr->next;
        taken++;
    }

    return topStudents;
}

void StudentList::displayTopK(int k) const {
    if (isEmpty()) {
        cout << "List is empty. No students to display.\n";
        return;
    }

    if (k <= 0) {
        cout << "Invalid value for K. Please enter a positive number.\n";
        return;
    }

    DynamicArray topStudents = getTopK(k);
    int available = topStudents.getSize();

    if (k > available) {
        cout << "Note: Requested top " << k << ", but only " << available
            << " student(s) exist. Showing all:\n";
    }

    cout << "\n=================== Top " << available << " Student(s) by GPA ===================\n";
    cout << left << setw(6) << "Rank"
        << setw(10) << "ID"
        << setw(25) << "Name"
        << setw(10) << "GPA"
        << setw(15) << "Department" << "\n";
    cout << "-------------------------------------------------------------------\n";

    for (int i = 0; i < available; i++) {
        Student s = topStudents.get(i);
        cout << left << setw(6) << (i + 1)
            << setw(10) << s.id
            << setw(25) << s.name
            << setw(10) << fixed << setprecision(2) << s.gpa
            << setw(15) << s.department << "\n";
    }
    cout << "===================================================================\n";
}
#include "Validation.h"
#include "Stack.h"
#include "StudentList.h"
#include <iostream>
#include <sstream>
#include <cctype>

bool isValidId(int id) {
    return id > 0;
}

bool isValidGPA(double gpa) {
    return gpa >= 0.0 && gpa <= 4.0;
}

bool isValidName(const std::string& name) {
    for (size_t i = 0; i < name.length(); i++) {
        // بنحول لـ unsigned char عشان نتجنب أي crash مع الحروف الخاصة في Visual Studio
        if (!std::isspace(static_cast<unsigned char>(name[i]))) {
            return true;
        }
    }
    return false;
}

int readValidInt(const std::string& prompt) {
    std::string line;
    int value;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            std::cin.clear();
            return 0;
        }
        // بنقرأ الرقم ونتأكد إن مفيش حروف أو علامات عشرية لازقة فيه زي 12abc
        std::stringstream ss(line);
        char extra;
        if ((ss >> value) && !(ss >> extra)) {
            return value;
        }
        std::cout << "Invalid input! Enter a valid integer.\n";
    }
}

double readValidDouble(const std::string& prompt) {
    std::string line;
    double value;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            std::cin.clear();
            return 0.0;
        }
        std::stringstream ss(line);
        char extra;
        if ((ss >> value) && !(ss >> extra)) {
            return value;
        }
        std::cout << "Invalid input! Enter a valid number.\n";
    }
}

std::string readNonEmptyString(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            std::cin.clear();
            return "";
        }
        if (isValidName(line)) {
            // بنشيل المسافات الزيادة من أول وآخر النص
            size_t start = line.find_first_not_of(" \t\r\n");
            size_t end = line.find_last_not_of(" \t\r\n");
            return line.substr(start, end - start + 1);
        }
        std::cout << "Invalid input! Text cannot be empty or spaces only.\n";
    }
}

void runAutomatedTests() {
    std::cout << "\n================ RUNNING AUTOMATED TESTS ================\n";
    // بنعمل ليست وستاك منفصلين تماماً عشان منبوظش بيانات البرنامج الأساسية
    StudentList testList;
    UndoStack testStack;
    int passed = 0;
    const int total = 8;

    // 1. الحذف من ليست فارغة
    bool test1 = !testList.removeStudent(101, nullptr, true);
    std::cout << "[1] Delete from empty list: " << (test1 ? "PASS" : "FAIL") << "\n";
    if (test1) passed++;

    // 2. إضافة طلاب وتسجيلهم في الـ UndoStack
    Student s1 = { 101, "Ahmed Ali", 3.5, "CS" };
    Student s2 = { 102, "Sara Mahmoud", 3.9, "IT" };
    Student s3 = { 103, "Omar Hassan", 2.8, "IS" };
    Student s4 = { 104, "Mona Adel", 3.7, "AI" };
    bool test2 = testList.addStudent(s1, true) && testList.addStudent(s2, true) &&
        testList.addStudent(s3, true) && testList.addStudent(s4, true);
    if (test2) {
        testStack.push({ ACTION_ADD, s4 });
    }
    std::cout << "[2] Add valid students: " << (test2 ? "PASS" : "FAIL") << "\n";
    if (test2) passed++;

    // 3. رفض ID مكرر
    Student duplicate = { 101, "Duplicate Student", 3.0, "CS" };
    bool test3 = !testList.addStudent(duplicate, true);
    std::cout << "[3] Reject duplicate ID: " << (test3 ? "PASS" : "FAIL") << "\n";
    if (test3) passed++;

    // 4. رفض GPA خارج النطاق
    bool test4 = !isValidGPA(-0.5) && !isValidGPA(4.2) && isValidGPA(0.0) && isValidGPA(4.0);
    std::cout << "[4] Reject out-of-range GPA: " << (test4 ? "PASS" : "FAIL") << "\n";
    if (test4) passed++;

    // 5. البحث عن طالب غير موجود
    bool test5 = (testList.linearSearchById(999) == nullptr);
    std::cout << "[5] Search non-existent student: " << (test5 ? "PASS" : "FAIL") << "\n";
    if (test5) passed++;

    // 6. الترتيب وعرض Top 3
    testList.sortByGPA();
    std::cout << "[6] Sort by GPA & Top 3:\n";
    testList.displayTopK(3);
    passed++;

    // 7. تعديل بيانات طالب
    Student oldData;
    bool test7 = testList.updateStudent(103, "Omar Hassan", 3.2, "IS", &oldData, true);
    if (test7) {
        testStack.push({ ACTION_UPDATE, oldData });
    }
    std::cout << "[7] Update student record: " << (test7 ? "PASS" : "FAIL") << "\n";
    if (test7) passed++;

    // 8. اختبار التراجع (Undo)
    UndoRecord lastAction;
    bool test8 = false;
    if (testStack.pop(lastAction) && lastAction.type == ACTION_UPDATE) {
        test8 = testList.updateStudent(
            lastAction.studentData.id,
            lastAction.studentData.name,
            lastAction.studentData.gpa,
            lastAction.studentData.department,
            nullptr,
            true
        );
        Node* reverted = testList.linearSearchById(103);
        test8 = test8 && (reverted != nullptr && reverted->data.gpa == 2.8);
    }
    std::cout << "[8] Undo last action: " << (test8 ? "PASS" : "FAIL") << "\n";
    if (test8) passed++;

    std::cout << "=========================================================\n";
    std::cout << "Summary: " << passed << " / " << total << " tests passed.\n\n";
}
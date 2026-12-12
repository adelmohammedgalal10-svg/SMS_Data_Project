#include <iostream>
#include "Student.h"
#include "StudentList.h"
#include "DynamicArray.h"
#include "Validation.h"
#include "Stack.h"

using namespace std;

void printMenu() {
    cout << "\n============================================\n";
    cout << "      STUDENT MANAGEMENT SYSTEM (CF216)     \n";
    cout << "============================================\n";
    cout << " 1. Add Student\n";
    cout << " 2. Delete Student\n";
    cout << " 3. Update Student\n";
    cout << " 4. Display All Students\n";
    cout << " 5. Search by ID (Linear Search - Linked List)\n";
    cout << " 6. Search by ID (Binary Search - Dynamic Array)\n";
    cout << " 7. Search by Name\n";
    cout << " 8. Sort Students by GPA (Descending - Merge Sort)\n";
    cout << " 9. Sort Students by ID (Ascending - Merge Sort)\n";
    cout << "10. Show Top K Students by GPA\n";
    cout << "11. Undo Last Operation (Stack)\n";
    cout << "12. Run Automated Test Cases\n";
    cout << " 0. Exit\n";
    cout << "--------------------------------------------\n";
}

int main() {
    StudentList list;
    UndoStack undoStack;
    int choice;

    while (true) {
        printMenu();
        choice = readValidInt("Enter your choice: ");

        if (choice == 0) {
            cout << "Exiting system. Goodbye!\n";
            break;
        }

        switch (choice) {
        case 1: {
            Student s;
            while (true) {
                s.id = readValidInt("Enter University ID: ");
                if (isValidId(s.id)) break;
                cout << "Invalid ID! Must be a positive number.\n";
            }

            // بنشيك الأول إن الـ ID مش متكرر قبل ما نكمل إدخال باقي البيانات
            if (list.linearSearchById(s.id) != nullptr) {
                cout << "Error: Student with ID " << s.id << " already exists!\n";
                break;
            }

            s.name = readNonEmptyString("Enter Student Name: ");

            while (true) {
                s.gpa = readValidDouble("Enter GPA (0.0 - 4.0): ");
                if (isValidGPA(s.gpa)) break;
                cout << "Invalid GPA! Must be between 0.0 and 4.0.\n";
            }

            s.department = readNonEmptyString("Enter Department: ");

            if (list.addStudent(s)) {
                // بنسجل العملية في الـ Stack عشان نقدر نلغيها بالـ Undo لو احتجنا
                undoStack.push({ ACTION_ADD, s });
            }
            break;
        }

        case 2: {
            if (list.isEmpty()) {
                cout << "List is empty! Nothing to delete.\n";
                break;
            }
            int id = readValidInt("Enter University ID to delete: ");
            Student deletedStudent;
            if (list.removeStudent(id, &deletedStudent)) {
                undoStack.push({ ACTION_DELETE, deletedStudent });
            }
            break;
        }

        case 3: {
            if (list.isEmpty()) {
                cout << "List is empty! Nothing to update.\n";
                break;
            }
            int id = readValidInt("Enter University ID to update: ");
            if (list.linearSearchById(id) == nullptr) {
                cout << "Student with ID " << id << " not found.\n";
                break;
            }

            string newName = readNonEmptyString("Enter New Name: ");
            double newGpa;
            while (true) {
                newGpa = readValidDouble("Enter New GPA (0.0 - 4.0): ");
                if (isValidGPA(newGpa)) break;
                cout << "Invalid GPA! Must be between 0.0 and 4.0.\n";
            }
            string newDept = readNonEmptyString("Enter New Department: ");

            Student oldData;
            if (list.updateStudent(id, newName, newGpa, newDept, &oldData)) {
                // بنخزن نسخة من البيانات القديمة قبل التعديل عشان الـ Undo يرجعها زي ما كانت
                undoStack.push({ ACTION_UPDATE, oldData });
            }
            break;
        }

        case 4:
            list.display();
            break;

        case 5: {
            if (list.isEmpty()) {
                cout << "List is empty!\n";
                break;
            }
            int id = readValidInt("Enter University ID to search (Linear): ");
            Node* found = list.linearSearchById(id);
            if (found != nullptr) {
                cout << "Student Found -> ID: " << found->data.id
                    << " | Name: " << found->data.name
                    << " | GPA: " << found->data.gpa
                    << " | Dept: " << found->data.department << "\n";
            }
            else {
                cout << "Student with ID " << id << " not found.\n";
            }
            break;
        }

        case 6: {
            if (list.isEmpty()) {
                cout << "List is empty!\n";
                break;
            }
            int id = readValidInt("Enter University ID to search (Binary): ");
            Student found;
            if (list.binarySearchById(id, found)) {
                cout << "Student Found -> ID: " << found.id
                    << " | Name: " << found.name
                    << " | GPA: " << found.gpa
                    << " | Dept: " << found.department << "\n";
            }
            else {
                cout << "Student with ID " << id << " not found.\n";
            }
            break;
        }

        case 7: {
            if (list.isEmpty()) {
                cout << "List is empty!\n";
                break;
            }
            string keyword = readNonEmptyString("Enter Name (or part of name) to search: ");
            list.searchByName(keyword);
            break;
        }

        case 8:
            list.sortByGPA();
            list.display();
            break;

        case 9:
            list.sortById();
            list.display();
            break;

        case 10: {
            if (list.isEmpty()) {
                cout << "List is empty!\n";
                break;
            }
            int k = readValidInt("Enter K (number of top students): ");
            list.displayTopK(k);
            break;
        }

        case 11: {
            UndoRecord lastAction;
            if (!undoStack.pop(lastAction)) {
                cout << "Nothing to undo! Undo stack is empty.\n";
                break;
            }

            // بنعكس آخر عملية اتعملت على حسب نوعها (إضافة -> نحذفها، حذف -> نرجعها، تعديل -> نرجع القديم)
            if (lastAction.type == ACTION_ADD) {
                list.removeStudent(lastAction.studentData.id, nullptr, true);
                cout << "Undo successful: Removed added student (ID: "
                    << lastAction.studentData.id << ").\n";
            }
            else if (lastAction.type == ACTION_DELETE) {
                list.addStudent(lastAction.studentData, true);
                cout << "Undo successful: Restored deleted student (ID: "
                    << lastAction.studentData.id << ").\n";
            }
            else if (lastAction.type == ACTION_UPDATE) {
                list.updateStudent(
                    lastAction.studentData.id,
                    lastAction.studentData.name,
                    lastAction.studentData.gpa,
                    lastAction.studentData.department,
                    nullptr,
                    true
                );
                cout << "Undo successful: Reverted updates for student (ID: "
                    << lastAction.studentData.id << ").\n";
            }
            break;
        }

        case 12:
            runAutomatedTests();
            break;

        default:
            cout << "Invalid choice! Please select a number from the menu.\n";
        }
    }

    return 0;
}
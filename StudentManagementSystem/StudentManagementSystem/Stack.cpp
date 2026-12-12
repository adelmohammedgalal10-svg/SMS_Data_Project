#include "Stack.h"

StackNode::StackNode(const UndoRecord& rec) : record(rec), next(nullptr) {}

UndoStack::UndoStack() : top(nullptr), count(0) {}

UndoStack::~UndoStack() {
    // بنفضي كل النودز من الميموري عشان ميبقاش فيه Memory Leak
    while (top != nullptr) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
    count = 0;
}

void UndoStack::push(const UndoRecord& record) {
    StackNode* newNode = new StackNode(record);
    newNode->next = top;
    top = newNode;
    count++;
}

bool UndoStack::pop(UndoRecord& outRecord) {
    if (isEmpty()) {
        return false;
    }
    // بننقل القمة للنود اللي بعدها ونمسح القديمة بأمان
    StackNode* temp = top;
    outRecord = temp->record;
    top = top->next;
    delete temp;
    count--;
    return true;
}

bool UndoStack::peek(UndoRecord& outRecord) const {
    if (isEmpty()) {
        return false;
    }
    outRecord = top->record;
    return true;
}

bool UndoStack::isEmpty() const {
    return top == nullptr;
}

int UndoStack::getSize() const {
    return count;
}
#ifndef STACK_H
#define STACK_H

#include "Student.h"

enum ActionType {
    ACTION_ADD,
    ACTION_DELETE,
    ACTION_UPDATE
};

struct UndoRecord {
    ActionType type;
    Student studentData;
};

struct StackNode {
    UndoRecord record;
    StackNode* next;
    StackNode(const UndoRecord& rec);
};

class UndoStack {
private:
    StackNode* top;
    int count;

public:
    UndoStack();
    ~UndoStack();

    void push(const UndoRecord& record);
    bool pop(UndoRecord& outRecord);
    bool peek(UndoRecord& outRecord) const;
    bool isEmpty() const;
    int getSize() const;
};

#endif

#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

bool isValidId(int id);
bool isValidGPA(double gpa);
bool isValidName(const std::string& name);

int readValidInt(const std::string& prompt);
double readValidDouble(const std::string& prompt);
std::string readNonEmptyString(const std::string& prompt);

void runAutomatedTests();

#endif

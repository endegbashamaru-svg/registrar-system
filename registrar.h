// Students, courses and instructors: add, search, filter, sort
#ifndef REGISTRAR_H
#define REGISTRAR_H
#include <string>
#include "structs.h"

int findStudent(const Student list[], int n, int id);             // index or -1
int findStudent(const Student list[], int n, const std::string &name);
int findCourse(const Course list[], int n, const std::string &code);
int findInstructor(const Instructor list[], int n, int id);
void printStudent(Student s, bool showAddress = false);                // by value
void addInstructor(const std::string &who);
void addCourse(const std::string &who);
void addStudent(const std::string &who);
void editAddress(const std::string &who);
void searchStudents();
void sortStudents();
void listCourses();
#endif

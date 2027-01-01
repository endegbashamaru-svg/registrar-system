// Binary file layer: load all, append one, update one record in place
#ifndef FILES_H
#define FILES_H
#include "structs.h"

int loadStudents(Student list[]);      // returns how many were read
int loadCourses(Course list[]);      // returns how many were read
int loadInstructors(Instructor list[]);      // returns how many were read
int loadEnrollments(Enrollment list[]);      // returns how many were read
int loadUsers(User list[]);      // returns how many were read

// overloaded functions
bool appendRecord(const Student &s);
bool appendRecord(const Course &c);
bool appendRecord(const Instructor &i);
bool appendRecord(const Enrollment &e);
bool appendRecord(const User &u);

// random access: overwrite only the record at position index
bool updateRecord(int index, const Student &s);
bool updateRecord(int index, const Enrollment &e);
#endif

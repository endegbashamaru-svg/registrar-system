#include "files.h"
#include <fstream>
#include <iostream>
using namespace std;

int loadStudents(Student list[]) {
    ifstream in("students.dat", ios::binary);
    int count = 0;
    while (count < MAX_STUDENTS && in.read((char *)&list[count], sizeof(Student))) count++;
    return count;
}
bool appendRecord(const Student &r) {
    Student list[MAX_STUDENTS];
    if (loadStudents(list) >= MAX_STUDENTS) { cout << "Storage is full.\n"; return false; }
    ofstream out("students.dat", ios::binary | ios::app);
    out.write((const char *)&r, sizeof(r));
    out.flush();
    if (!out) cout << "File error: could not save to students.dat\n";
    return out.good();
}
int loadCourses(Course list[]) {
    ifstream in("courses.dat", ios::binary);
    int count = 0;
    while (count < MAX_COURSES && in.read((char *)&list[count], sizeof(Course))) count++;
    return count;
}
bool appendRecord(const Course &r) {
    Course list[MAX_COURSES];
    if (loadCourses(list) >= MAX_COURSES) { cout << "Storage is full.\n"; return false; }
    ofstream out("courses.dat", ios::binary | ios::app);
    out.write((const char *)&r, sizeof(r));
    out.flush();
    if (!out) cout << "File error: could not save to courses.dat\n";
    return out.good();
}
int loadInstructors(Instructor list[]) {
    ifstream in("instructors.dat", ios::binary);
    int count = 0;
    while (count < MAX_INSTRUCTORS && in.read((char *)&list[count], sizeof(Instructor))) count++;
    return count;
}
bool appendRecord(const Instructor &r) {
    Instructor list[MAX_INSTRUCTORS];
    if (loadInstructors(list) >= MAX_INSTRUCTORS) { cout << "Storage is full.\n"; return false; }
    ofstream out("instructors.dat", ios::binary | ios::app);
    out.write((const char *)&r, sizeof(r));
    out.flush();
    if (!out) cout << "File error: could not save to instructors.dat\n";
    return out.good();
}
int loadEnrollments(Enrollment list[]) {
    ifstream in("enrollments.dat", ios::binary);
    int count = 0;
    while (count < MAX_ENROLLMENTS && in.read((char *)&list[count], sizeof(Enrollment))) count++;
    return count;
}
bool appendRecord(const Enrollment &r) {
    Enrollment list[MAX_ENROLLMENTS];
    if (loadEnrollments(list) >= MAX_ENROLLMENTS) { cout << "Storage is full.\n"; return false; }
    ofstream out("enrollments.dat", ios::binary | ios::app);
    out.write((const char *)&r, sizeof(r));
    out.flush();
    if (!out) cout << "File error: could not save to enrollments.dat\n";
    return out.good();
}
int loadUsers(User list[]) {
    ifstream in("users.dat", ios::binary);
    int count = 0;
    while (count < MAX_USERS && in.read((char *)&list[count], sizeof(User))) count++;
    return count;
}
bool appendRecord(const User &r) {
    User list[MAX_USERS];
    if (loadUsers(list) >= MAX_USERS) { cout << "Storage is full.\n"; return false; }
    ofstream out("users.dat", ios::binary | ios::app);
    out.write((const char *)&r, sizeof(r));
    out.flush();
    if (!out) cout << "File error: could not save to users.dat\n";
    return out.good();
}
bool updateRecord(int index, const Student &r) {
    fstream file("students.dat", ios::binary | ios::in | ios::out);
    if (!file) { cout << "File error: cannot open students.dat\n"; return false; }
    file.seekg(0, ios::end);
    int count = file.tellg() / sizeof(r);          // number of records
    if (index < 0 || index >= count) return false;
    file.seekp(index * sizeof(r), ios::beg);       // jump to the record
    file.write((const char *)&r, sizeof(r));
    file.flush();
    return file.good();
}
bool updateRecord(int index, const Enrollment &r) {
    fstream file("enrollments.dat", ios::binary | ios::in | ios::out);
    if (!file) { cout << "File error: cannot open enrollments.dat\n"; return false; }
    file.seekg(0, ios::end);
    int count = file.tellg() / sizeof(r);          // number of records
    if (index < 0 || index >= count) return false;
    file.seekp(index * sizeof(r), ios::beg);       // jump to the record
    file.write((const char *)&r, sizeof(r));
    file.flush();
    return file.good();
}

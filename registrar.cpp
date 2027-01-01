#include "registrar.h"
#include "files.h"
#include "utils.h"
#include "academic.h"
#include <iostream>
#include <iomanip>
using namespace std;

int findStudent(const Student list[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (list[i].id == id) return i;
    return -1;
}
int findStudent(const Student list[], int n, const string &name) {
    for (int i = 0; i < n; i++)
        if (lower(list[i].name).find(lower(name)) != string::npos) return i;
    return -1;
}
int findCourse(const Course list[], int n, const string &code) {
    for (int i = 0; i < n; i++)
        if (lower(list[i].code) == lower(code)) return i;
    return -1;
}
int findInstructor(const Instructor list[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (list[i].id == id) return i;
    return -1;
}
void printStudent(Student s, bool showAddress) {
    cout << s.id << "  " << left << setw(25) << s.name << setw(18) << s.dept
         << "CGPA " << fixed << setprecision(2) << cgpa(s) << endl;
    if (showAddress)
        cout << "     " << s.address.city << ", " << s.address.subCity
             << ", " << s.address.phone << endl;
}
static void readAddress(Address &a) {      // by reference: changes caller's data
    setText(a.city, readText("City: "), 30);
    setText(a.subCity, readText("Sub-city: "), 30);
    setText(a.phone, readText("Phone: ", 19), 20);
}
static bool instructorExists(int id) {
    Instructor list[MAX_INSTRUCTORS];
    int n = loadInstructors(list);
    return findInstructor(list, n, id) != -1;
}
void addInstructor(const string &who) {
    Instructor t = {};
    t.id = readInt("Instructor ID: ");
    if (instructorExists(t.id)) { cout << "ID already exists.\n"; return; }
    setText(t.name, readText("Name: ", 49), 50);
    setText(t.dept, readText("Department: "), 30);
    if (appendRecord(t)) { logAction(who, "added instructor " + to_string(t.id)); cout << "Saved.\n"; }
}
void addCourse(const string &who) {
    Course courses[MAX_COURSES];
    int nCourses = loadCourses(courses);
    Course c = {};
    string code = readText("Course code (no spaces): ", 11);
    if (code.find(' ') != string::npos || findCourse(courses, nCourses, code) != -1) {
        cout << "Invalid or duplicate code.\n"; return;
    }
    setText(c.code, code, 12);
    setText(c.title, readText("Title: ", 49), 50);
    setText(c.dept, readText("Department: "), 30);
    c.credits = readInt("Credit hours: ", 1, 7);
    c.capacity = readInt("Capacity: ", 1, 500);
    c.instructorId = readInt("Instructor ID: ");
    if (!instructorExists(c.instructorId)) { cout << "No such instructor.\n"; return; }
    int n = readInt("Number of prerequisites (0-3): ", 0, MAX_PRE);
    while (c.prereqCount < n) {
        int i = findCourse(courses, nCourses, readText("Prerequisite code: ", 11));
        if (i == -1) { cout << "  That course does not exist.\n"; continue; }
        bool repeated = false;
        for (int p = 0; p < c.prereqCount; p++) repeated = repeated || string(c.prereq[p]) == courses[i].code;
        if (repeated) { cout << "  Already added.\n"; continue; }
        setText(c.prereq[c.prereqCount++], courses[i].code, 12);
    }
    if (appendRecord(c)) { logAction(who, "added course " + code); cout << "Saved.\n"; }
}
static bool studentExists(int id) {
    Student list[MAX_STUDENTS];
    int n = loadStudents(list);
    return findStudent(list, n, id) != -1;
}
void addStudent(const string &who) {
    Student s = {};
    s.id = readInt("Student ID (number): ");
    if (studentExists(s.id)) { cout << "ID already exists.\n"; return; }
    setText(s.name, readText("Full name: ", 49), 50);
    setText(s.dept, readText("Department: "), 30);
    readAddress(s.address);
    User u = {};
    string name = "s" + to_string(s.id);
    setText(u.username, name, 20);
    setText(u.password, encode(readText("Initial password: ", 19)), 20);
    setText(u.role, "student", 10);
    u.studentId = s.id;
    if (appendRecord(s) && appendRecord(u)) {
        logAction(who, "added student " + to_string(s.id));
        cout << "Saved. Login username: " << name << endl;
    }
}
void editAddress(const string &who) {
    Student list[MAX_STUDENTS];
    int nStudents = loadStudents(list);
    int i = findStudent(list, nStudents, readInt("Student ID: "));
    if (i == -1) { cout << "Not found.\n"; return; }
    readAddress(list[i].address);
    if (updateRecord(i, list[i])) { logAction(who, "updated address of " + to_string(list[i].id)); cout << "Updated.\n"; }
}
void searchStudents() {
    Student list[MAX_STUDENTS];
    int nStudents = loadStudents(list);
    int choice = readInt("Search by 1) ID  2) Name  3) Department: ", 1, 3);
    if (choice == 3) {
        string dept = lower(readText("Department: "));
        int found = 0;
        for (int i = 0; i < nStudents; i++)
            if (lower(list[i].dept) == dept) { printStudent(list[i]); found++; }
        cout << found << " student(s).\n";
        return;
    }
    int i = (choice == 1) ? findStudent(list, nStudents, readInt("ID: "))
                          : findStudent(list, nStudents, readText("Name or part of it: ", 49));
    if (i == -1) cout << "Not found.\n";
    else printStudent(list[i], true);
}
void sortStudents() {
    Student list[MAX_STUDENTS];
    int nStudents = loadStudents(list);
    int choice = readInt("Sort by 1) Name  2) CGPA: ", 1, 2);
    for (int pass = 0; pass < nStudents - 1; pass++)          // bubble sort
        for (int j = 0; j < nStudents - 1 - pass; j++) {
            bool wrong = (choice == 1) ? lower(list[j].name) > lower(list[j + 1].name)
                                       : cgpa(list[j]) < cgpa(list[j + 1]);
            if (wrong) { Student t = list[j]; list[j] = list[j + 1]; list[j + 1] = t; }
        }
    for (int i = 0; i < nStudents; i++) printStudent(list[i]);
}
void listCourses() {
    Course courses[MAX_COURSES];
    int nCourses = loadCourses(courses);
    Instructor teachers[MAX_INSTRUCTORS];
    int nTeachers = loadInstructors(teachers);
    string dept = lower(readText("Department filter (or 'all'): "));
    for (int i = 0; i < nCourses; i++) {
        const Course &c = courses[i];
        if (dept != "all" && lower(c.dept) != dept) continue;
        int t = findInstructor(teachers, nTeachers, c.instructorId);
        cout << c.code << " - " << c.title << " (" << c.credits << " cr, capacity " << c.capacity
             << ", " << (t == -1 ? "no instructor" : teachers[t].name) << ") prerequisites:";
        if (c.prereqCount == 0) cout << " none";
        for (int p = 0; p < c.prereqCount; p++) cout << " " << c.prereq[p];
        cout << endl;
    }
}

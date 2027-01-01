// University Course Registration, Prerequisite & Transcript Engine
#include <iostream>
#include <string>
#include "files.h"
#include "utils.h"
#include "registrar.h"
#include "academic.h"
using namespace std;

static void addUser(const string &name, const string &password, const string &role, int id = 0) {
    User u = {};
    setText(u.username, name, 20);
    setText(u.password, encode(password), 20);
    setText(u.role, role, 10);
    u.studentId = id;
    appendRecord(u);
}
// Creates sample data the first time the program runs
static void seedData() {
    User existing[MAX_USERS];
    if (loadUsers(existing) > 0) return;
    addUser("admin", "admin123", "admin");
    Instructor t = {1, "Sample Instructor", "Computer Science"};
    appendRecord(t);
    Course a = {"CoSc1012", "Fundamentals of Programming I", "Computer Science", 3, 1, 50, {""}, 0};
    Course b = {"CoSc2111", "Fundamentals of Programming II", "Computer Science", 3, 1, 50, {"CoSc1012"}, 1};
    Course c = {"CoSc2082", "Data Structures (sample)", "Computer Science", 4, 1, 40, {"CoSc2111"}, 1};
    appendRecord(a); appendRecord(b); appendRecord(c);
    Student s = {1001, "Abebe Kebede", "Computer Science", {"Addis Ababa", "Arada", "0911000000"}, {}};
    Student m = {1002, "Hana Tesfaye", "Computer Science", {"Addis Ababa", "Bole", "0922000000"}, {}};
    Enrollment e = {1001, "CoSc1012", 1, 86, true};
    Course courses[MAX_COURSES];
    int nCourses = loadCourses(courses);
    recalculate(&s, &e, 1, courses, nCourses);
    appendRecord(s); appendRecord(m); appendRecord(e);
    addUser("s1001", "pass1001", "student", 1001);
    addUser("s1002", "pass1002", "student", 1002);
}
// returns false after 3 failed attempts
static bool login(User &user) {
    for (int attempt = 1; attempt <= 3; attempt++) {
        string name = readText("Username: ", 19);
        string password = encode(readText("Password: ", 19));
        User users[MAX_USERS];
        int nUsers = loadUsers(users);
        for (int i = 0; i < nUsers; i++)
            if (name == users[i].username && password == users[i].password) {
                user = users[i];
                logAction(name, "logged in");
                return true;
            }
        logAction(name, "failed login");
        cout << "Wrong username or password.\n";
    }
    return false;
}
static void adminMenu(const string &who) {
    while (true) {
        cout << "\n--- ADMIN ---\n1 Add instructor    2 Add course       3 Add student\n"
             << "4 Edit address      5 Search students  6 Sort students\n"
             << "7 List courses      8 Enroll           9 Drop course\n"
             << "10 Enter grade      11 Check prerequisites\n"
             << "12 Transcript       13 Enrollment audit export   0 Logout\n";
        int choice = readInt("Choice: ", 0, 13);
        if (choice == 0) return;
        if (choice == 1) addInstructor(who);
        else if (choice == 2) addCourse(who);
        else if (choice == 3) addStudent(who);
        else if (choice == 4) editAddress(who);
        else if (choice == 5) searchStudents();
        else if (choice == 6) sortStudents();
        else if (choice == 7) listCourses();
        else if (choice == 8) enroll(readInt("Student ID: "), who);
        else if (choice == 9) dropCourse(readInt("Student ID: "), who);
        else if (choice == 10) enterGrade(who);
        else if (choice == 11) checkPrerequisites(readInt("Student ID: "));
        else if (choice == 12) exportTranscript(readInt("Student ID: "), who);
        else exportEnrollmentAudit(who);
    }
}
static void studentMenu(const User &u) {
    while (true) {
        cout << "\n--- STUDENT ---\n1 My profile  2 List courses  3 Enroll  4 Drop course\n"
             << "5 Check prerequisites  6 My transcript  0 Logout\n";
        int choice = readInt("Choice: ", 0, 6);
        if (choice == 0) return;
        if (choice == 1) {
            Student list[MAX_STUDENTS];
            int nStudents = loadStudents(list);
            int i = findStudent(list, nStudents, u.studentId);
            if (i != -1) printStudent(list[i], true);
        }
        else if (choice == 2) listCourses();
        else if (choice == 3) enroll(u.studentId, u.username);
        else if (choice == 4) dropCourse(u.studentId, u.username);
        else if (choice == 5) checkPrerequisites(u.studentId);
        else exportTranscript(u.studentId, u.username);
    }
}
int main() {
    seedData();
    while (true) {
        cout << "\n=== UNIVERSITY REGISTRAR ===\n1 Login  0 Exit\n";
        if (readInt("Choice: ", 0, 1) == 0) break;
        User user = {};
        if (!login(user)) { cout << "Too many attempts.\n"; break; }
        if (string(user.role) == "admin") adminMenu(user.username);
        else studentMenu(user);
    }
    return 0;
}

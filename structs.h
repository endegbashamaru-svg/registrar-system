// All record types. Fixed-size char arrays are used so every record has the
// same size in a binary file: position = index * sizeof(record).
#ifndef STRUCTS_H
#define STRUCTS_H

const int MAX_SEM = 8;       // semesters in a programme
const int MAX_PRE = 3;       // prerequisites per course
const int MAX_LOAD = 21;     // max credit hours per semester
// array sizes: the most records each file can hold
const int MAX_STUDENTS = 100, MAX_COURSES = 50, MAX_INSTRUCTORS = 30;
const int MAX_ENROLLMENTS = 500, MAX_USERS = 101;

struct Address { char city[30]; char subCity[30]; char phone[20]; };
struct SemesterRecord { int credits; double points; double gpa; };

struct Student {
    int id;
    char name[50];
    char dept[30];
    Address address;                   // nested struct
    SemesterRecord semesters[MAX_SEM]; // nested array of structs
};
struct Instructor { int id; char name[50]; char dept[30]; };
struct Course {
    char code[12];
    char title[50];
    char dept[30];
    int credits, instructorId, capacity;
    char prereq[MAX_PRE][12];
    int prereqCount;
};
struct Enrollment {
    int studentId;
    char courseCode[12];
    int semester;
    double score;   // -1 means not graded yet
    bool active;    // false means dropped
};
struct User {
    char username[20];
    char password[20]; // stored encoded (Caesar cipher)
    char role[10];     // "admin" or "student"
    int studentId;     // 0 for admin
};
#endif

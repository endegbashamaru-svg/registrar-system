#include "academic.h"
#include "registrar.h"
#include "files.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

static bool passedCourse(int id, const string &code, const Enrollment records[], int nRecords) {
    for (int i = 0; i < nRecords; i++)
        if (records[i].active && records[i].studentId == id &&
            records[i].courseCode == code && isPassing(records[i].score))
            return true;
    return false;
}
// RECURSION 1: checks direct prerequisites, then the prerequisites of each one.
// Base case: a course with no prerequisites returns true. No cycles are possible
// because a prerequisite must exist before the course that needs it.
bool hasPrerequisites(int studentId, const Course &c, const Course courses[], int nCourses,
                      const Enrollment records[], int nRecords) {
    bool ok = true;
    for (int p = 0; p < c.prereqCount; p++) {
        int i = findCourse(courses, nCourses, c.prereq[p]);
        if (i == -1) return false;
        if (!passedCourse(studentId, courses[i].code, records, nRecords)) {
            cout << "  Missing: " << courses[i].code << " (needed by " << c.code << ")\n";
            ok = false;
        }
        if (!hasPrerequisites(studentId, courses[i], courses, nCourses, records, nRecords)) ok = false;
    }
    return ok;
}
// RECURSION 2: adds up the first n semesters
void addSemesters(const SemesterRecord sem[], int n, int &credits, double &points) {
    if (n == 0) return;                      // base case
    addSemesters(sem, n - 1, credits, points);
    credits += sem[n - 1].credits;
    points += sem[n - 1].points;
}
double cgpa(const Student &s) {
    int credits = 0;
    double points = 0;
    addSemesters(s.semesters, MAX_SEM, credits, points);
    return credits == 0 ? 0.0 : points / credits;
}
void recalculate(Student *s, const Enrollment records[], int nRecords,
                 const Course courses[], int nCourses) {
    for (int k = 0; k < MAX_SEM; k++) s->semesters[k] = SemesterRecord();
    for (int i = 0; i < nRecords; i++) {
        const Enrollment &e = records[i];
        if (!e.active || e.studentId != s->id || e.score < 0) continue;
        int c = findCourse(courses, nCourses, e.courseCode);
        if (c == -1) continue;
        SemesterRecord &r = s->semesters[e.semester - 1];
        r.credits += courses[c].credits;
        r.points += courses[c].credits * gradePoint(e.score);
        r.gpa = r.points / r.credits;
    }
}
static bool studentFound(int id) {
    Student list[MAX_STUDENTS];
    int n = loadStudents(list);
    return findStudent(list, n, id) != -1;
}
void enroll(int studentId, const string &who) {
    Course courses[MAX_COURSES];
    int nCourses = loadCourses(courses);
    Enrollment records[MAX_ENROLLMENTS];
    int nRecords = loadEnrollments(records);
    if (!studentFound(studentId)) { cout << "Student not found.\n"; return; }
    int c = findCourse(courses, nCourses, readText("Course code: ", 11));
    if (c == -1) { cout << "Course not found.\n"; return; }
    int semester = readInt("Semester (1-8): ", 1, MAX_SEM);
    int seats = 0, load = courses[c].credits;
    for (int i = 0; i < nRecords; i++) {
        const Enrollment &e = records[i];
        if (!e.active) continue;
        bool same = string(e.courseCode) == courses[c].code;
        if (same && e.score < 0) seats++;
        if (e.studentId == studentId && same && (e.score < 0 || isPassing(e.score))) {
            cout << "Already enrolled in or passed this course.\n"; return;
        }
        int j = findCourse(courses, nCourses, e.courseCode);
        if (e.studentId == studentId && e.semester == semester && j != -1) load += courses[j].credits;
    }
    if (seats >= courses[c].capacity) { cout << "Course is full.\n"; return; }
    if (load > MAX_LOAD) { cout << "Over the " << MAX_LOAD << " credit limit.\n"; return; }
    if (!hasPrerequisites(studentId, courses[c], courses, nCourses, records, nRecords)) {
        logAction(who, "enrollment REJECTED (prerequisite) " + to_string(studentId) + " " + courses[c].code);
        cout << "Enrollment rejected.\n"; return;
    }
    Enrollment e = {};
    e.studentId = studentId;
    setText(e.courseCode, courses[c].code, 12);
    e.semester = semester;
    e.score = -1;
    e.active = true;
    if (appendRecord(e)) {
        logAction(who, "enrolled " + to_string(studentId) + " in " + courses[c].code);
        cout << "Enrolled.\n";
    }
}
// index of an active, ungraded enrollment (or graded too, if allowGraded)
static int findRecord(const Enrollment records[], int nRecords, int id, const string &code, bool allowGraded) {
    for (int i = nRecords - 1; i >= 0; i--)
        if (records[i].active && records[i].studentId == id &&
            lower(records[i].courseCode) == lower(code) && (allowGraded || records[i].score < 0))
            return i;
    return -1;
}
void dropCourse(int studentId, const string &who) {
    Enrollment records[MAX_ENROLLMENTS];
    int nRecords = loadEnrollments(records);
    string code = readText("Course code to drop: ", 11);
    int i = findRecord(records, nRecords, studentId, code, false);
    if (i == -1) { cout << "No ungraded enrollment found.\n"; return; }
    records[i].active = false;
    if (updateRecord(i, records[i])) { logAction(who, "dropped " + to_string(studentId) + " " + code); cout << "Dropped.\n"; }
}
void enterGrade(const string &who) {
    Student students[MAX_STUDENTS];
    int nStudents = loadStudents(students);
    Enrollment records[MAX_ENROLLMENTS];
    int nRecords = loadEnrollments(records);
    int s = findStudent(students, nStudents, readInt("Student ID: "));
    if (s == -1) { cout << "Student not found.\n"; return; }
    string code = readText("Course code: ", 11);
    int i = findRecord(records, nRecords, students[s].id, code, true);
    if (i == -1) { cout << "Student is not enrolled in that course.\n"; return; }
    records[i].score = readScore("Score (0-100): ");
    if (!updateRecord(i, records[i])) return;
    Course courses[MAX_COURSES];
    int nCourses = loadCourses(courses);
    recalculate(&students[s], records, nRecords, courses, nCourses);
    if (updateRecord(s, students[s])) {
        logAction(who, "graded " + to_string(students[s].id) + " " + code + " = " + letterGrade(records[i].score));
        cout << "Saved. New CGPA: " << fixed << setprecision(2) << cgpa(students[s]) << endl;
    }
}
void checkPrerequisites(int studentId) {
    Course courses[MAX_COURSES];
    int nCourses = loadCourses(courses);
    int c = findCourse(courses, nCourses, readText("Course code: ", 11));
    if (c == -1) { cout << "Course not found.\n"; return; }
    Enrollment records[MAX_ENROLLMENTS];
    int nRecords = loadEnrollments(records);
    if (hasPrerequisites(studentId, courses[c], courses, nCourses, records, nRecords))
        cout << "All prerequisites completed.\n";
}
void exportTranscript(int studentId, const string &who) {
    Student students[MAX_STUDENTS];
    int nStudents = loadStudents(students);
    Course courses[MAX_COURSES];
    int nCourses = loadCourses(courses);
    Enrollment records[MAX_ENROLLMENTS];
    int nRecords = loadEnrollments(records);
    int s = findStudent(students, nStudents, studentId);
    if (s == -1) { cout << "Student not found.\n"; return; }
    string fileName = "transcript_" + to_string(studentId) + ".txt";
    ofstream out(fileName.c_str());
    if (!out) { cout << "Cannot create file.\n"; return; }
    out << "OFFICIAL TRANSCRIPT\nName: " << students[s].name << "\nID: " << studentId
        << "\nDepartment: " << students[s].dept << "\n" << fixed << setprecision(2);
    for (int sem = 1; sem <= MAX_SEM; sem++) {
        bool header = false;
        for (int i = 0; i < nRecords; i++) {
            const Enrollment &e = records[i];
            int c = findCourse(courses, nCourses, e.courseCode);
            if (!e.active || e.studentId != studentId || e.semester != sem || c == -1) continue;
            if (!header) { out << "\nSemester " << sem << "\n"; header = true; }
            out << "  " << left << setw(12) << e.courseCode << setw(35) << courses[c].title
                << setw(4) << courses[c].credits
                << (e.score < 0 ? string("In progress") : letterGrade(e.score)) << "\n";
        }
        if (header) out << "  Semester GPA: " << students[s].semesters[sem - 1].gpa << "\n";
    }
    out << "\nCGPA: " << cgpa(students[s]) << "\n";
    out.flush();
    logAction(who, "exported transcript " + to_string(studentId));
    cout << "Created " << fileName << endl;
}
void exportEnrollmentAudit(const string &who) {
    Enrollment records[MAX_ENROLLMENTS];
    int nRecords = loadEnrollments(records);
    ofstream out("enrollment_audit.csv");
    if (!out) { cout << "Cannot create file.\n"; return; }
    out << "StudentID,Course,Semester,Score,Status\n";
    for (int i = 0; i < nRecords; i++) {
        const Enrollment &e = records[i];
        out << e.studentId << "," << e.courseCode << "," << e.semester << ",";
        if (e.score >= 0) out << e.score;
        out << "," << (!e.active ? "Dropped" : e.score < 0 ? "Enrolled" : "Graded") << "\n";
    }
    out.flush();
    logAction(who, "exported enrollment audit");
    cout << "Created enrollment_audit.csv\n";
}

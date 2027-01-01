// Enrollment, grading, the two recursive functions and the transcript
#ifndef ACADEMIC_H
#define ACADEMIC_H
#include <string>
#include "structs.h"

bool hasPrerequisites(int studentId, const Course &c,
                      const Course courses[], int nCourses,
                      const Enrollment records[], int nRecords);
void addSemesters(const SemesterRecord sem[], int n, int &credits, double &points);
double cgpa(const Student &s);
void recalculate(Student *s, const Enrollment records[], int nRecords,
                 const Course courses[], int nCourses);                  // by pointer
void enroll(int studentId, const std::string &who);
void dropCourse(int studentId, const std::string &who);
void enterGrade(const std::string &who);
void checkPrerequisites(int studentId);
void exportTranscript(int studentId, const std::string &who);
void exportEnrollmentAudit(const std::string &who);
#endif

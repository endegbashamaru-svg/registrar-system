// Input validation and small helpers
#ifndef UTILS_H
#define UTILS_H
#include <string>

std::string readText(const std::string &prompt, int maxLen = 29);   // default parameter
int readInt(const std::string &prompt, int low = 1, int high = 999999);
double readScore(const std::string &prompt);
void setText(char *dest, const std::string &src, int size);
std::string lower(std::string s);
std::string encode(std::string s, int shift = 3);                   // default parameter
void logAction(const std::string &who, const std::string &action);

// inline helper functions
inline bool isPassing(double score) { return score >= 50; }
inline double gradePoint(double s) {
    return s >= 85 ? 4.0 : s >= 80 ? 3.75 : s >= 75 ? 3.5 : s >= 70 ? 3.0 :
           s >= 65 ? 2.75 : s >= 60 ? 2.5 : s >= 50 ? 2.0 : s >= 45 ? 1.75 :
           s >= 40 ? 1.0 : 0.0;
}
inline std::string letterGrade(double s) {
    return s >= 90 ? "A+" : s >= 85 ? "A" : s >= 80 ? "A-" : s >= 75 ? "B+" :
           s >= 70 ? "B" : s >= 65 ? "B-" : s >= 60 ? "C+" : s >= 50 ? "C" :
           s >= 45 ? "C-" : s >= 40 ? "D" : "F";
}
#endif

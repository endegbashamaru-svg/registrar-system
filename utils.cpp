#include "utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

// Reads a whole line; exits cleanly if input ends (prevents infinite loops)
static string readLine(const string &prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) { cout << "\nInput closed.\n"; exit(0); }
    return line;
}
string readText(const string &prompt, int maxLen) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty() && (int)s.length() <= maxLen) return s;
        cout << "  Enter 1 to " << maxLen << " characters.\n";
    }
}
int readInt(const string &prompt, int low, int high) {
    while (true) {
        stringstream ss(readLine(prompt));
        int n; char extra;
        if (ss >> n && !(ss >> extra) && n >= low && n <= high) return n;
        cout << "  Enter a whole number from " << low << " to " << high << ".\n";
    }
}
double readScore(const string &prompt) {
    while (true) {
        stringstream ss(readLine(prompt));
        double n; char extra;
        if (ss >> n && !(ss >> extra) && n >= 0 && n <= 100) return n;
        cout << "  Enter a score from 0 to 100.\n";
    }
}
void setText(char *dest, const string &src, int size) {
    strncpy(dest, src.c_str(), size - 1);
    dest[size - 1] = '\0';
}
string lower(string s) {
    for (size_t i = 0; i < s.length(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}
string encode(string s, int shift) {
    for (size_t i = 0; i < s.length(); i++) s[i] = s[i] + shift;
    return s;
}
void logAction(const string &who, const string &action) {
    ofstream out("audit_log.txt", ios::app);
    if (!out) { cout << "Warning: cannot write audit log.\n"; return; }
    time_t now = time(0);
    string t = ctime(&now);
    t.erase(t.length() - 1);   // remove newline
    out << "[" << t << "] " << who << ": " << action << endl;
}

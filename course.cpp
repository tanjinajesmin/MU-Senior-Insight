#include "Course.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;

Course::Course() : credit(0), semester(0) {}

Course::Course(string c, string n, string t, string d, int cr, int s)
    : code(c), name(n), teacher(t), department(d), credit(cr), semester(s) {}

string Course::toFileLine() const {
    return code + "|" + name + "|" + teacher + "|" + department + "|" +
           to_string(credit) + "|" + to_string(semester);
}

Course Course::fromFileLine(const string& line) {
    vector<string> p = split(line, '|');
    if (p.size() < 6) return Course();
    try {
        return Course(p[0], p[1], p[2], p[3], stoi(p[4]), stoi(p[5]));
    } catch (...) {
        return Course();   
    }
}

void Course::display() const {
    cout << left << setw(10) << code << setw(30) << name
         << setw(18) << teacher << setw(8) << department
         << "Cr:" << credit << "  Sem:" << semester << "\n";
}
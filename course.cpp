#include "Course.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>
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


CourseManager::CourseManager(const string& file) : fileName(file) {}

void CourseManager::load() {
    ifstream in(fileName);      
    if (!in) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Course c = Course::fromFileLine(line);
        if (c.isValid()) courses.push_back(c);
    }
}

void CourseManager::save() const {
    ofstream out(fileName);     
    for (const Course& c : courses) out << c.toFileLine() << "\n";
}

const Course* CourseManager::findByCode(const string& code) const {
    for (const Course& c : courses)
        if (toLower(c.getCode()) == toLower(code)) return &c;
    return nullptr;
}

void CourseManager::addCourse() {
    cout << "\n--- Add New Course ---\n";
    string code = readLine("Course code (e.g. CSE-2111): ");
    if (findByCode(code)) {
        cout << "This course code already exists!\n";
        return;
    }
    string name = readLine("Course name: ");
    string teacher = readLine("Teacher: ");
    string dept = readLine("Department (e.g. CSE): ");
    int credit = readInt("Credit (1-4): ", 1, 4);
    int sem = readInt("Semester (1-8): ", 1, 8);
    courses.push_back(Course(code, name, teacher, dept, credit, sem));
    save();
    cout << "Course added successfully!\n";
}

void CourseManager::viewAll() const {
    cout << "\n--- All Courses ---\n";
    if (courses.empty()) { cout << "No courses available.\n"; return; }
    for (size_t i = 0; i < courses.size(); i++) {
        cout << i + 1 << ". ";
        courses[i].display();
    }
}

void CourseManager::searchCourse() const {
    string key = toLower(readLine("Search (name/code/teacher): "));
    bool found = false;
    for (const Course& c : courses) {   // linear search
        if (toLower(c.getName()).find(key) != string::npos ||
            toLower(c.getCode()).find(key) != string::npos ||
            toLower(c.getTeacher()).find(key) != string::npos) {
            c.display();
            found = true;
        }
    }
    if (!found) cout << "Nothing found.\n";
}

void CourseManager::sortByName() {
    sort(courses.begin(), courses.end(), [](const Course& a, const Course& b) {
        return toLower(a.getName()) < toLower(b.getName());
    });
    save();
    cout << "Sorted by name.\n";
}

void CourseManager::filterCourses() const {
    cout << "1. Semester wise\n2. Department wise\n";
    int ch = readInt("Choice: ", 1, 2);
    bool found = false;
    if (ch == 1) {
        int sem = readInt("Semester (1-8): ", 1, 8);
        for (const Course& c : courses)
            if (c.getSemester() == sem) { c.display(); found = true; }
    } else {
        string d = toLower(readLine("Department: "));
        for (const Course& c : courses)
            if (toLower(c.getDepartment()) == d) { c.display(); found = true; }
    }
    if (!found) cout << "Nothing found.\n";
}
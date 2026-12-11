// Course.h -- Member 1 (Course + CourseManager)
#pragma once
#include <string>
#include <vector>
using namespace std;

class Course {
private:
    string code, name, teacher, department;
    int credit;
    int semester;
public:
    Course();
    Course(string code, string name, string teacher, string department, int credit, int semester);

    string getCode() const { return code; }
    string getName() const { return name; }
    string getTeacher() const { return teacher; }
    string getDepartment() const { return department; }
    int getCredit() const { return credit; }
    int getSemester() const { return semester; }
    bool isValid() const { return !code.empty(); }

    string toFileLine() const;
    static Course fromFileLine(const string& line);
    void display() const;
};

class CourseManager {
private:
    vector<Course> courses;
    string fileName;
public:
    CourseManager(const string& file);
    void load();
    void save() const;

    const Course* findByCode(const string& code) const;
    const vector<Course>& getCourses() const { return courses; }

    void addCourse();
    void viewAll() const;
    void searchCourse() const;
    void sortByName();
    void filterCourses() const;
};

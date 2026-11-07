#include "Course.h"
#include <fstream>
#include <limits>

void addCourse(vector<Course>& courses)
{
    Course c;

    cout << "\nEnter Course Code: ";
    getline(cin, c.courseCode);

    cout << "Enter Course Name: ";
    getline(cin, c.courseName);

    cout << "Enter Teacher Name: ";
    getline(cin, c.teacherName);

    cout << "Enter Credit Hours: ";
    cin >> c.credits;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    courses.push_back(c);

    cout << "\nCourse added successfully!\n";
}
#ifndef COURSE_H
#define COURSE_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Course
{
public:
    string courseCode;
    string courseName;
    string teacherName;
    int credits;
};

void addCourse(vector<Course>& courses);
void displayAllCourses(const vector<Course>& courses);
void searchCourse(const vector<Course>& courses);
void displayCourseDetails(const vector<Course>& courses);
void saveCoursesToFile(const vector<Course>& courses);
void loadCoursesFromFile(vector<Course>& courses);

#endif
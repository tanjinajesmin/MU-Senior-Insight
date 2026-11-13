#pragma once
#include <string>
#include <vector>
using namespace std;

enum Difficulty { EASY = 1, MEDIUM = 2, HARD = 3 };   // Enum
string difficultyToString(Difficulty d);

class Review {
private:
    string courseCode, reviewer, comment, wishIKnew;
    int rating;                       // 1-5
    Difficulty examDiff, assignDiff;
public:
    Review();
    Review(string code, string reviewer, int rating, Difficulty exam,
           Difficulty assign, string comment, string wish);

    string getCourseCode() const { return courseCode; }
    int getRating() const { return rating; }
    Difficulty getExamDiff() const { return examDiff; }
    Difficulty getAssignDiff() const { return assignDiff; }
    bool isValid() const { return !courseCode.empty(); }

    string toFileLine() const;
    static Review fromFileLine(const string&);
    void display() const;
};
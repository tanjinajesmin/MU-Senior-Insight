<<<<<<< HEAD
// Review.h  -- Member 2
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

class Tip {
private:
    string courseCode, category, text;
public:
    Tip() {}
    Tip(string code, string cat, string txt) : courseCode(code), category(cat), text(txt) {}
    string getCourseCode() const { return courseCode; }
    string toFileLine() const { return courseCode + "|" + category + "|" + text; }
    static Tip fromFileLine(const string&);
    bool isValid() const { return !courseCode.empty(); }
    void display() const;
};

class ReviewManager {
private:
    vector<Review> reviews;
    vector<Tip> tips;
    string reviewFile, tipFile;
public:
    ReviewManager(const string& reviewFile, const string& tipFile);
    void load();
    void save() const;

    void addReview(const string& code, const string& reviewer);
    void viewReviews(const string& code) const;
    void addTip(const string& code);
    void viewTips(const string& code) const;

    int reviewCount(const string& code) const;
    double avgRating(const string& code) const;
    double avgExam(const string& code) const;
    double avgAssignment(const string& code) const;
};
=======

>>>>>>> 5f99412fde8f81b8a6d9634ea377dbb893c1b826

#include "Review.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
using namespace std;

static const string DIFF_NAMES[3] = {"Easy", "Medium", "Hard"};   // Array

string difficultyToString(Difficulty d) { return DIFF_NAMES[d - 1]; }

// ---------------- Review ----------------
Review::Review() : rating(0), examDiff(MEDIUM), assignDiff(MEDIUM) {}

Review::Review(string c, string r, int rt, Difficulty e, Difficulty a, string cm, string w)
    : courseCode(c), reviewer(r), comment(cm), wishIKnew(w),
      rating(rt), examDiff(e), assignDiff(a) {}

string Review::toFileLine() const {
    return courseCode + "|" + reviewer + "|" + to_string(rating) + "|" +
           to_string((int)examDiff) + "|" + to_string((int)assignDiff) + "|" +
           comment + "|" + wishIKnew;
}

Review Review::fromFileLine(const string& line) {
    vector<string> p = split(line, '|');
    if (p.size() < 7) return Review();
    try {
        return Review(p[0], p[1], stoi(p[2]), (Difficulty)stoi(p[3]),
                      (Difficulty)stoi(p[4]), p[5], p[6]);
    } catch (...) {
        return Review();
    }
}

void Review::display() const {
    cout << "  By: " << reviewer << "  | Rating: " << rating << "/5\n"
         << "  Exam: " << difficultyToString(examDiff)
         << " | Assignment: " << difficultyToString(assignDiff) << "\n"
         << "  Experience: " << comment << "\n"
         << "  What I wish I knew: " << wishIKnew << "\n"
         << "  ----------------------------\n";
}

// ---------------- Tip ----------------
Tip Tip::fromFileLine(const string& line) {
    vector<string> p = split(line, '|');
    if (p.size() < 3) return Tip();
    return Tip(p[0], p[1], p[2]);
}
void Tip::display() const { cout << "  [" << category << "] " << text << "\n"; }
//--------ReviewManager------

ReviewManager::ReviewManager(const string& rf, const string& tf) : reviewFile(rf), tipFile(tf) {}

void ReviewManager::load() {
    string line;
    ifstream rin(reviewFile);
    while (getline(rin, line)) {
        Review r = Review::fromFileLine(line);
        if (r.isValid()) reviews.push_back(r);
    }
    ifstream tin(tipFile);
    while (getline(tin, line)) {
        Tip t = Tip::fromFileLine(line);
        if (t.isValid()) tips.push_back(t);
    }
}

void ReviewManager::save() const {
    ofstream rout(reviewFile);
    for (const Review& r : reviews) rout << r.toFileLine() << "\n";
    ofstream tout(tipFile);
    for (const Tip& t : tips) tout << t.toFileLine() << "\n";
}

void ReviewManager::addReview(const string& code, const string& reviewer) {
    cout << "\n--- Add Review for " << code << " ---\n";
    int rating = readInt("Rating (1-5): ", 1, 5);
    int exam = readInt("Exam difficulty (1=Easy, 2=Medium, 3=Hard): ", 1, 3);
    int assign = readInt("Assignment difficulty (1=Easy, 2=Medium, 3=Hard): ", 1, 3);
    string comment = readLine("Course experience: ");
    string wish = readLine("What I wish I knew: ");
    reviews.push_back(Review(code, reviewer, rating, (Difficulty)exam,
                             (Difficulty)assign, comment, wish));
    save();
    cout << "Review saved successfully!\n";
}

void ReviewManager::viewReviews(const string& code) const {
    cout << "\n--- Reviews for " << code << " ---\n";
    bool found = false;
    for (const Review& r : reviews)
        if (toLower(r.getCourseCode()) == toLower(code)) { r.display(); found = true; }
    if (!found) cout << "There are no review yet.\n";
    else cout << "Average rating: " << avgRating(code) << "/5\n";
}
void ReviewManager::addTip(const string& code) {
    cout << "1. Exam\n2. Lab/Assignment\n3. Course advice\n";
    int c = readInt("Category: ", 1, 3);
    string cat = (c == 1) ? "Exam" : (c == 2) ? "Lab/Assignment" : "Advice";
    string text = readLine("Tip likhun: ");
    tips.push_back(Tip(code, cat, text));
    save();
    cout << "Tip saved successfully!\n";
}

void ReviewManager::viewTips(const string& code) const {
    cout << "\n--- Senior Tips for " << code << " ---\n";
    bool found = false;
    for (const Tip& t : tips)
        if (toLower(t.getCourseCode()) == toLower(code)) { t.display(); found = true; }
    if (!found) cout << "No Tips.\n";
}

int ReviewManager::reviewCount(const string& code) const {
    int n = 0;
    for (const Review& r : reviews)
        if (toLower(r.getCourseCode()) == toLower(code)) n++;
    return n;
}

double ReviewManager::avgRating(const string& code) const {
    int n = reviewCount(code);
    if (n == 0) return 0;
    double sum = 0;
    for (const Review& r : reviews)
        if (toLower(r.getCourseCode()) == toLower(code)) sum += r.getRating();
    return sum / n;
}

double ReviewManager::avgExam(const string& code) const {
    int n = reviewCount(code);
    if (n == 0) return 0;
    double sum = 0;
    for (const Review& r : reviews)
        if (toLower(r.getCourseCode()) == toLower(code)) sum += r.getExamDiff();
    return sum / n;
}

double ReviewManager::avgAssignment(const string& code) const {
    int n = reviewCount(code);
    if (n == 0) return 0;
    double sum = 0;
    for (const Review& r : reviews)
        if (toLower(r.getCourseCode()) == toLower(code)) sum += r.getAssignDiff();
    return sum / n;
}

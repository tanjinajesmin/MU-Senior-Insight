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
// main.cpp  -- Member 3 (Menu + Integration + Compare + Sort by Rating)
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include "Course.h"
#include "Review.h"
#include "Resource.h"
#include "Utils.h"
using namespace std;

struct User {            // Structure
    string name;
    string id;
};

const string MENU[10] = {   // Array
    "View All Courses", "Search Course", "View Course Reviews",
    "Add Course Review", "Add Study Resources", "View Senior Tips",
    "Add Senior Tip", "Compare Courses", "Sort Courses by Rating", "More (Add Course / Sort / Filter)"
};

User login() {
    User u;
    cout << "========== MU SENIOR INSIGHT ==========\n";
    u.name = readLine("Apnar naam: ");
    u.id = readLine("Student ID: ");
    cout << "Welcome, " << u.name << "!\n";
    return u;
}

// Course code nibe, valid na hole empty string return korbe
string askCourseCode(const CourseManager& cm) {
    string code = readLine("Course code: ");
    const Course* c = cm.findByCode(code);
    if (!c) {
        cout << "There are no courses in this code.\n";
        return "";
    }
    return c->getCode();
}

void compareCourses(const CourseManager& cm, const ReviewManager& rm) {
    cout << "\n--- Compare Two Courses ---\n";
    string a = askCourseCode(cm);
    if (a.empty()) return;
    string b = askCourseCode(cm);
    if (b.empty()) return;
    const Course* c1 = cm.findByCode(a);
    const Course* c2 = cm.findByCode(b);

    cout << fixed << setprecision(1);
    cout << left << setw(22) << "" << setw(36) << c1->getCode() << c2->getCode() << "\n";
    cout << left << setw(22) << "Name" << setw(36) << c1->getName() << c2->getName() << "\n";
    cout << left << setw(22) << "Credit" << setw(36) << c1->getCredit() << c2->getCredit() << "\n";
    cout << left << setw(22) << "Avg Rating" << setw(36) << rm.avgRating(a) << rm.avgRating(b) << "\n";
    cout << left << setw(22) << "Exam Difficulty" << setw(36) << rm.avgExam(a) << rm.avgExam(b) << "\n";
    cout << left << setw(22) << "Assignment Difficulty" << setw(36) << rm.avgAssignment(a) << rm.avgAssignment(b) << "\n";
}

struct RatedCourse {
    const Course* course;
    double rating;
};

void sortByRating(const CourseManager& cm, const ReviewManager& rm) {
    vector<RatedCourse> list;
    for (const Course& c : cm.getCourses())
        list.push_back({&c, rm.avgRating(c.getCode())});

    // Selection sort (Searching & Sorting topic) -- descending
    for (size_t i = 0; i < list.size(); i++) {
        size_t best = i;
        for (size_t j = i + 1; j < list.size(); j++)
            if (list[j].rating > list[best].rating) best = j;
        swap(list[i], list[best]);
    }

    cout << "\n--- Courses by Rating (High -> Low) ---\n" << fixed << setprecision(1);
    for (const RatedCourse& rc : list)
        cout << left << setw(10) << rc.course->getCode() << setw(36)
             << rc.course->getName() << " " << rc.rating << "/5\n";
}

void moreMenu(CourseManager& cm) {
    cout << "\n1. Add Course\n2. Sort by Name\n3. Filter (Semester/Department)\n4. Back\n";
    int ch = readInt("Choice: ", 1, 4);
    if (ch == 1) cm.addCourse();
    else if (ch == 2) cm.sortByName();
    else if (ch == 3) cm.filterCourses();
}

int main() {
    CourseManager cm("data/courses.txt");
    ReviewManager rm("data/reviews.txt", "data/tips.txt");
    ResourceManager res("data/resources.txt");
    cm.load();
    rm.load();
    res.load();

    User user = login();

    while (true) {
        cout << "\n================ MAIN MENU ================\n";
        for (int i = 0; i < 10; i++) cout << i + 1 << ". " << MENU[i] << "\n";
        cout << "0. Exit\n";
        int ch = readInt("Enter your choice: ", 0, 10);
        if (ch == 0) {
            cout << "Dhonnobad! Together for a Better Academic Journey.\n";
            break;
        }
        string code;
        switch (ch) {
            case 1: cm.viewAll(); break;
            case 2: cm.searchCourse(); break;
            case 3: code = askCourseCode(cm); if (!code.empty()) rm.viewReviews(code); break;
            case 4: code = askCourseCode(cm); if (!code.empty()) rm.addReview(code, user.name); break;
            case 5:
                code = askCourseCode(cm);
                if (!code.empty()) {
                    res.viewResources(code);
                    if (readInt("Notun resource add korben? (1=Yes, 0=No): ", 0, 1) == 1)
                        res.addResource(code);
                }
                break;
            case 6: code = askCourseCode(cm); if (!code.empty()) rm.viewTips(code); break;
            case 7: code = askCourseCode(cm); if (!code.empty()) rm.addTip(code); break;
            case 8: compareCourses(cm, rm); break;
            case 9: sortByRating(cm, rm); break;
            case 10: moreMenu(cm); break;
        }
    }
    return 0;
}

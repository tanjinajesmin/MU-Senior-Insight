// Utils.h  -- Member 3 (Input Validation + helper functions)
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;

// Number input validation (cin fail hole abar chaibe)
inline int readInt(const string& prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) {
            cin.ignore(10000, '\n');
            return v;
        }
        cout << "  Invalid input! " << lo << " theke " << hi << " er moddhe number din.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Empty string reject kore, '|' ke '/' kore dey (file delimiter safe rakhar jonno)
inline string readLine(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!s.empty()) {
            replace(s.begin(), s.end(), '|', '/');
            return s;
        }
        cout << "  Khali rakha jabe na!\n";
    }
}

inline string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

inline vector<string> split(const string& line, char delim) {
    vector<string> parts;
    string item;
    stringstream ss(line);
    while (getline(ss, item, delim)) parts.push_back(item);
    return parts;
}

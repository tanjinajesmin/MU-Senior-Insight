// Resource.cpp  -- Member 3
#include "Resource.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
using namespace std;

string resourceTypeToString(ResourceType t) {
    switch (t) {
        case BOOK: return "Book";
        case YOUTUBE: return "YouTube";
        case NOTES: return "Notes";
        case PREVIOUS_QUESTION: return "Previous Question";
    }
    return "Other";
}

Resource::Resource() : type(BOOK) {}
Resource::Resource(string c, ResourceType t, string ti, string l)
    : courseCode(c), title(ti), link(l), type(t) {}

string Resource::toFileLine() const {
    return courseCode + "|" + to_string((int)type) + "|" + title + "|" + link;
}

Resource Resource::fromFileLine(const string& line) {
    vector<string> p = split(line, '|');
    if (p.size() < 4) return Resource();
    try {
        return Resource(p[0], (ResourceType)stoi(p[1]), p[2], p[3]);
    } catch (...) {
        return Resource();
    }
}

void Resource::display() const {
    cout << "  [" << resourceTypeToString(type) << "] " << title << "\n"
         << "      Link/Info: " << link << "\n";
}

ResourceManager::ResourceManager(const string& file) : fileName(file) {}

void ResourceManager::load() {
    ifstream in(fileName);
    string line;
    while (getline(in, line)) {
        Resource r = Resource::fromFileLine(line);
        if (r.isValid()) items.push_back(r);
    }
}

void ResourceManager::save() const {
    ofstream out(fileName);
    for (const Resource& r : items) out << r.toFileLine() << "\n";
}

void ResourceManager::addResource(const string& code) {
    cout << "1. Book\n2. YouTube\n3. Notes\n4. Previous Question\n";
    int t = readInt("Type: ", 1, 4);
    string title = readLine("Title: ");
    string link = readLine("Link / details: ");
    items.push_back(Resource(code, (ResourceType)t, title, link));
    save();
    cout << "Resource added successfully!\n";
}

void ResourceManager::viewResources(const string& code) const {
    cout << "\n--- Study Resources for " << code << " ---\n";
    bool found = false;
    for (const Resource& r : items)
        if (toLower(r.getCourseCode()) == toLower(code)) { r.display(); found = true; }
    if (!found) cout << "No resources available.\n";
}

// Resource.h  -- Member 3
#pragma once
#include <string>
#include <vector>
using namespace std;

enum ResourceType { BOOK = 1, YOUTUBE = 2, NOTES = 3, PREVIOUS_QUESTION = 4 };
string resourceTypeToString(ResourceType t);

class Resource {
private:
    string courseCode, title, link;
    ResourceType type;
public:
    Resource();
    Resource(string code, ResourceType type, string title, string link);
    string getCourseCode() const { return courseCode; }
    bool isValid() const { return !courseCode.empty(); }
    string toFileLine() const;
    static Resource fromFileLine(const string&);
    void display() const;
};

class ResourceManager {
private:
    vector<Resource> items;
    string fileName;
public:
    ResourceManager(const string& file);
    void load();
    void save() const;
    void addResource(const string& code);
    void viewResources(const string& code) const;
};


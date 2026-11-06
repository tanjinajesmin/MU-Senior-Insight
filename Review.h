#ifndef REVIEW_H
#define REVIEW_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Review
{
    string courseID;
    string reviewerName;
    string reviewText;
    int difficultyRating;
    int examDifficulty;
    int assignmentDifficulty;
};

void addReview();
void viewReviews();
void searchReviewsByCourseID();
double calculateAverageRating(string courseID);

#endif
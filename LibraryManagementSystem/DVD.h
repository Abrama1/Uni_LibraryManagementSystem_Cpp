#pragma once

#include "LibraryItem.h"
#include <string>
using namespace std;

class DVD : public LibraryItem
{
private:
    int duration;
    string ageRating;

public:
    DVD(int id, const string& title, const string& director, int publicationYear,
        bool available, int duration, const string& ageRating);

    void display() const override;
    string getType() const override;
    void saveToFile(ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;

    int getDuration() const;
    string getAgeRating() const;
};
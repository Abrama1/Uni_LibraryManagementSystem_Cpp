#include "DVD.h"
#include "Exceptions.h"

#include <iostream>
using namespace std;

DVD::DVD(int id, const string& title, const string& director, int publicationYear,
    bool available, int duration, const string& ageRating)
    : LibraryItem(id, title, director, publicationYear, available)
{
    if (duration <= 0)
    {
        throw InvalidInputException("Duration must be positive.");
    }

    validateText(ageRating, "Age rating");

    this->duration = duration;
    this->ageRating = ageRating;
}

void DVD::display() const
{
    displayBasicInfo();
    cout << "Duration: " << duration << " minutes" << endl;
    cout << "Age Rating: " << ageRating << endl;
    cout << "Late Fee: 1.00 GEL per day" << endl;
}

string DVD::getType() const
{
    return "DVD";
}

void DVD::saveToFile(ofstream& out) const
{
    out << "DVD|"
        << id << "|"
        << title << "|"
        << creator << "|"
        << publicationYear << "|"
        << available << "|"
        << duration << "|"
        << ageRating << "|"
        << borrowerName << "|"
        << borrowDate << endl;
}

double DVD::calculateLateFee(int overdueDays) const
{
    if (overdueDays < 0)
    {
        throw InvalidInputException("Overdue days cannot be negative.");
    }

    return overdueDays * 1.00;
}

int DVD::getDuration() const
{
    return duration;
}

string DVD::getAgeRating() const
{
    return ageRating;
}
#include "Magazine.h"
#include "Exceptions.h"

#include <iostream>
using namespace std;

Magazine::Magazine(int id, const string& title, const string& publisher, int publicationYear,
    bool available, int issueNumber, const string& month)
    : LibraryItem(id, title, publisher, publicationYear, available)
{
    if (issueNumber <= 0)
    {
        throw InvalidInputException("Issue number must be positive.");
    }

    validateText(month, "Month");

    this->issueNumber = issueNumber;
    this->month = month;
}

void Magazine::display() const
{
    displayBasicInfo();
    cout << "Issue Number: " << issueNumber << endl;
    cout << "Month: " << month << endl;
    cout << "Late Fee: 0.30 GEL per day" << endl;
}

string Magazine::getType() const
{
    return "Magazine";
}

void Magazine::saveToFile(ofstream& out) const
{
    out << "Magazine|"
        << id << "|"
        << title << "|"
        << creator << "|"
        << publicationYear << "|"
        << available << "|"
        << issueNumber << "|"
        << month << "|"
        << borrowerName << "|"
        << borrowDate << endl;
}

double Magazine::calculateLateFee(int overdueDays) const
{
    if (overdueDays < 0)
    {
        throw InvalidInputException("Overdue days cannot be negative.");
    }

    return overdueDays * 0.30;
}

int Magazine::getIssueNumber() const
{
    return issueNumber;
}

string Magazine::getMonth() const
{
    return month;
}
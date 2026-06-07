#pragma once

#include "LibraryItem.h"
#include <string>
using namespace std;

class Magazine : public LibraryItem
{
private:
    int issueNumber;
    string month;

public:
    Magazine(int id, const string& title, const string& publisher, int publicationYear,
        bool available, int issueNumber, const string& month);

    void display() const override;
    string getType() const override;
    void saveToFile(ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;

    int getIssueNumber() const;
    string getMonth() const;
};
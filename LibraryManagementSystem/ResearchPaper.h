#pragma once

#include "LibraryItem.h"
#include <string>
using namespace std;

class ResearchPaper : public LibraryItem
{
private:
    string journalOrConference;
    string doi;

public:
    ResearchPaper(int id, const string& title, const string& author, int publicationYear,
        bool available, const string& journalOrConference, const string& doi);

    void display() const override;
    string getType() const override;
    void saveToFile(ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;

    string getJournalOrConference() const;
    string getDoi() const;
};
#include "ResearchPaper.h"
#include "Exceptions.h"

#include <iostream>
using namespace std;

ResearchPaper::ResearchPaper(int id, const string& title, const string& author, int publicationYear,
    bool available, const string& journalOrConference, const string& doi)
    : LibraryItem(id, title, author, publicationYear, available)
{
    validateText(journalOrConference, "Journal or conference");
    validateText(doi, "DOI");

    this->journalOrConference = journalOrConference;
    this->doi = doi;
}

void ResearchPaper::display() const
{
    displayBasicInfo();
    cout << "Journal/Conference: " << journalOrConference << endl;
    cout << "DOI: " << doi << endl;
    cout << "Late Fee: 0.20 GEL per day" << endl;
}

string ResearchPaper::getType() const
{
    return "ResearchPaper";
}

void ResearchPaper::saveToFile(ofstream& out) const
{
    out << "ResearchPaper|"
        << id << "|"
        << title << "|"
        << creator << "|"
        << publicationYear << "|"
        << available << "|"
        << journalOrConference << "|"
        << doi << "|"
        << borrowerName << "|"
        << borrowDate << endl;
}

double ResearchPaper::calculateLateFee(int overdueDays) const
{
    if (overdueDays < 0)
    {
        throw InvalidInputException("Overdue days cannot be negative.");
    }

    return overdueDays * 0.20;
}

string ResearchPaper::getJournalOrConference() const
{
    return journalOrConference;
}

string ResearchPaper::getDoi() const
{
    return doi;
}
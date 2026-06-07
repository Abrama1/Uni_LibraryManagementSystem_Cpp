#pragma once

#include "LibraryItem.h"
#include <string>
using namespace std;

class Book : public LibraryItem
{
private:
    int pages;
    string genre;

public:
    Book(int id, const string& title, const string& author, int publicationYear,
        bool available, int pages, const string& genre);

    void display() const override;
    string getType() const override;
    void saveToFile(ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;

    int getPages() const;
    string getGenre() const;
};
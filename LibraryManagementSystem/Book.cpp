#include "Book.h"
#include "Exceptions.h"

#include <iostream>
using namespace std;

Book::Book(int id, const string& title, const string& author, int publicationYear,
    bool available, int pages, const string& genre)
    : LibraryItem(id, title, author, publicationYear, available)
{
    if (pages <= 0)
    {
        throw InvalidInputException("Pages must be positive.");
    }

    validateText(genre, "Genre");

    this->pages = pages;
    this->genre = genre;
}

void Book::display() const
{
    displayBasicInfo();
    cout << "Pages: " << pages << endl;
    cout << "Genre: " << genre << endl;
    cout << "Late Fee: 0.50 GEL per day" << endl;
}

string Book::getType() const
{
    return "Book";
}

void Book::saveToFile(ofstream& out) const
{
    out << "Book|"
        << id << "|"
        << title << "|"
        << creator << "|"
        << publicationYear << "|"
        << available << "|"
        << pages << "|"
        << genre << "|"
        << borrowerName << "|"
        << borrowDate << endl;
}

double Book::calculateLateFee(int overdueDays) const
{
    if (overdueDays < 0)
    {
        throw InvalidInputException("Overdue days cannot be negative.");
    }

    return overdueDays * 0.50;
}

int Book::getPages() const
{
    return pages;
}

string Book::getGenre() const
{
    return genre;
}
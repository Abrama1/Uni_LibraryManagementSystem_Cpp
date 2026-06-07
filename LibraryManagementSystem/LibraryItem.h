#pragma once

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// LibraryItem is the abstract base class of the project.
// It stores the common information that every library item has.
// Book, Magazine, DVD, and ResearchPaper will inherit from this class.

class LibraryItem
{
protected:
    int id;
    string title;
    string creator;
    int publicationYear;
    bool available;

    // These fields are used when an item is borrowed.
    string borrowerName;
    string borrowDate;

public:
    // Constructor
    LibraryItem(int id, const string& title, const string& creator, int publicationYear, bool available = true);

    // Virtual destructor is needed because we will store derived objects using base-class pointers.
    virtual ~LibraryItem();

    // Pure virtual functions.
    // These make LibraryItem an abstract class.
    virtual void display() const = 0;
    virtual string getType() const = 0;
    virtual void saveToFile(ofstream& out) const = 0;
    virtual double calculateLateFee(int overdueDays) const = 0;

    // Getters
    int getId() const;
    string getTitle() const;
    string getCreator() const;
    int getPublicationYear() const;
    bool isAvailable() const;
    string getBorrowerName() const;
    string getBorrowDate() const;

    // Setters with validation
    void setTitle(const string& title);
    void setCreator(const string& creator);
    void setPublicationYear(int year);

    // Borrow and return helper functions
    void borrowItem(const string& borrowerName, const string& borrowDate);
    void returnItem();

    // Common display helper
    void displayBasicInfo() const;

    // Operator overloading
    // operator< compares items by publication year.
    bool operator<(const LibraryItem& other) const;

    // operator== compares items by ID.
    bool operator==(const LibraryItem& other) const;

    // Friend function for output.
    friend ostream& operator<<(ostream& out, const LibraryItem& item);

protected:
    // Validation helper functions
    void validateId(int id) const;
    void validateText(const string& value, const string& fieldName) const;
    void validateYear(int year) const;
};
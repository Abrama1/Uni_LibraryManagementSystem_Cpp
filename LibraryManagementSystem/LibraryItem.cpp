#include "LibraryItem.h"
#include "Exceptions.h"

#include <ctime>
#include <iomanip>
using namespace std;

// Constructor for the base class.
// It validates the common fields before saving them.
LibraryItem::LibraryItem(int id, const string& title, const string& creator, int publicationYear, bool available)
{
    validateId(id);
    validateText(title, "Title");
    validateText(creator, "Creator");
    validateYear(publicationYear);

    this->id = id;
    this->title = title;
    this->creator = creator;
    this->publicationYear = publicationYear;
    this->available = available;
}

// Virtual destructor.
// It is empty, but needed for safe polymorphic deletion.
LibraryItem::~LibraryItem()
{
}

// Getters
int LibraryItem::getId() const
{
    return id;
}

string LibraryItem::getTitle() const
{
    return title;
}

string LibraryItem::getCreator() const
{
    return creator;
}

int LibraryItem::getPublicationYear() const
{
    return publicationYear;
}

bool LibraryItem::isAvailable() const
{
    return available;
}

string LibraryItem::getBorrowerName() const
{
    return borrowerName;
}

string LibraryItem::getBorrowDate() const
{
    return borrowDate;
}

// Setters
void LibraryItem::setTitle(const string& title)
{
    validateText(title, "Title");
    this->title = title;
}

void LibraryItem::setCreator(const string& creator)
{
    validateText(creator, "Creator");
    this->creator = creator;
}

void LibraryItem::setPublicationYear(int year)
{
    validateYear(year);
    this->publicationYear = year;
}

// Marks the item as borrowed.
// This function is shared by all derived classes.
void LibraryItem::borrowItem(const string& borrowerName, const string& borrowDate)
{
    if (!available)
    {
        throw UnavailableItemException("This item is already borrowed.");
    }

    validateText(borrowerName, "Borrower name");
    validateText(borrowDate, "Borrow date");

    this->borrowerName = borrowerName;
    this->borrowDate = borrowDate;
    this->available = false;
}

// Marks the item as available again.
void LibraryItem::returnItem()
{
    if (available)
    {
        throw InvalidInputException("This item is not currently borrowed.");
    }

    borrowerName = "";
    borrowDate = "";
    available = true;
}

// Displays the common fields.
// Derived classes will call this function and then display their own extra fields.
void LibraryItem::displayBasicInfo() const
{
    cout << "Type: " << getType() << endl;
    cout << "ID: " << id << endl;
    cout << "Title: " << title << endl;
    cout << "Creator: " << creator << endl;
    cout << "Publication Year: " << publicationYear << endl;
    cout << "Status: " << (available ? "Available" : "Borrowed") << endl;

    if (!available)
    {
        cout << "Borrower: " << borrowerName << endl;
        cout << "Borrow Date: " << borrowDate << endl;
    }
}

// Compares two library items by publication year.
bool LibraryItem::operator<(const LibraryItem& other) const
{
    return this->publicationYear < other.publicationYear;
}

// Compares two library items by ID.
bool LibraryItem::operator==(const LibraryItem& other) const
{
    return this->id == other.id;
}

// Prints one item using the display function.
// This demonstrates operator overloading.
ostream& operator<<(ostream& out, const LibraryItem& item)
{
    out << "[" << item.getType() << "] "
        << item.id << " - "
        << item.title << " by "
        << item.creator << " ("
        << item.publicationYear << ")";

    return out;
}

// ID must be positive.
void LibraryItem::validateId(int id) const
{
    if (id <= 0)
    {
        throw InvalidInputException("ID must be a positive number.");
    }
}

// Text fields cannot be empty.
void LibraryItem::validateText(const string& value, const string& fieldName) const
{
    if (value.empty())
    {
        throw InvalidInputException(fieldName + " cannot be empty.");
    }
}

// Publication year should be reasonable.
// I used 1450 because printing started around that time.
void LibraryItem::validateYear(int year) const
{
    time_t now = time(0);
    tm localTime;

#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif

    int currentYear = localTime.tm_year + 1900;

    if (year < 1450 || year > currentYear)
    {
        throw InvalidInputException("Publication year must be between 1450 and the current year.");
    }
}
#include <iostream>
#include <memory>
#include <exception>
#include <vector>
#include <iomanip>

#include "LibraryManager.h"
#include "LibraryItem.h"
#include "Book.h"
#include "Magazine.h"
#include "DVD.h"
#include "ResearchPaper.h"
#include "Utils.h"
#include "Exceptions.h"

using namespace std;

void showMenu()
{
    cout << endl;
    cout << "========== Library Management System ==========" << endl;
    cout << "1. Add new library item" << endl;
    cout << "2. Display all library items" << endl;
    cout << "3. Search library items" << endl;
    cout << "4. Borrow item" << endl;
    cout << "5. Return item" << endl;
    cout << "0. Exit" << endl;
    cout << "===============================================" << endl;
}

unique_ptr<LibraryItem> createBook()
{
    int id = readInt("Enter ID: ");
    string title = readText("Enter title: ");
    string author = readText("Enter author: ");
    int year = readInt("Enter publication year: ");
    int pages = readInt("Enter number of pages: ");
    string genre = readText("Enter genre: ");

    return make_unique<Book>(id, title, author, year, true, pages, genre);
}

unique_ptr<LibraryItem> createMagazine()
{
    int id = readInt("Enter ID: ");
    string title = readText("Enter title: ");
    string publisher = readText("Enter publisher: ");
    int year = readInt("Enter publication year: ");
    int issueNumber = readInt("Enter issue number: ");
    string month = readText("Enter month: ");

    return make_unique<Magazine>(id, title, publisher, year, true, issueNumber, month);
}

unique_ptr<LibraryItem> createDVD()
{
    int id = readInt("Enter ID: ");
    string title = readText("Enter title: ");
    string director = readText("Enter director: ");
    int year = readInt("Enter publication year: ");
    int duration = readInt("Enter duration in minutes: ");
    string ageRating = readText("Enter age rating: ");

    return make_unique<DVD>(id, title, director, year, true, duration, ageRating);
}

unique_ptr<LibraryItem> createResearchPaper()
{
    int id = readInt("Enter ID: ");
    string title = readText("Enter title: ");
    string author = readText("Enter author: ");
    int year = readInt("Enter publication year: ");
    string journalOrConference = readText("Enter journal/conference: ");
    string doi = readText("Enter DOI: ");

    return make_unique<ResearchPaper>(id, title, author, year, true, journalOrConference, doi);
}

void addItemMenu(LibraryManager& library)
{
    cout << endl;
    cout << "Choose item type:" << endl;
    cout << "1. Book" << endl;
    cout << "2. Magazine" << endl;
    cout << "3. DVD" << endl;
    cout << "4. Research Paper" << endl;

    int choice = readInt("Enter choice: ");

    unique_ptr<LibraryItem> item = nullptr;

    switch (choice)
    {
    case 1:
        item = createBook();
        break;

    case 2:
        item = createMagazine();
        break;

    case 3:
        item = createDVD();
        break;

    case 4:
        item = createResearchPaper();
        break;

    default:
        cout << "Invalid item type." << endl;
        return;
    }

    library.addItem(move(item));
    cout << "Item added successfully." << endl;
}

void displaySearchResults(const vector<LibraryItem*>& results)
{
    if (results.empty())
    {
        cout << "No matching items found." << endl;
        return;
    }

    cout << endl;
    cout << "Search Results" << endl;
    cout << "--------------" << endl;

    for (size_t i = 0; i < results.size(); i++)
    {
        cout << "Result #" << i + 1 << endl;
        results[i]->display();
        cout << endl;
    }
}

void searchMenu(LibraryManager& library)
{
    cout << endl;
    cout << "Search by:" << endl;
    cout << "1. ID" << endl;
    cout << "2. Title keyword" << endl;
    cout << "3. Creator / author / publisher / director" << endl;
    cout << "4. Publication year" << endl;
    cout << "5. Item type" << endl;

    int choice = readInt("Enter choice: ");

    switch (choice)
    {
    case 1:
    {
        int id = readInt("Enter ID: ");
        LibraryItem* item = library.findItemById(id);

        if (item == nullptr)
        {
            cout << "Item not found." << endl;
        }
        else
        {
            cout << endl;
            item->display();
        }

        break;
    }

    case 2:
    {
        string keyword = readText("Enter title keyword: ");
        vector<LibraryItem*> results = library.searchByTitle(keyword);
        displaySearchResults(results);
        break;
    }

    case 3:
    {
        string keyword = readText("Enter creator keyword: ");
        vector<LibraryItem*> results = library.searchByCreator(keyword);
        displaySearchResults(results);
        break;
    }

    case 4:
    {
        int year = readInt("Enter publication year: ");
        vector<LibraryItem*> results = library.searchByYear(year);
        displaySearchResults(results);
        break;
    }

    case 5:
    {
        string type = readText("Enter type (Book, Magazine, DVD, ResearchPaper): ");
        vector<LibraryItem*> results = library.searchByType(type);
        displaySearchResults(results);
        break;
    }

    default:
        cout << "Invalid search option." << endl;
        break;
    }
}

void borrowItemMenu(LibraryManager& library)
{
    int id = readInt("Enter item ID to borrow: ");
    string borrowerName = readText("Enter borrower name: ");
    string borrowDate = readText("Enter borrow date: ");

    library.borrowItem(id, borrowerName, borrowDate);

    cout << "Item borrowed successfully." << endl;
}

void returnItemMenu(LibraryManager& library)
{
    int id = readInt("Enter item ID to return: ");
    int overdueDays = readInt("Enter overdue days: ");

    double fee = library.returnItem(id, overdueDays);

    cout << fixed << setprecision(2);
    cout << "Item returned successfully." << endl;
    cout << "Late fee: " << fee << " GEL" << endl;
}

int main()
{
    LibraryManager library;
    bool running = true;

    while (running)
    {
        showMenu();

        int choice = readInt("Enter choice: ");

        try
        {
            switch (choice)
            {
            case 1:
                addItemMenu(library);
                break;

            case 2:
                library.displayAll();
                break;

            case 3:
                searchMenu(library);
                break;

            case 4:
                borrowItemMenu(library);
                break;

            case 5:
                returnItemMenu(library);
                break;

            case 0:
                running = false;
                cout << "Program closed." << endl;
                break;

            default:
                cout << "Invalid choice. Try again." << endl;
                break;
            }
        }
        catch (const exception& ex)
        {
            cout << "Error: " << ex.what() << endl;
        }
    }

    return 0;
}
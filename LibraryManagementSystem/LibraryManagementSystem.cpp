#include <iostream>
#include <memory>
#include <exception>

#include "LibraryManager.h"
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
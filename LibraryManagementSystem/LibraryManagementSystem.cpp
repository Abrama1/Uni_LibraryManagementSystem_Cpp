#include <iostream>
#include <memory>

#include "LibraryManager.h"
#include "Book.h"
#include "Magazine.h"
#include "DVD.h"
#include "ResearchPaper.h"
#include "Exceptions.h"

using namespace std;

int main()
{
    LibraryManager library;

    try
    {
        library.addItem(make_unique<Book>(101, "Introduction to C++", "John Smith", 2021, true, 450, "Programming"));
        library.addItem(make_unique<Magazine>(120, "National Geographic", "National Geographic Society", 2023, true, 58, "March"));
        library.addItem(make_unique<DVD>(205, "The Imitation Game", "Morten Tyldum", 2014, true, 114, "PG-13"));
        library.addItem(make_unique<ResearchPaper>(310, "AI in Education", "M. Brown", 2022, true, "ACM Computing Surveys", "10.1234/example"));
        library.addItem(make_unique<Book>(101, "Duplicate Book", "Someone", 2020, true, 200, "Test")); // This should fail ID already exists exception

        library.displayAll();

        cout << "Total items: " << library.getItemCount() << endl;
    }
    catch (const exception& ex)
    {
        cout << "Error: " << ex.what() << endl;
    }

    return 0;
}
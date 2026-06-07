#include <iostream>

#include "Book.h"
#include "Magazine.h"
#include "DVD.h"
#include "ResearchPaper.h"

using namespace std;

int main()
{
    cout << "Library Management System" << endl;
    cout << "Derived classes test" << endl << endl;

    Book book(101, "Introduction to C++", "John Smith", 2021, true, 450, "Programming");
    Magazine magazine(120, "National Geographic", "National Geographic Society", 2023, true, 58, "March");
    DVD dvd(205, "The Imitation Game", "Morten Tyldum", 2014, true, 114, "PG-13");
    ResearchPaper paper(310, "AI in Education", "M. Brown", 2022, true, "ACM Computing Surveys", "10.1234/example");

    book.display();
    cout << endl;

    magazine.display();
    cout << endl;

    dvd.display();
    cout << endl;

    paper.display();
    cout << endl;

    return 0;
}
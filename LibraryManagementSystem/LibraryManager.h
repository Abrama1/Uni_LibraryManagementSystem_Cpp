#pragma once

#include "LibraryItem.h"

#include <vector>
#include <memory>
#include <string>
using namespace std;

class LibraryManager
{
private:
    vector<unique_ptr<LibraryItem>> items;

public:
    void addItem(unique_ptr<LibraryItem> item);
    void displayAll() const;

    LibraryItem* findItemById(int id) const;
    bool isIdUnique(int id) const;

    vector<LibraryItem*> searchByTitle(const string& keyword) const;
    vector<LibraryItem*> searchByCreator(const string& keyword) const;
    vector<LibraryItem*> searchByYear(int year) const;
    vector<LibraryItem*> searchByType(const string& type) const;

    void borrowItem(int id, const string& borrowerName, const string& borrowDate);
    double returnItem(int id, int overdueDays);

    void deleteItemById(int id);
    void deleteItemByIndex(int index);

    void sortByTitle();
    void sortByYear();
    void sortByType();
    void sortByAvailability();

    void generateReport() const;
    void exportReportToFile(const string& filename) const;

    void saveItemsToFile(const string& filename) const;
    int loadItemsFromFile(const string& filename);

    int getItemCount() const;
};
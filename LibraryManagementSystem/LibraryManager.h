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

    int getItemCount() const;
};
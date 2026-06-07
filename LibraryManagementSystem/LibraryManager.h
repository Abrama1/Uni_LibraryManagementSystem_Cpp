#pragma once

#include "LibraryItem.h"

#include <vector>
#include <memory>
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

    int getItemCount() const;
};
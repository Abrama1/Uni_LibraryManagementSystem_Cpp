#include "LibraryManager.h"
#include "Exceptions.h"

#include <iostream>
using namespace std;

void LibraryManager::addItem(unique_ptr<LibraryItem> item)
{
    if (item == nullptr)
    {
        throw InvalidInputException("Item cannot be empty.");
    }

    if (!isIdUnique(item->getId()))
    {
        throw DuplicateIdException("Item with this ID already exists.");
    }

    items.push_back(move(item));
}

void LibraryManager::displayAll() const
{
    if (items.empty())
    {
        cout << "Library is empty." << endl;
        return;
    }

    cout << "All Library Items" << endl;
    cout << "-----------------" << endl;

    for (size_t i = 0; i < items.size(); i++)
    {
        cout << "Item #" << i + 1 << endl;
        items[i]->display();
        cout << endl;
    }
}

LibraryItem* LibraryManager::findItemById(int id) const
{
    for (const auto& item : items)
    {
        if (item->getId() == id)
        {
            return item.get();
        }
    }

    return nullptr;
}

bool LibraryManager::isIdUnique(int id) const
{
    return findItemById(id) == nullptr;
}

int LibraryManager::getItemCount() const
{
    return static_cast<int>(items.size());
}
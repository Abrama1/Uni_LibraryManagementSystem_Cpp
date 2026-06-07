#include "LibraryManager.h"
#include "Exceptions.h"
#include "Utils.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <utility>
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

vector<LibraryItem*> LibraryManager::searchByTitle(const string& keyword) const
{
    vector<LibraryItem*> results;

    for (const auto& item : items)
    {
        if (containsIgnoreCase(item->getTitle(), keyword))
        {
            results.push_back(item.get());
        }
    }

    return results;
}

vector<LibraryItem*> LibraryManager::searchByCreator(const string& keyword) const
{
    vector<LibraryItem*> results;

    for (const auto& item : items)
    {
        if (containsIgnoreCase(item->getCreator(), keyword))
        {
            results.push_back(item.get());
        }
    }

    return results;
}

vector<LibraryItem*> LibraryManager::searchByYear(int year) const
{
    vector<LibraryItem*> results;

    for (const auto& item : items)
    {
        if (item->getPublicationYear() == year)
        {
            results.push_back(item.get());
        }
    }

    return results;
}

vector<LibraryItem*> LibraryManager::searchByType(const string& type) const
{
    vector<LibraryItem*> results;

    string searchType = toLowerCase(type);

    if (searchType == "research paper")
    {
        searchType = "researchpaper";
    }

    for (const auto& item : items)
    {
        string itemType = toLowerCase(item->getType());

        if (itemType == searchType)
        {
            results.push_back(item.get());
        }
    }

    return results;
}

void LibraryManager::borrowItem(int id, const string& borrowerName, const string& borrowDate)
{
    LibraryItem* item = findItemById(id);

    if (item == nullptr)
    {
        throw ItemNotFoundException("Item was not found.");
    }

    item->borrowItem(borrowerName, borrowDate);
}

double LibraryManager::returnItem(int id, int overdueDays)
{
    LibraryItem* item = findItemById(id);

    if (item == nullptr)
    {
        throw ItemNotFoundException("Item was not found.");
    }

    if (item->isAvailable())
    {
        throw InvalidInputException("This item is not currently borrowed.");
    }

    double fee = item->calculateLateFee(overdueDays);
    item->returnItem();

    return fee;
}

void LibraryManager::deleteItemById(int id)
{
    if (items.empty())
    {
        throw InvalidInputException("Library is empty.");
    }

    for (auto it = items.begin(); it != items.end(); it++)
    {
        if ((*it)->getId() == id)
        {
            items.erase(it);
            return;
        }
    }

    throw ItemNotFoundException("Item was not found.");
}

void LibraryManager::deleteItemByIndex(int index)
{
    if (items.empty())
    {
        throw InvalidInputException("Library is empty.");
    }

    if (index < 1 || index > static_cast<int>(items.size()))
    {
        throw InvalidInputException("Invalid item index.");
    }

    items.erase(items.begin() + index - 1);
}

void LibraryManager::sortByTitle()
{
    sort(items.begin(), items.end(),
        [](const unique_ptr<LibraryItem>& a, const unique_ptr<LibraryItem>& b)
        {
            return toLowerCase(a->getTitle()) < toLowerCase(b->getTitle());
        });
}

void LibraryManager::sortByYear()
{
    sort(items.begin(), items.end(),
        [](const unique_ptr<LibraryItem>& a, const unique_ptr<LibraryItem>& b)
        {
            return *a < *b;
        });
}

void LibraryManager::sortByType()
{
    sort(items.begin(), items.end(),
        [](const unique_ptr<LibraryItem>& a, const unique_ptr<LibraryItem>& b)
        {
            return a->getType() < b->getType();
        });
}

void LibraryManager::sortByAvailability()
{
    sort(items.begin(), items.end(),
        [](const unique_ptr<LibraryItem>& a, const unique_ptr<LibraryItem>& b)
        {
            return a->isAvailable() > b->isAvailable();
        });
}

void LibraryManager::generateReport() const
{
    int availableCount = 0;
    int borrowedCount = 0;
    int bookCount = 0;
    int magazineCount = 0;
    int dvdCount = 0;
    int researchPaperCount = 0;

    for (const auto& item : items)
    {
        if (item->isAvailable())
        {
            availableCount++;
        }
        else
        {
            borrowedCount++;
        }

        if (item->getType() == "Book")
        {
            bookCount++;
        }
        else if (item->getType() == "Magazine")
        {
            magazineCount++;
        }
        else if (item->getType() == "DVD")
        {
            dvdCount++;
        }
        else if (item->getType() == "ResearchPaper")
        {
            researchPaperCount++;
        }
    }

    cout << endl;
    cout << "========== Library Report ==========" << endl;
    cout << "Total items: " << items.size() << endl;
    cout << "Available items: " << availableCount << endl;
    cout << "Borrowed items: " << borrowedCount << endl;
    cout << endl;

    cout << "Items by type:" << endl;
    cout << "Books: " << bookCount << endl;
    cout << "Magazines: " << magazineCount << endl;
    cout << "DVDs: " << dvdCount << endl;
    cout << "Research papers: " << researchPaperCount << endl;
    cout << endl;

    if (items.empty())
    {
        cout << "Oldest item: none" << endl;
        cout << "Newest item: none" << endl;
    }
    else
    {
        const LibraryItem* oldest = items[0].get();
        const LibraryItem* newest = items[0].get();

        for (const auto& item : items)
        {
            if (item->getPublicationYear() < oldest->getPublicationYear())
            {
                oldest = item.get();
            }

            if (item->getPublicationYear() > newest->getPublicationYear())
            {
                newest = item.get();
            }
        }

        cout << "Oldest item: " << *oldest << endl;
        cout << "Newest item: " << *newest << endl;
    }

    cout << "====================================" << endl;
}

void LibraryManager::exportReportToFile(const string& filename) const
{
    ofstream out(filename);

    if (!out)
    {
        throw FileException("Could not create report file.");
    }

    int availableCount = 0;
    int borrowedCount = 0;
    int bookCount = 0;
    int magazineCount = 0;
    int dvdCount = 0;
    int researchPaperCount = 0;

    for (const auto& item : items)
    {
        if (item->isAvailable())
        {
            availableCount++;
        }
        else
        {
            borrowedCount++;
        }

        if (item->getType() == "Book")
        {
            bookCount++;
        }
        else if (item->getType() == "Magazine")
        {
            magazineCount++;
        }
        else if (item->getType() == "DVD")
        {
            dvdCount++;
        }
        else if (item->getType() == "ResearchPaper")
        {
            researchPaperCount++;
        }
    }

    out << "========== Library Report ==========" << endl;
    out << "Total items: " << items.size() << endl;
    out << "Available items: " << availableCount << endl;
    out << "Borrowed items: " << borrowedCount << endl;
    out << endl;

    out << "Items by type:" << endl;
    out << "Books: " << bookCount << endl;
    out << "Magazines: " << magazineCount << endl;
    out << "DVDs: " << dvdCount << endl;
    out << "Research papers: " << researchPaperCount << endl;
    out << endl;

    if (items.empty())
    {
        out << "Oldest item: none" << endl;
        out << "Newest item: none" << endl;
    }
    else
    {
        const LibraryItem* oldest = items[0].get();
        const LibraryItem* newest = items[0].get();

        for (const auto& item : items)
        {
            if (item->getPublicationYear() < oldest->getPublicationYear())
            {
                oldest = item.get();
            }

            if (item->getPublicationYear() > newest->getPublicationYear())
            {
                newest = item.get();
            }
        }

        out << "Oldest item: " << *oldest << endl;
        out << "Newest item: " << *newest << endl;
    }

    out << "====================================" << endl;

    out.close();
}

int LibraryManager::getItemCount() const
{
    return static_cast<int>(items.size());
}
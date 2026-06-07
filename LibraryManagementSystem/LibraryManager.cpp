#include "LibraryManager.h"
#include "Exceptions.h"
#include "Utils.h"
#include "Book.h"
#include "Magazine.h"
#include "DVD.h"
#include "ResearchPaper.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <utility>
using namespace std;

int parseIntStrict(const string& text)
{
    size_t index = 0;
    int value = stoi(text, &index);

    if (index != text.size())
    {
        throw InvalidInputException("Invalid number in file.");
    }

    return value;
}

bool idExistsInList(const vector<unique_ptr<LibraryItem>>& list, int id)
{
    for (const auto& item : list)
    {
        if (item->getId() == id)
        {
            return true;
        }
    }

    return false;
}

unique_ptr<LibraryItem> createItemFromFileParts(const vector<string>& parts)
{
    if (parts.size() < 8)
    {
        throw InvalidInputException("Invalid record format.");
    }

    string type = parts[0];
    int id = parseIntStrict(parts[1]);
    string title = parts[2];
    string creator = parts[3];
    int year = parseIntStrict(parts[4]);
    int status = parseIntStrict(parts[5]);

    if (status != 0 && status != 1)
    {
        throw InvalidInputException("Invalid availability status.");
    }

    bool available = status == 1;

    unique_ptr<LibraryItem> item = nullptr;

    if (type == "Book")
    {
        int pages = parseIntStrict(parts[6]);
        string genre = parts[7];

        item = make_unique<Book>(id, title, creator, year, true, pages, genre);
    }
    else if (type == "Magazine")
    {
        int issueNumber = parseIntStrict(parts[6]);
        string month = parts[7];

        item = make_unique<Magazine>(id, title, creator, year, true, issueNumber, month);
    }
    else if (type == "DVD")
    {
        int duration = parseIntStrict(parts[6]);
        string ageRating = parts[7];

        item = make_unique<DVD>(id, title, creator, year, true, duration, ageRating);
    }
    else if (type == "ResearchPaper")
    {
        string journalOrConference = parts[6];
        string doi = parts[7];

        item = make_unique<ResearchPaper>(id, title, creator, year, true, journalOrConference, doi);
    }
    else
    {
        throw InvalidInputException("Unknown item type.");
    }

    if (!available)
    {
        string borrowerName = "Unknown";
        string borrowDate = "Unknown";

        if (parts.size() >= 10)
        {
            if (!parts[8].empty())
            {
                borrowerName = parts[8];
            }

            if (!parts[9].empty())
            {
                borrowDate = parts[9];
            }
        }

        item->borrowItem(borrowerName, borrowDate);
    }

    return item;
}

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

void LibraryManager::saveItemsToFile(const string& filename) const
{
    ofstream out(filename);

    if (!out)
    {
        throw FileException("Could not open file for saving.");
    }

    for (const auto& item : items)
    {
        item->saveToFile(out);
    }

    out.close();
}

int LibraryManager::loadItemsFromFile(const string& filename)
{
    ifstream in(filename);

    if (!in)
    {
        throw FileException("Could not open file for loading.");
    }

    vector<unique_ptr<LibraryItem>> loadedItems;
    string line;
    int loadedCount = 0;
    int skippedCount = 0;

    while (getline(in, line))
    {
        line = trim(line);

        if (line.empty())
        {
            continue;
        }

        try
        {
            vector<string> parts = split(line, '|');
            unique_ptr<LibraryItem> item = createItemFromFileParts(parts);

            if (idExistsInList(loadedItems, item->getId()))
            {
                skippedCount++;
                continue;
            }

            loadedItems.push_back(move(item));
            loadedCount++;
        }
        catch (...)
        {
            skippedCount++;
        }
    }

    items = move(loadedItems);

    cout << "Loaded records: " << loadedCount << endl;
    cout << "Skipped invalid records: " << skippedCount << endl;

    return loadedCount;
}

int LibraryManager::getItemCount() const
{
    return static_cast<int>(items.size());
}
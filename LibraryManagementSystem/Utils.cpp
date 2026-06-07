#include "Utils.h"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>
using namespace std;

string trim(const string& text)
{
    size_t start = text.find_first_not_of(" \t\n\r");
    size_t end = text.find_last_not_of(" \t\n\r");

    if (start == string::npos)
    {
        return "";
    }

    return text.substr(start, end - start + 1);
}

string toLowerCase(const string& text)
{
    string result = text;

    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(tolower(c));
        });

    return result;
}

bool containsIgnoreCase(const string& text, const string& keyword)
{
    string lowerText = toLowerCase(text);
    string lowerKeyword = toLowerCase(keyword);

    return lowerText.find(lowerKeyword) != string::npos;
}

vector<string> split(const string& line, char delimiter)
{
    vector<string> parts;
    string part;
    stringstream ss(line);

    while (getline(ss, part, delimiter))
    {
        parts.push_back(trim(part));
    }

    return parts;
}

int readInt(const string& message)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (!cin.fail())
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid number. Try again." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& message)
{
    string value;

    while (true)
    {
        cout << message;
        getline(cin, value);

        value = trim(value);

        if (!value.empty())
        {
            return value;
        }

        cout << "Input cannot be empty. Try again." << endl;
    }
}
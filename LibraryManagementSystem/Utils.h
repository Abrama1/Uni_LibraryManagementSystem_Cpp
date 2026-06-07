#pragma once

#include <string>
#include <vector>
using namespace std;

string trim(const string& text);
string toLowerCase(const string& text);
bool containsIgnoreCase(const string& text, const string& keyword);
vector<string> split(const string& line, char delimiter);

int readInt(const string& message);
string readText(const string& message);
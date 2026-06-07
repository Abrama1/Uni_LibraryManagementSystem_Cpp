#pragma once

#include <stdexcept>
#include <string>
using namespace std;

// This file contains custom exceptions used in the library system.
// I created separate exception types so the program can show clearer error messages.

class InvalidInputException : public runtime_error
{
public:
    InvalidInputException(const string& message)
        : runtime_error(message) {}
};

class DuplicateIdException : public runtime_error
{
public:
    DuplicateIdException(const string& message)
        : runtime_error(message) {}
};

class ItemNotFoundException : public runtime_error
{
public:
    ItemNotFoundException(const string& message)
        : runtime_error(message) {}
};

class UnavailableItemException : public runtime_error
{
public:
    UnavailableItemException(const string& message)
        : runtime_error(message) {}
};

class FileException : public runtime_error
{
public:
    FileException(const string& message)
        : runtime_error(message) {}
};
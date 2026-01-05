#pragma once

#include <string>

using namespace std;

// Class for handling custom exceptions in the system
class Exception
{
public:
    // Constructor that receives the error _message
    explicit Exception(string message);

    // Returns the error _message
    const string& getMessage() const;

private:
    // The error _message stored in the exception
    string _message;
};

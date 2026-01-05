#pragma once

#include <string>
#include <vector>

using namespace std;

// Class providing utility functions for string manipulation and program control
class Utilities
{
public:
    // Split a string into parts based on a delimiter character
    static void split(const string& txt, vector<string>& strs, char ch);
    // remove spaces from the begining and the end of the string
    static void strip(string& str);

    // Convert a string to an integer, throws an exception if invalid
    static void stringToInt(const string& str, int& n);
    // Convert a string to a double, throws an exception if invalid
    static void stringToDouble(const string& str, double& n);
};

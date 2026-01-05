#include "Utilities.h"
#include "Exception.h"
#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <functional>

// Split a string into parts based on a delimiter character
void Utilities::split(const std::string& txt, std::vector<std::string>& strs, char ch)
{
    size_t pos = txt.find(ch);
    size_t initialPos = 0;
    strs.clear();

    // Decompose statement
    while (pos != std::string::npos) {
        strs.push_back(txt.substr(initialPos, pos - initialPos));
        initialPos = pos + 1;

        pos = txt.find(ch, initialPos);
    }

    // Add the last one
    strs.push_back(txt.substr(initialPos, std::min(pos, txt.size()) - initialPos + 1));
}

void Utilities::stringToInt(const string& str, int& n)
{
    stringstream ss(str);
    ss >> n;
    if (!ss)
    {
        throw Exception("ERROR: Expected an integer.");
    }
}

void Utilities::stringToDouble(const string& str, double& n)
{
    stringstream ss(str);
    ss >> n;
    if (!ss)
    {
        throw Exception("ERROR: Expected a double.");
    }
}

void Utilities::strip(string& str)
{
    str.erase(str.begin(), std::find_if(str.begin(), str.end(), [](unsigned char ch) {
        return !std::isspace(ch);
        }));
    str.erase(std::find_if(str.rbegin(), str.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
        }).base(), str.end());
}

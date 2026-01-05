#include "Exception.h"

// Constructor: initializes the exception with a given error _message
Exception::Exception(string message)
{
    this->_message = message;
}

// Return the error _message associated with the exception
const string& Exception::getMessage() const
{
    return _message;
}

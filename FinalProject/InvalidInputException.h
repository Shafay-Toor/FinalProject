#ifndef INVALIDINPUTEXCEPTION_H
#define INVALIDINPUTEXCEPTION_H

#include "HospitalException.h"
using namespace std; 

class InvalidInputException : public hospitalException
{
public:
    InvalidInputException(const char* msg) : hospitalException(msg)
    {
    }
};

#endif
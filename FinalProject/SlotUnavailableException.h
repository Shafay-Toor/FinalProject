#ifndef SLOTUNAVAILABLEEXCEPTION_H
#define SLOTUNAVAILABLEEXCEPTION_H

#include "HospitalException.h"
using namespace std;

class SlotUnavailableException : public hospitalException
{
public:
    SlotUnavailableException(const char* msg) : hospitalException(msg)
    {
    }
};

#endif
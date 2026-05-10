#ifndef INSUFFICIENTFUNDSEXCEPTION_H
#define INSUFFICIENTFUNDSEXCEPTION_H

#include "HospitalException.h"
using namespace std;
class InsufficientFundsException : public hospitalException
{
public:
    InsufficientFundsException(const char* msg) : hospitalException(msg)
    {
    }
};

#endif
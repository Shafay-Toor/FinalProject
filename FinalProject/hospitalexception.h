#ifndef HOSPITALEXCEPTION_H
#define HOSPITALEXCEPTION_H

#include <exception>
#include "Validator.h"
using namespace std;

class hospitalException : public exception
{
protected:
    char message[500];
public:
    hospitalException(const char* msg)
    {
        Validator::StrCopy(message, msg);
    }
    virtual const char* what()
    {
        return message;
    }
};

#endif
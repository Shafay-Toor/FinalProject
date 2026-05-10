#ifndef FILENOTFOUNDEXCEPTION_H
#define FILENOTFOUNDEXCEPTION_H

#include "HospitalException.h"
using namespace std;
class FileNotFoundException : public hospitalException
{
public:
    FileNotFoundException(const char* msg) : hospitalException(msg)
    {
    }
};

#endif
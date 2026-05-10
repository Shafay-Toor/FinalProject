#include "Person.h"
person::person() {
    id = 0;
    
}
person::person(int id, const char* n, const char* p, const char* c)
{
    this->id = id;
    Validator::StrCopy(name, n);
    Validator::StrCopy(password, p);
    Validator::StrCopy(contact, c);
}

int person::getId() { 
    return id;
}
const char* person::getName() {
    return name;
}
const char* person::getPassword() { 
    return password;
}
const char* person::getContact() {
    return contact;
}
person::~person() {}
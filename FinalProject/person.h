
#ifndef PERSON_H
#define PERSON_H
#include "validator.h"

using namespace std;
class person {
protected:
	int id;
	char name[50];
	char password[30];
	char contact[12];
public:
	person();
	person(int id, const char* n, const char* p, const char* c);
	virtual void displayMenu() = 0;
	virtual void login() = 0;
	int getId();
	const char* getName();
	const char* getPassword();
	const char* getContact();
	virtual ~person();
};
#endif
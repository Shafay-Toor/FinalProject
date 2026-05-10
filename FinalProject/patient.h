#ifndef PATIENT_H
#define PATIENT_H
#include <iostream>
using namespace std;

#include "person.h"
#include "Storage.h"

class Doctor;
class Appointment;
class Bill;
class Prescription;
class Patient : public person
{
private:
    int age;
    char gender[2];
    float balance;

public:
    
    Patient(int id, const char* n, const char* p, const char* c, int age, const char* g, float balance);
      
    int getAge();
    const char* getGender();
    float getBalance();
    void displayMenu();
    void login();
    void setBalance(float amount);
    
    Patient& operator+=(float amount);
    Patient& operator-=(float amount);
    bool operator==(const Patient& other);

    friend ostream& operator<<(ostream& os, const Patient& p);
        
    void scheduleVisit(Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills);
    void dropVisit(Storage<Appointment>& appointments, Storage<Bill>& bills);
    void myVisits(Storage<Appointment>& appointments, Storage<Doctor>& doctors);
    void myHistory(Storage<Prescription>& prescriptions, Storage<Doctor>& doctors);
    void myCharges(Storage<Bill>& bills);
    void settleCharge(Storage<Bill>& bills);
    void addFunds();

    ~Patient();

};

#endif
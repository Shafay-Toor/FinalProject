
#ifndef DOCTOR_H
#define DOCTOR_H
#include <iostream>
using namespace std;

#include "person.h"
#include "Storage.h"
class Patient;
class Appointment;
class Bill;
class Prescription;

class Doctor : public person
{
private:
    char specialization[50];
    float fee;

public:
    Doctor(int id, const char* n, const char* p, const char* c, const char* spec, float fee);

    const char* getSpecialization();
    float getFee();

    bool operator==(const Doctor& other);
    friend ostream& operator<<(ostream& os, const Doctor& d);

    void displayMenu();
    void login();

    void todaySchedule(Storage<Appointment>& appointments, Storage<Patient>& patients);
    void visitDone(Storage<Appointment>& appointments);
    void patientMissed(Storage<Appointment>& appointments, Storage<Bill>& bills);
    void writeNotes(Storage<Appointment>& appointments, Storage<Prescription>& prescriptions);
    void patientRecord(Storage<Patient>& patients, Storage<Appointment>& appointments, Storage<Prescription>& prescriptions);

    ~Doctor();

};

#endif
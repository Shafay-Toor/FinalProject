#pragma once
#ifndef ADMIN_H
#define ADMIN_H
#include"person.h"
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include <iostream>
using namespace std;

class Admin : public person
{
public:
    Admin(int id, const char* n, const char* p, const char* c);

    ~Admin();

    void displayMenu();
    void login();

    void hireDoc(Storage<Doctor>& doctors);
    void fireDoc(Storage<Doctor>& doctors, Storage<Appointment>& appointments);
    void allPatients(Storage<Patient>& patients, Storage<Bill>& bills);
    void allDoc(Storage<Doctor>& doctors);
    void allVisits(Storage<Appointment>& appointments, Storage<Patient>& patients, Storage<Doctor>& doctors);
    void pendingCharges(Storage<Bill>& bills, Storage<Patient>& patients);
    void removePatient(Storage<Patient>& patients, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
    void securityEvents();
    void dailySummary(Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Patient>& patients, Storage<Doctor>& doctors);
};

#endif
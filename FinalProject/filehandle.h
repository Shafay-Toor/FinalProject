#pragma once
#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "validator.h"
#include <fstream>
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Prescription.h"
#include "Storage.h"
#include "Patient.h"
#include "Bill.h"

using namespace std;

class fileHandle
{
public:
    static void getPatients(Storage<Patient>& storage);
    static void getDoctors(Storage<Doctor>& storage);
    static void getAppointments(Storage<Appointment>& storage);
    static void getBills(Storage<Bill>& storage);
    static void getPrescriptions(Storage<Prescription>& storage);
    static Admin* getAdmin();

    static void appPatient(Patient* p);
    static void appDoctor(Doctor* d);
    static void appAppointment(Appointment* a);
    static void appBill(Bill* b);
    static void appPrescription(Prescription* p);

    static void changePatient(Patient* p);
    static void changeDoctor(Doctor* d);
    static void changeAppointment(Appointment* a);
    static void changeBill(Bill* b);

    static void deleteDoctor(int id);
    static void deletePatient(int id);

    static void appSecurityLog(const char* timestamp, const char* role, const char* enteredId, const char* result);

    static void dischargePatient(int patientId);

};

#endif
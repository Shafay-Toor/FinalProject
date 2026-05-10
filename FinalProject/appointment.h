#pragma once
#ifndef APPOINTMENT_H
#define APPOINTMENT_H
#include "person.h"
#include <iostream>
using namespace std;

class Appointment
{
private:
    int appointmentId;
    int patientId;
    int docId;
    char date[12];
    char time[6];
    char stat[12];

public:
    Appointment(int appId, int patId, int docId, const char* date, const char* slot, const char* status);

    const char* getStat();
    int getId();
    int getPatientId();
    const char* getTime();
    int getDoctorId();
    const char* getDate();

    bool operator==(const Appointment& other);
    friend ostream& operator<<(ostream& out, const Appointment& ap);
    void setStat(const char* s);


    ~Appointment();

};

#endif
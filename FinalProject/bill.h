#pragma once
#ifndef BILL_H
#define BILL_H
#include "person.h"
#include <iostream>
using namespace std;

class Bill
{
private:
    int billId;
    int patientId;
    char stat[12];
    char date[12];
    int appointmentId;
    float amount;
    
public:
    Bill(int billId, int patId, int appId, float am, const char* stat, const char* date);


    int getId();
    int getPatientId();
    const char* getStat();
    const char* getDate();
    int getAppointmentId();
    float getAmount();
    
    void setStatus(const char* status);
    ~Bill();

};

#endif
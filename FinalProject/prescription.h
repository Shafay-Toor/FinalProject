#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H
#include "person.h"
#include <iostream>
using namespace std;

class Prescription
{
private:
    int presId;
    int appointmentId;
    int patientId;
    int docId;
    char date[12];
    char mdcn[500];
    char notes[300];

public:
    Prescription(int presId, int appId, int patId, int docId, const char* date, const char* medicines, const char* notes);
    
    int getId();
    const char* getMdcn();
    const char* getNotes();
    int getAppointmentId();
    int getPatientId();
    int getDocId();
    const char* getDate();
    
    ~Prescription();

};

#endif

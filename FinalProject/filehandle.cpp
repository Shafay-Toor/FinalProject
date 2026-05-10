#include "filehandle.h"
#include "FileNotFoundException.h"
#include<iostream>
#include<fstream>
using namespace std;
void getToken(const char* line, int tokenIndex, char* result)
{
    int commaCount = 0;
    int i = 0;
    int j = 0;

    while (line[i] != '\0')
    {
        if (line[i] == ',')
        {
            commaCount++;
            i++;
            continue;
        }
        if (commaCount == tokenIndex)
        {
            result[j] = line[i];
            j++;
        }
        else if (commaCount > tokenIndex)
            break;
        i++;
    }
    result[j] = '\0';
}

void fileHandle::getPatients(Storage<Patient>& storage)
{
    ifstream file("patient.txt");
    if (!file.is_open())
        throw FileNotFoundException("patients.txt not found!");

    char line[300];
    while (file.getline(line, 300))
    {
        if (line[0] == '\0') continue;

        char id[15], name[50], age[5], gender[3], contact[12], password[30], balance[15];

        getToken(line, 0, id);
        getToken(line, 1, name);
        getToken(line, 2, age);
        getToken(line, 3, gender);
        getToken(line, 4, contact);
        getToken(line, 5, password);
        getToken(line, 6, balance);

        Patient* p = new Patient(Validator::StrToInt(id), name,password, contact,Validator::StrToInt(age),gender,Validator::StrToFloat(balance));
        storage.add(p);
    }
    file.close();
}


void fileHandle::getDoctors(Storage<Doctor>& storage)
{
    ifstream file("doctor.txt");
    if (!file.is_open())
        throw FileNotFoundException("doctors.txt not found!");

    char line[300];
    while (file.getline(line, 300))
    {
        if (line[0] == '\0') continue;

        char id[10], name[50], spec[50], contact[12], password[30], fee[15];

        getToken(line, 0, id);
        getToken(line, 1, name);
        getToken(line, 2, spec);
        getToken(line, 3, contact);
        getToken(line, 4, password);
        getToken(line, 5, fee);

        Doctor* d = new Doctor(Validator::StrToInt(id), name,password, contact, spec,Validator::StrToFloat(fee));
        storage.add(d);
    }
    file.close();
}


void fileHandle::getAppointments(Storage<Appointment>& storage)
{
    ifstream file("appointment.txt");
    if (!file.is_open())
        throw FileNotFoundException("appointments.txt not found!");

    char line[300];
    while (file.getline(line, 300))
    {
        if (line[0] == '\0') continue;

        char appId[10], patId[10], docId[10], date[12], slot[6], status[12];

        getToken(line, 0, appId);
        getToken(line, 1, patId);
        getToken(line, 2, docId);
        getToken(line, 3, date);
        getToken(line, 4, slot);
        getToken(line, 5, status);

        Appointment* a = new Appointment( Validator::StrToInt(appId),Validator::StrToInt(patId), Validator::StrToInt(docId),  date,slot, status);
        storage.add(a);
    }
    file.close();
}


void fileHandle::getBills(Storage<Bill>& storage)
{
    ifstream file("bill.txt");
    if (!file.is_open())
        throw FileNotFoundException("bills.txt not found!");

    char line[300];
    while (file.getline(line, 300))
    {
        if (line[0] == '\0') continue;

        char billId[10], patId[10], appId[10], amount[15], status[12], date[12];

        getToken(line, 0, billId);
        getToken(line, 1, patId);
        getToken(line, 2, appId);
        getToken(line, 3, amount);
        getToken(line, 4, status);
        getToken(line, 5, date);

        Bill* b = new Bill(Validator::StrToInt(billId),Validator::StrToInt(patId),  Validator::StrToInt(appId),Validator::StrToFloat(amount),status,date);
        storage.add(b);
    }
    file.close();
}


void fileHandle::getPrescriptions(Storage<Prescription>& storage)
{
    ifstream file("prescription.txt");
    if (!file.is_open())
        throw FileNotFoundException("prescriptions.txt not found!");

    char line[600];
    while (file.getline(line, 600))
    {
        if (line[0] == '\0') continue;

        char presId[10], appId[10], patId[10], docId[10], date[12], medicines[500], notes[300];

        getToken(line, 0, presId);
        getToken(line, 1, appId);
        getToken(line, 2, patId);
        getToken(line, 3, docId);
        getToken(line, 4, date);
        getToken(line, 5, medicines);
        getToken(line, 6, notes);

        Prescription* p = new Prescription(Validator::StrToInt(presId),Validator::StrToInt(appId),Validator::StrToInt(patId),Validator::StrToInt(docId),date,medicines,notes);
        storage.add(p);
    }
    file.close();
}

Admin* fileHandle::getAdmin()
{
    ifstream file("admin.txt");
    if (!file.is_open())
        throw FileNotFoundException("admin.txt not found!");

    char line[200];
    file.getline(line, 200);
    file.close();

    if (line[0] == '\0') return nullptr;

    char id[10], name[50], password[30];
    getToken(line, 0, id);
    getToken(line, 1, name);
    getToken(line, 2, password);

    return new Admin(Validator::StrToInt(id),name,password,"");
}


void fileHandle::appPatient(Patient* p)
{
    ofstream file("patient.txt", ios::app);
    if (!file.is_open())
        throw FileNotFoundException("patients.txt not found!");

    char balanceStr[15], idStr[10], ageStr[5];
    Validator::IntToStr(p->getId(), idStr);
    Validator::IntToStr(p->getAge(), ageStr);

    file << idStr << ","<< p->getName() << ","<< ageStr << ","<< p->getGender() << ","<< p->getContact() << "," << p->getPassword() << ","<< p->getBalance() << "\n";

    file.close();
}


void fileHandle::appDoctor(Doctor* d)
{
    ofstream file("doctor.txt", ios::app);
    if (!file.is_open())
        throw FileNotFoundException("doctors.txt not found!");

    char idStr[10];
    Validator::IntToStr(d->getId(), idStr);

    file << idStr << "," << d->getName() << "," << d->getSpecialization() << "," << d->getContact() << "," << d->getPassword() << "," << d->getFee() << "\n";
    file.close();
}


void fileHandle::appAppointment(Appointment* a)
{
    ofstream file("appointment.txt", ios::app);
    if (!file.is_open())
        throw FileNotFoundException("appointments.txt not found!");

    char appIdStr[10], patIdStr[10], docIdStr[10];
    Validator::IntToStr(a->getId(), appIdStr);
    Validator::IntToStr(a->getPatientId(), patIdStr);
    Validator::IntToStr(a->getDoctorId(), docIdStr);

    file << appIdStr << "," << patIdStr << "," << docIdStr << "," << a->getDate() << "," << a->getTime() << "," << a->getStat() << "\n";
    file.close();
}


void fileHandle::appBill(Bill* b)
{
    ofstream file("bill.txt", ios::app);
    if (!file.is_open())
        throw FileNotFoundException("bills.txt not found!");

    char billIdStr[10], patIdStr[10], appIdStr[10];
    Validator::IntToStr(b->getId(), billIdStr);
    Validator::IntToStr(b->getPatientId(), patIdStr);
    Validator::IntToStr(b->getAppointmentId(), appIdStr);

    file << billIdStr << "," << patIdStr << "," << appIdStr << "," << b->getAmount() << "," << b->getStat() << "," << b->getDate() << "\n";
    file.close();
}

void fileHandle::appPrescription(Prescription* p)
{
    ofstream file("prescription.txt", ios::app);
    if (!file.is_open())
        throw FileNotFoundException("prescriptions.txt not found!");

    char presIdStr[10], appIdStr[10], patIdStr[10], docIdStr[10];
    Validator::IntToStr(p->getId(), presIdStr);
    Validator::IntToStr(p->getAppointmentId(), appIdStr);
    Validator::IntToStr(p->getPatientId(), patIdStr);
    Validator::IntToStr(p->getDocId(), docIdStr);

    file << presIdStr << "," << appIdStr << "," << patIdStr << "," << docIdStr << "," << p->getDate() << "," << p->getMdcn() << "," << p->getNotes() << "\n"; 
    file.close();
}

void fileHandle::changePatient(Patient* p)
{
    ifstream fin("patient.txt");
    if (!fin.is_open())
        throw FileNotFoundException("patients.txt not found!");

    char lines[100][300];
    int lineCount = 0;

    while (fin.getline(lines[lineCount], 300))
    {
        if (lines[lineCount][0] == '\0') continue;
        lineCount++;
    }
    fin.close();

    char idStr[10];
    Validator::IntToStr(p->getId(), idStr);

    ofstream fout("patient.txt");
    for (int i = 0; i < lineCount; i++)
    {
        char fileId[10];
        getToken(lines[i], 0, fileId);

        if (Validator::StrEqual(fileId, idStr))
        {
            char ageStr[5];
            Validator::IntToStr(p->getAge(), ageStr);
            fout << idStr << "," << p->getName() << "," << ageStr << "," << p->getGender() << "," << p->getContact() << "," << p->getPassword() << "," << p->getBalance() << "\n";
        }
        else
            fout << lines[i] << "\n";
    }
    fout.close();
}


void fileHandle::changeDoctor(Doctor* d)
{
    ifstream fin("doctor.txt");
    if (!fin.is_open())
        throw FileNotFoundException("doctors.txt not found!");

    char lines[100][300];
    int lineCount = 0;

    while (fin.getline(lines[lineCount], 300))
    {
        if (lines[lineCount][0] == '\0') continue;
        lineCount++;
    }
    fin.close();

    char idStr[10];
    Validator::IntToStr(d->getId(), idStr);

    ofstream fout("doctor.txt");
    for (int i = 0; i < lineCount; i++)
    {
        char fileId[10];
        getToken(lines[i], 0, fileId);

        if (Validator::StrEqual(fileId, idStr))
        {
            fout << idStr << "," << d->getName() << "," << d->getSpecialization() << "," << d->getContact() << "," << d->getPassword() << "," << d->getFee() << "\n";
        }
        else
            fout << lines[i] << "\n";
    }
    fout.close();
}



void fileHandle::changeAppointment(Appointment* a)
{
    ifstream fin("appointment.txt");
    if (!fin.is_open())
        throw FileNotFoundException("appointments.txt not found!");

    char lines[100][300];
    int lineCount = 0;

    while (fin.getline(lines[lineCount], 300))
    {
        if (lines[lineCount][0] == '\0') continue;
        lineCount++;
    }
    fin.close();

    char idStr[10];
    Validator::IntToStr(a->getId(), idStr);

    ofstream fout("appointment.txt");
    for (int i = 0; i < lineCount; i++)
    {
        char fileId[10];
        getToken(lines[i], 0, fileId);

        if (Validator::StrEqual(fileId, idStr))
        {
            char appIdStr[10], patIdStr[10], docIdStr[10];
            Validator::IntToStr(a->getId(), appIdStr);
            Validator::IntToStr(a->getPatientId(), patIdStr);
            Validator::IntToStr(a->getDoctorId(), docIdStr);

            fout << appIdStr << "," << patIdStr << "," << docIdStr << "," << a->getDate() << "," << a->getTime() << "," << a->getStat() << "\n";
        }
        else
            fout << lines[i] << "\n";
    }
    fout.close();
}

void fileHandle::changeBill(Bill* b)
{
    ifstream fin("bill.txt");
    if (!fin.is_open())
        throw FileNotFoundException("bills.txt not found!");

    char lines[100][300];
    int lineCount = 0;

    while (fin.getline(lines[lineCount], 300))
    {
        if (lines[lineCount][0] == '\0') continue;
        lineCount++;
    }
    fin.close();

    char idStr[10];
    Validator::IntToStr(b->getId(), idStr);

    ofstream fout("bill.txt");
    for (int i = 0; i < lineCount; i++)
    {
        char fileId[10];
        getToken(lines[i], 0, fileId);

        if (Validator::StrEqual(fileId, idStr))
        {
            char billIdStr[10], patIdStr[10], appIdStr[10];
            Validator::IntToStr(b->getId(), billIdStr);
            Validator::IntToStr(b->getPatientId(), patIdStr);
            Validator::IntToStr(b->getAppointmentId(), appIdStr);

            fout << billIdStr << "," << patIdStr << "," << appIdStr << "," << b->getAmount() << "," << b->getStat() << "," << b->getDate() << "\n";
        }
        else
            fout << lines[i] << "\n";
    }
    fout.close();
}



void fileHandle::deleteDoctor(int id)
{
    ifstream fin("doctor.txt");
    if (!fin.is_open())
        throw FileNotFoundException("doctors.txt not found!");

    char lines[100][300];
    int lineCount = 0;

    while (fin.getline(lines[lineCount], 300))
    {
        if (lines[lineCount][0] == '\0') continue;
        lineCount++;
    }
    fin.close();

    char idStr[10];
    Validator::IntToStr(id, idStr);

    ofstream fout("doctor.txt");
    for (int i = 0; i < lineCount; i++)
    {
        char fileId[10];
        getToken(lines[i], 0, fileId);
        if (!Validator::StrEqual(fileId, idStr))
            fout << lines[i] << "\n";
    }
    fout.close();
}


void fileHandle::deletePatient(int id)
{
    ifstream fin("patient.txt");
    if (!fin.is_open())
        throw FileNotFoundException("patients.txt not found!");

    char lines[100][300];
    int lineCount = 0;

    while (fin.getline(lines[lineCount], 300))
    {
        if (lines[lineCount][0] == '\0') continue;
        lineCount++;
    }
    fin.close();

    char idStr[10];
    Validator::IntToStr(id, idStr);

    ofstream fout("patient.txt");
    for (int i = 0; i < lineCount; i++)
    {
        char fileId[10];
        getToken(lines[i], 0, fileId);
        if (!Validator::StrEqual(fileId, idStr))
            fout << lines[i] << "\n";
    }
    fout.close();
}

void fileHandle::appSecurityLog(const char* timestamp, const char* role, const char* enteredId, const char* result)
{
    ofstream file("security_log.txt", ios::app);
    if (!file.is_open())
        throw FileNotFoundException("security_log.txt not found!");

    file << timestamp << ","
        << role << ","
        << enteredId << ","
        << result << "\n";

    file.close();
}

void fileHandle::dischargePatient(int patientId)
{
    char idStr[10];
    Validator::IntToStr(patientId, idStr);

    // copy patient record to discharged.txt
    ifstream fin("patient.txt");
    ofstream fout("discharged.txt", ios::app);

    char line[300];
    while (fin.getline(line, 300))
    {
        if (line[0] == '\0') continue;
        char fileId[10];
        getToken(line, 0, fileId);
        if (Validator::StrEqual(fileId, idStr))
            fout << line << "\n";
    }
    fin.close();
    fout.close();

    // delete from patients.txt
    deletePatient(patientId);

    // delete their appointments
    ifstream fin2("appointment.txt");
    char appLines[100][300];
    int appCount = 0;
    while (fin2.getline(appLines[appCount], 300))
    {
        if (appLines[appCount][0] == '\0') continue;
        appCount++;
    }
    fin2.close();

    ofstream fout2("appointment.txt");
    for (int i = 0; i < appCount; i++)
    {
        char filePatId[10];
        getToken(appLines[i], 1, filePatId);
        if (!Validator::StrEqual(filePatId, idStr))
            fout2 << appLines[i] << "\n";
    }
    fout2.close();

    // delete their bills
    ifstream fin3("bill.txt");
    char billLines[100][300];
    int billCount = 0;
    while (fin3.getline(billLines[billCount], 300))
    {
        if (billLines[billCount][0] == '\0') continue;
        billCount++;
    }
    fin3.close();

    ofstream fout3("bill.txt");
    for (int i = 0; i < billCount; i++)
    {
        char filePatId[10];
        getToken(billLines[i], 1, filePatId);
        if (!Validator::StrEqual(filePatId, idStr))
            fout3 << billLines[i] << "\n";
    }
    fout3.close();

    // delete their prescriptions
    ifstream fin4("prescription.txt");
    char presLines[100][600];
    int presCount = 0;
    while (fin4.getline(presLines[presCount], 600))
    {
        if (presLines[presCount][0] == '\0') continue;
        presCount++;
    }
    fin4.close();

    ofstream fout4("prescription.txt");
    for (int i = 0; i < presCount; i++)
    {
        char filePatId[10];
        getToken(presLines[i], 2, filePatId);
        if (!Validator::StrEqual(filePatId, idStr))
            fout4 << presLines[i] << "\n";
    }
    fout4.close();
}
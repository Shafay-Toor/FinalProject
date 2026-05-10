#include"appointment.h"
using namespace std;

#include<iostream>
Appointment::Appointment(int appId, int patId, int docId, const char* date, const char* slot, const char* status) {
	appointmentId = appId;
	patientId = patId;
	this->docId = docId;
	Validator::StrCopy(this->date, date);
	Validator::StrCopy(time,slot);
	Validator::StrCopy(stat,status);
}

const char* Appointment::getStat() {
	return stat;
}
int Appointment::getId() {
	return appointmentId;
}
int Appointment::getPatientId() {
	return patientId;
}
const char* Appointment::getTime() {
	return time;
}
int Appointment::getDoctorId() {
	return docId;
}
const char* Appointment::getDate() {
	return date;
}

bool Appointment::operator==(const Appointment& other) {
	if (docId != other.docId) {
		return false;
	}
	if (!Validator::StrEqual(time, other.time)) {
		return false;
	}
	if (Validator::StrEqual(stat, "cancelled")) {
		return false;
	}
	if (!Validator::StrEqual(date, other.date)) {
		return false;
	}
	if (Validator::StrEqual(other.stat, "cancelled")) {
		return false;
	}


	return true;
}
ostream& operator<<(ostream& out, const Appointment& ap) {
	out << "ID: " << ap.appointmentId<< " Patient ID: " << ap.patientId<< " Doctor ID: " << ap.docId<< " Date: " << ap.date<< " Time: " << ap.time << " Status: " << ap.stat;
	return out;
}
void Appointment::setStat(const char* s) {
	Validator::StrCopy(stat, s);
}


Appointment::~Appointment() {

}


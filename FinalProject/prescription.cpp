#include "prescription.h"
Prescription::Prescription(int presId, int appId, int patId, int docId, const char* date, const char* medicines, const char* notes)
{
	this->presId = presId;
	this->appointmentId = appId;
	this->patientId = patId;
	this->docId = docId;
	Validator::StrCopy(this->date, date);
	Validator::StrCopy(this->mdcn, medicines);
	Validator::StrCopy(this->notes, notes);
}
int Prescription::getId() {
	return presId;
}
const char* Prescription::getMdcn() {
	return mdcn;
}
const char* Prescription::getNotes() {
	return notes;
}
int Prescription::getAppointmentId() {
	return appointmentId;
}
int Prescription::getPatientId() {
	return patientId;
}
int Prescription::getDocId() {
	return docId;
}
const char* Prescription::getDate() {
	return date;
}

Prescription::~Prescription() {

}

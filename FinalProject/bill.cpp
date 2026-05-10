#include "bill.h"
#include<iostream>
using namespace std;
Bill::Bill(int billId, int patId, int appId, float am, const char* stat, const char* date) {
	this->billId = billId;
	patientId = patId;
	appointmentId = patId;
	amount = am;
	Validator::StrCopy(this->date, date);
	Validator::StrCopy(this->stat, stat);
}


int Bill::getId() {
	return billId;
}
int Bill::getPatientId() {
	return patientId;
}
const char* Bill::getStat() {
	return stat;
}
const char* Bill::getDate() {
	return date;
}
int Bill::getAppointmentId() {
	return appointmentId;
}
float Bill::getAmount() {
	return amount;
}

void Bill::setStatus(const char* status) {
	Validator::StrCopy(stat, status);
}
Bill::~Bill() {
	
}

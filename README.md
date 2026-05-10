 MediCore Hospital Management System

 Description
MediCore is a Hospital Management System built in C++ with SFML GUI. It supports three types of users: Patients, Doctors, and Admins. The system manages appointments, prescriptions, billing, and medical records. All data persists across program restarts using .txt files.

 Features

 Patient
- Book appointments by specialization
- Cancel appointments with automatic refund
- View appointment history
- View medical records and prescriptions
- View and pay bills
- Top up balance

 Doctor
- View today's appointments
- Mark appointments as completed or no-show
- Write prescriptions for completed appointments
- View patient medical history

 Admin
- Add and remove doctors
- View all patients, doctors, and appointments
- View unpaid and overdue bills
- Discharge patients
- View security log
- Generate daily reports

 Technologies Used
- Language: C++
- GUI: SFML 2.6.2
- Data Storage: .txt files (CSV format)

 Project Structure
MediCore/
├── main.cpp
├── Person.h / Person.cpp
├── Patient.h / Patient.cpp
├── Doctor.h / Doctor.cpp
├── Admin.h / Admin.cpp
├── Appointment.h / Appointment.cpp
├── Bill.h / Bill.cpp
├── Prescription.h / Prescription.cpp
├── Storage.h
├── FileHandle.h / FileHandle.cpp
├── Validator.h / Validator.cpp
├── HospitalException.h
├── FileNotFoundException.h
├── InsufficientFundsException.h
├── InvalidInputException.h
├── SlotUnavailableException.h
├── patients.txt
├── doctors.txt
├── admin.txt
├── appointments.txt
├── bills.txt
├── prescriptions.txt
├── security_log.txt
├── discharged.txt
└── arial.ttf

 Data File Formats

 patients.txt
patient_id,name,age,gender,contact,password,balance
1,Ahmed Ali,22,M,03001234567,pass123,10000.00

 doctors.txt
doctor_id,name,specialization,contact,password,fee
1,Dr. Usman Malik,Cardiology,03221234567,doc123,1500.00

 admin.txt
admin_id,name,password
1,Abdulrehman Admin,a123

 appointments.txt
appointment_id,patient_id,doctor_id,date,time_slot,status
1,1,1,11-05-2026,15:00,cancelled
2,1,1,10-05-2026,12:00,completed
3,1,4,10-05-2026,16:00,completed
4,2,4,10-05-2026,15:00,completed
5,2,4,10-05-2026,14:00,completed
6,2,2,10-05-2026,16:00,completed
7,1,4,10-05-2026,14:00,completed

 bills.txt
bill_id,patient_id,appointment_id,amount,status,date
1,1,1,2000,cancelled,10-05-2026
2,1,1,2000,paid,10-05-2026
3,1,1,200,paid,10-05-2026
4,2,2,200,paid,10-05-2026
5,2,2,200,unpaid,10-05-2026
6,2,2,26000,unpaid,10-05-2026
7,1,1,200,unpaid,10-05-2026

 prescriptions.txt
prescription_id,appointment_id,patient_id,doctor_id,date,medicines,notes
5,5,1,4,10-05-2026,Paracetamol 500mg,10-05-2026
6,6,2,2,10-05-2026,Paracetamol 500mg,10-05-2026
7,7,1,4,10-05-2026,piodine 1000g,rest in peace

 How to Compile

 Requirements
- MinGW g++ compiler (64-bit)
- SFML 2.6.2 (64-bit)

 Compile Command
g++ -w main.cpp Patient.cpp Doctor.cpp Admin.cpp Appointment.cpp Bill.cpp Prescription.cpp FileHandle.cpp Validator.cpp Person.cpp -o medicore -lsfml-graphics -lsfml-window -lsfml-system

 Required DLL Files
Copy these from your SFML bin folder into the project folder:
sfml-graphics-2.dll
sfml-window-2.dll
sfml-system-2.dll

 How to Run
medicore.exe

Make sure all .txt files and arial.ttf are in the same folder as medicore.exe.

 Default Login Credentials

 Admin
- ID: 1
- Password: a123

 Doctor
- ID: 1
- Password: 12

 Patient
- ID: 1
- Password: p12

 How to Use

 Booking an Appointment (Patient)
1. Login as Patient
2. Select "Book Appointment"
3. Enter specialization (e.g. Cardiology)
4. Select a doctor from the list
5. Enter date in DD-MM-YYYY format
6. Select an available time slot
7. Confirm booking

 Writing a Prescription (Doctor)
1. Login as Doctor
2. View today's appointments
3. Mark appointment as completed
4. Select "Write Prescription"
5. Enter appointment ID
6. Enter medicines and notes

 Discharging a Patient (Admin)
1. Login as Admin
2. Select "Discharge Patient"
3. Enter patient ID
4. Patient must have no unpaid bills or pending appointments

 Security
- Account locks after 3 failed login attempts
- All failed attempts logged to security_log.txt with timestamp

 Important Notes
- No std::string used anywhere
- No std::vector used anywhere
- All memory dynamically allocated and properly deleted
- All data read from and written to .txt files immediately
- Pointer notation used throughout instead of subscript notation

 GitHub Repository
https://github.com/Shafay-Toor/FinalProject

 Author
Shafay Toor
25L-0769
BSCS-2B

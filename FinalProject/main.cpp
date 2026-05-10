
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include "admin.h"
#include "appointment.h"
#include "bill.h"
#include "doctor.h"
#include "patient.h"
#include "filehandle.h"
#include "filenotfoundException.h"
#include "hospitalException.h"
#include "person.h"
#include "SlotUnavailableException.h"
#include "storage.h"
#include "validator.h"
#include "prescription.h"
#include "InvalidInputException.h"
#include "InsuffiecientFundsException.h"
#include <ctime>
using namespace std;
void loaddata(Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions, Admin*& admin);
void patientlogin(Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
void doctorlogin(Storage<Doctor>& doctors, Storage<Patient>& patients, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
void adminlogin(Admin* admin, Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
void displaypatient(Patient* p, Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
void displaydoc(Doctor* d, Storage<Patient>& patients, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
void displayadmin(Admin* a, Storage<Patient>& patients, Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills, Storage<Prescription>& prescriptions);
void cleanupMemory(Admin* admin);


sf::Color darkGreen(0, 100, 0);
sf::Color lightGreen(144, 238, 144);
sf::Color medGreen(0, 160, 0);
sf::Color white(255, 255, 255);
sf::Color black(0, 0, 0);

sf::Font font;

void drawButton(sf::RenderWindow& win, sf::RectangleShape& btn, const char* label, sf::Color btnColor)
{
    btn.setFillColor(btnColor);
    btn.setOutlineColor(white);
    btn.setOutlineThickness(2);
    win.draw(btn);

    sf::Text text;
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(18);
    text.setFillColor(white);

    sf::FloatRect tb = text.getLocalBounds();
    sf::FloatRect bb = btn.getGlobalBounds();
    text.setPosition(bb.left + (bb.width - tb.width) / 2 - tb.left,
        bb.top + (bb.height - tb.height) / 2 - tb.top);
    win.draw(text);
}

void drawCenteredText(sf::RenderWindow& win, const char* str, int y, int size, sf::Color color)
{
    sf::Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    sf::FloatRect tb = text.getLocalBounds();
    text.setPosition((800 - tb.width) / 2 - tb.left, (float)y);
    win.draw(text);
}

void drawInputBox(sf::RenderWindow& win, sf::RectangleShape& box, const char* content, bool active, bool isPassword)
{
    box.setFillColor(white);
    box.setOutlineColor(active ? medGreen : sf::Color(180, 180, 180));
    box.setOutlineThickness(2);
    win.draw(box);

    char display[100] = "";
    if (isPassword)
    {
        int len = Validator::StrLen(content);
        for (int i = 0; i < len && i < 99; i++)
            display[i] = '*';
        display[len] = '\0';
    }
    else
        Validator::StrCopy(display, content);

    sf::Text text;
    text.setFont(font);
    text.setString(display);
    text.setCharacterSize(16);
    text.setFillColor(black);
    sf::FloatRect bb = box.getGlobalBounds();
    text.setPosition(bb.left + 8, bb.top + 8);
    win.draw(text);
}

// Draw label
void drawLabel(sf::RenderWindow& win, const char* str, float x, float y, int size, sf::Color color)
{
    sf::Text text;
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition(x, y);
    win.draw(text);
}

// Check if mouse is hovering over button
bool isHovered(sf::RectangleShape& btn, sf::RenderWindow& win)
{
    sf::Vector2i mouse = sf::Mouse::getPosition(win);
    return btn.getGlobalBounds().contains((float)mouse.x, (float)mouse.y);
}

int showRoleScreen(sf::RenderWindow& win)
{
    // Title
    // Buttons
    sf::RectangleShape btnAdmin(sf::Vector2f(200, 55));
    sf::RectangleShape btnDoctor(sf::Vector2f(200, 55));
    sf::RectangleShape btnPatient(sf::Vector2f(200, 55));
    sf::RectangleShape btnExit(sf::Vector2f(200, 55));

    btnAdmin.setPosition(300, 250);
    btnDoctor.setPosition(300, 330);
    btnPatient.setPosition(300, 410);
    btnExit.setPosition(300, 490);

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                win.close();
                return 0;
            }
            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);
                if (btnAdmin.getGlobalBounds().contains(mouse))   return 1;
                if (btnDoctor.getGlobalBounds().contains(mouse))  return 2;
                if (btnPatient.getGlobalBounds().contains(mouse)) return 3;
                if (btnExit.getGlobalBounds().contains(mouse))    return 0;
            }
        }

        win.clear(darkGreen);

        // Header bar
        sf::RectangleShape header(sf::Vector2f(800, 80));
        header.setFillColor(sf::Color(0, 60, 0));
        win.draw(header);

        drawCenteredText(win, "MediCore Hospital Management System", 15, 28, white);
        drawCenteredText(win, "Please select your role to continue", 55, 16, lightGreen);

        // Decorative line
        sf::RectangleShape line(sf::Vector2f(400, 2));
        line.setFillColor(lightGreen);
        line.setPosition(200, 200);
        win.draw(line);

        drawCenteredText(win, "Login As:", 210, 22, white);

        drawButton(win, btnAdmin, "Admin", isHovered(btnAdmin, win) ? medGreen : sf::Color(0, 80, 0));
        drawButton(win, btnDoctor, "Doctor", isHovered(btnDoctor, win) ? medGreen : sf::Color(0, 80, 0));
        drawButton(win, btnPatient, "Patient", isHovered(btnPatient, win) ? medGreen : sf::Color(0, 80, 0));
        drawButton(win, btnExit, "Exit", isHovered(btnExit, win) ? sf::Color(180, 0, 0) : sf::Color(120, 0, 0));

        win.display();
    }
    return 0;
}

bool showLoginScreen(sf::RenderWindow& win, const char* role, int& outId, char* outPass)
{
    char idBuf[20] = "";
    char passBuf[30] = "";
    char msgBuf[100] = "";
    int activeField = 0; // 0=id, 1=pass

    sf::RectangleShape idBox(sf::Vector2f(300, 35));
    sf::RectangleShape passBox(sf::Vector2f(300, 35));
    sf::RectangleShape btnLogin(sf::Vector2f(200, 45));
    sf::RectangleShape btnBack(sf::Vector2f(120, 35));

    idBox.setPosition(250, 270);
    passBox.setPosition(250, 350);
    btnLogin.setPosition(300, 430);
    btnBack.setPosition(20, 20);

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                win.close();
                return false;
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);
                if (idBox.getGlobalBounds().contains(mouse))    activeField = 0;
                if (passBox.getGlobalBounds().contains(mouse))  activeField = 1;
                if (btnBack.getGlobalBounds().contains(mouse))  return false;

                if (btnLogin.getGlobalBounds().contains(mouse))
                {
                    outId = Validator::StrToInt(idBuf);
                    Validator::StrCopy(outPass, passBuf);
                    return true;
                }
            }

            if (event.type == sf::Event::TextEntered)
            {
                char c = (char)event.text.unicode;
                if (c == '\b') // backspace
                {
                    if (activeField == 0)
                    {
                        int len = Validator::StrLen(idBuf);
                        if (len > 0) idBuf[len - 1] = '\0';
                    }
                    else
                    {
                        int len = Validator::StrLen(passBuf);
                        if (len > 0) passBuf[len - 1] = '\0';
                    }
                }
                else if (c >= 32 && c < 127) // printable
                {
                    if (activeField == 0 && Validator::StrLen(idBuf) < 19)
                    {
                        int len = Validator::StrLen(idBuf);
                        idBuf[len] = c;
                        idBuf[len + 1] = '\0';
                    }
                    else if (activeField == 1 && Validator::StrLen(passBuf) < 29)
                    {
                        int len = Validator::StrLen(passBuf);
                        passBuf[len] = c;
                        passBuf[len + 1] = '\0';
                    }
                }
            }
        }

        win.clear(darkGreen);

        // Header
        sf::RectangleShape header(sf::Vector2f(800, 80));
        header.setFillColor(sf::Color(0, 60, 0));
        win.draw(header);

        drawCenteredText(win, "MediCore Hospital Management System", 15, 28, white);

        // Role title
        char roleTitle[60] = "";
        Validator::StrCopy(roleTitle, role);
        char suffix[] = " Login";
        int rlen = Validator::StrLen(roleTitle);
        int slen = Validator::StrLen(suffix);
        for (int i = 0; i <= slen; i++)
            roleTitle[rlen + i] = suffix[i];

        drawCenteredText(win, roleTitle, 110, 26, white);

        // Decorative line
        sf::RectangleShape line(sf::Vector2f(400, 2));
        line.setFillColor(lightGreen);
        line.setPosition(200, 160);
        win.draw(line);

        // Labels
        drawLabel(win, "ID:", 250, 245, 18, white);
        drawLabel(win, "Password:", 250, 325, 18, white);

        // Input boxes
        drawInputBox(win, idBox, idBuf, activeField == 0, false);
        drawInputBox(win, passBox, passBuf, activeField == 1, true);

        // Buttons
        drawButton(win, btnLogin, "Login", isHovered(btnLogin, win) ? medGreen : sf::Color(0, 80, 0));
        drawButton(win, btnBack, "Back", isHovered(btnBack, win) ? sf::Color(100, 100, 100) : sf::Color(60, 60, 60));

        // Message
        if (msgBuf[0] != '\0')
            drawCenteredText(win, msgBuf, 500, 16, sf::Color(255, 100, 100));

        win.display();
    }
    return false;
}

void runConsolePatient(Patient* p, Storage<Doctor>& doctors, Storage<Appointment>& appointments,
    Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    sf::RenderWindow win(sf::VideoMode(800, 600), "Patient Menu");
    win.setFramerateLimit(60);

   const char* labels[8] = {
        "1. Book Appointment",
        "2. Cancel Appointment",
        "3. View My Appointments",
        "4. View My Medical Records",
        "5. View My Bills",
        "6. Pay Bill",
        "7. Top Up Balance",
        "8. Logout"
    };

    sf::RectangleShape buttons[8];
    for (int i = 0; i < 8; i++)
    {
        buttons[i].setSize(sf::Vector2f(340, 45));
        buttons[i].setPosition(230, 130 + i * 55.f);
    }

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                for (int i = 0; i < 8; i++)
                {
                    if (buttons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == 0) { win.setVisible(false); p->scheduleVisit(doctors, appointments, bills);    win.setVisible(true); }
                        if (i == 1) { win.setVisible(false); p->dropVisit(appointments, bills);                 win.setVisible(true); }
                        if (i == 2) { win.setVisible(false); p->myVisits(appointments, doctors);               win.setVisible(true); }
                        if (i == 3) { win.setVisible(false); p->myHistory(prescriptions, doctors);             win.setVisible(true); }
                        if (i == 4) { win.setVisible(false); p->myCharges(bills);                              win.setVisible(true); }
                        if (i == 5) { win.setVisible(false); p->settleCharge(bills);                           win.setVisible(true); }
                        if (i == 6) { win.setVisible(false); p->addFunds();                                    win.setVisible(true); }
                        if (i == 7) { win.close(); return; } // Logout
                    }
                }
            }
        }

        win.clear(sf::Color(0, 100, 0));

        // Header bar
        sf::RectangleShape header(sf::Vector2f(800, 80));
        header.setFillColor(sf::Color(0, 60, 0));
        win.draw(header);

        drawCenteredText(win, "MediCore Hospital Management System", 10, 22, white);

        // Patient name + balance line
        char welcomeMsg[100] = "Welcome, ";
        Validator::StrCopy(welcomeMsg + Validator::StrLen(welcomeMsg), p->getName());
        drawCenteredText(win, welcomeMsg, 38, 16, lightGreen);

        char balMsg[60] = "Balance: PKR ";
        char balStr[20];
        Validator::IntToStr((int)p->getBalance(), balStr);
        Validator::StrCopy(balMsg + Validator::StrLen(balMsg), balStr);
        drawCenteredText(win, balMsg, 58, 14, white);

        // Draw menu buttons
        for (int i = 0; i < 8; i++)
        {
            sf::Color c;
            if (i == 7) // Logout red
                c = isHovered(buttons[i], win) ? sf::Color(180, 0, 0) : sf::Color(120, 0, 0);
            else
                c = isHovered(buttons[i], win) ? sf::Color(0, 160, 0) : sf::Color(0, 80, 0);

            drawButton(win, buttons[i], labels[i], c);
        }

        win.display();
    }
}
void runConsoleDoctor(Doctor* d, Storage<Patient>& patients, Storage<Appointment>& appointments,
    Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    sf::RenderWindow win(sf::VideoMode(800, 600), "Doctor Menu");
    win.setFramerateLimit(60);

    const char* labels[6] = {
        "1. View Today's Appointments",
        "2. Mark Appointment Complete",
        "3. Mark Appointment No-Show",
        "4. Write Prescription",
        "5. View Patient Medical History",
        "6. Logout"
    };

    sf::RectangleShape buttons[6];
    for (int i = 0; i < 6; i++)
    {
        buttons[i].setSize(sf::Vector2f(360, 48));
        buttons[i].setPosition(220, 140 + i * 62.f);
    }

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                for (int i = 0; i < 6; i++)
                {
                    if (buttons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == 0) { win.setVisible(false); d->todaySchedule(appointments, patients);                    win.setVisible(true); }
                        if (i == 1) { win.setVisible(false); d->visitDone(appointments);                                  win.setVisible(true); }
                        if (i == 2) { win.setVisible(false); d->patientMissed(appointments, bills);                       win.setVisible(true); }
                        if (i == 3) { win.setVisible(false); d->writeNotes(appointments, prescriptions);                  win.setVisible(true); }
                        if (i == 4) { win.setVisible(false); d->patientRecord(patients, appointments, prescriptions);     win.setVisible(true); }
                        if (i == 5) { win.close(); return; } // Logout
                    }
                }
            }
        }

        win.clear(sf::Color(0, 100, 0));

        // Header bar
        sf::RectangleShape header(sf::Vector2f(800, 80));
        header.setFillColor(sf::Color(0, 60, 0));
        win.draw(header);

        drawCenteredText(win, "MediCore Hospital Management System", 10, 22, white);

        // Doctor name + specialization
        char welcomeMsg[120] = "Welcome, Dr. ";
        Validator::StrCopy(welcomeMsg + Validator::StrLen(welcomeMsg), d->getName());
        drawCenteredText(win, welcomeMsg, 38, 16, lightGreen);

        char specMsg[80] = "Specialization: ";
        Validator::StrCopy(specMsg + Validator::StrLen(specMsg), d->getSpecialization());
        drawCenteredText(win, specMsg, 58, 14, white);

        // Draw menu buttons
        for (int i = 0; i < 6; i++)
        {
            sf::Color c;
            if (i == 5) // Logout red
                c = isHovered(buttons[i], win) ? sf::Color(180, 0, 0) : sf::Color(120, 0, 0);
            else
                c = isHovered(buttons[i], win) ? sf::Color(0, 160, 0) : sf::Color(0, 80, 0);

            drawButton(win, buttons[i], labels[i], c);
        }

        win.display();
    }
}
void runConsoleAdmin(Admin* a, Storage<Patient>& patients, Storage<Doctor>& doctors,
    Storage<Appointment>& appointments, Storage<Bill>& bills,
    Storage<Prescription>& prescriptions)
{
    sf::RenderWindow win(sf::VideoMode(800, 650), "Admin Panel");
    win.setFramerateLimit(60);

    const char* labels[10] = {
        "1. Add Doctor",
        "2. Remove Doctor",
        "3. View All Patients",
        "4. View All Doctors",
        "5. View All Appointments",
        "6. View Unpaid Bills",
        "7. Discharge Patient",
        "8. View Security Log",
        "9. Generate Daily Report",
        "10. Logout"
    };

    sf::RectangleShape buttons[10];
    for (int i = 0; i < 10; i++)
    {
        buttons[i].setSize(sf::Vector2f(360, 42));
        buttons[i].setPosition(220, 95 + i * 50.f);
    }

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                for (int i = 0; i < 10; i++)
                {
                    if (buttons[i].getGlobalBounds().contains(mouse))
                    {
                        if (i == 0) { win.setVisible(false); a->hireDoc(doctors);                                                    win.setVisible(true); }
                        if (i == 1) { win.setVisible(false); a->fireDoc(doctors, appointments);                                      win.setVisible(true); }
                        if (i == 2) { win.setVisible(false); a->allPatients(patients, bills);                                        win.setVisible(true); }
                        if (i == 3) { win.setVisible(false); a->allDoc(doctors);                                                     win.setVisible(true); }
                        if (i == 4) { win.setVisible(false); a->allVisits(appointments, patients, doctors);                          win.setVisible(true); }
                        if (i == 5) { win.setVisible(false); a->pendingCharges(bills, patients);                                     win.setVisible(true); }
                        if (i == 6) { win.setVisible(false); a->removePatient(patients, appointments, bills, prescriptions);         win.setVisible(true); }
                        if (i == 7) { win.setVisible(false); a->securityEvents();                                                    win.setVisible(true); }
                        if (i == 8) { win.setVisible(false); a->dailySummary(appointments, bills, patients, doctors);               win.setVisible(true); }
                        if (i == 9) { win.close(); return; } // Logout
                    }
                }
            }
        }

        win.clear(sf::Color(0, 100, 0));

        // Header bar
        sf::RectangleShape header(sf::Vector2f(800, 80));
        header.setFillColor(sf::Color(0, 60, 0));
        win.draw(header);

        drawCenteredText(win, "MediCore Hospital Management System", 10, 22, white);
        drawCenteredText(win, "Admin Panel", 42, 16, lightGreen);

        for (int i = 0; i < 10; i++)
        {
            sf::Color c;
            if (i == 9) 
                c = isHovered(buttons[i], win) ? sf::Color(180, 0, 0) : sf::Color(120, 0, 0);
            else
                c = isHovered(buttons[i], win) ? sf::Color(0, 160, 0) : sf::Color(0, 80, 0);

            drawButton(win, buttons[i], labels[i], c);
        }

        win.display();
    }
}

void showmenu(Storage<Patient>& patients, Storage<Doctor>& doctors,
    Storage<Appointment>& appointments, Storage<Bill>& bills,
    Storage<Prescription>& prescriptions, Admin* admin)
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "MediCore Hospital Management System");
    window.setFramerateLimit(60);

    if (!font.loadFromFile("arial.ttf"))
    {
        cout << "Font not found! Make sure arial.ttf is in project folder.\n";
        return;
    }

    while (window.isOpen())
    {
        int role = showRoleScreen(window);

        if (role == 0) break;

        int id = 0;
        char pass[30] = "";
        const char* roleStr = role == 1 ? "Admin" : role == 2 ? "Doctor" : "Patient";

        int attempts = 0;
        bool loggedIn = false;

        while (attempts < 3 && window.isOpen())
        {
            bool submitted = showLoginScreen(window, roleStr, id, pass);
            if (!submitted) break;

            // validate credentials
            if (role == 1)
            {
                if (admin != nullptr && admin->getId() == id &&
                    Validator::StrEqual(admin->getPassword(), pass))
                {
                    loggedIn = true;
                    break;
                }
            }
            else if (role == 2)
            {
                Doctor* d = doctors.findById(id);
                if (d != nullptr && Validator::StrEqual(d->getPassword(), pass))
                {
                    loggedIn = true;
                    break;
                }
            }
            else if (role == 3)
            {
                Patient* p = patients.findById(id);
                if (p != nullptr && Validator::StrEqual(p->getPassword(), pass))
                {
                    loggedIn = true;
                    break;
                }
            }

            attempts++;
            cout << "Invalid ID or password. " << 3 - attempts << " attempts remaining.\n";
        }

        if (!loggedIn)
        {
            cout << "Account locked. Contact admin.\n";
            char timestamp[30];
            time_t now = time(0);
            struct tm t;
            localtime_s(&t, &now);
            strftime(timestamp, 30, "%d-%m-%Y %H:%M:%S", &t);
            fileHandle::appSecurityLog(timestamp, roleStr, "unknown", "LOCKED");
            continue;
        }

        // hand off to console menu
        if (role == 1)
            runConsoleAdmin(admin, patients, doctors, appointments, bills, prescriptions);
        else if (role == 2)
        {
            Doctor* d = doctors.findById(id);
            if (d) runConsoleDoctor(d, patients, appointments, bills, prescriptions);
        }
        else if (role == 3)
        {
            Patient* p = patients.findById(id);
            if (p) runConsolePatient(p, doctors, appointments, bills, prescriptions);
        }
    }
}

void loaddata(Storage<Patient>& patients, Storage<Doctor>& doctors,
    Storage<Appointment>& appointments, Storage<Bill>& bills,
    Storage<Prescription>& prescriptions, Admin*& admin)
{
    try
    {
        fileHandle::getPatients(patients);
        fileHandle::getDoctors(doctors);
        fileHandle::getAppointments(appointments);
        fileHandle::getBills(bills);
        fileHandle::getPrescriptions(prescriptions);
        admin = fileHandle::getAdmin();
    }
    catch (FileNotFoundException& e)
    {
        cout << e.what() << endl;
        exit(1);
    }
}


int main()
{
    Storage<Patient> patients;
    Storage<Doctor> doctors;
    Storage<Appointment> appointments;
    Storage<Bill> bills;
    Storage<Prescription> prescriptions;
    Admin* admin = nullptr;

    loaddata(patients, doctors, appointments, bills, prescriptions, admin);
    showmenu(patients, doctors, appointments, bills, prescriptions, admin);
    cleanupMemory(admin);

    return 0;
}

void cleanupMemory(Admin* admin)
{
    delete admin;
}
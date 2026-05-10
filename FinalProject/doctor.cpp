#include "doctor.h"
#include "storage.h"
#include "patient.h"
#include "appointment.h"
#include "bill.h"
#include "prescription.h"
#include "filehandle.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
using namespace std;

static sf::Font docFont;
static bool docFontLoaded = false;

static void loadFont()
{
    if (!docFontLoaded)
    {
        docFont.loadFromFile("arial.ttf");
        docFontLoaded = true;
    }
}

static sf::Color BG(0, 100, 0);
static sf::Color DARK(0, 60, 0);
static sf::Color MED(0, 160, 0);
static sf::Color LIGHT(144, 238, 144);
static sf::Color WHITE(255, 255, 255);
static sf::Color BLACK(0, 0, 0);
static sf::Color RED(200, 0, 0);

static void drawText(sf::RenderWindow& win, const char* str, float x, float y, int size, sf::Color color)
{
    sf::Text t;
    t.setFont(docFont);
    t.setString(str);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setPosition(x, y);
    win.draw(t);
}

static void drawCentered(sf::RenderWindow& win, const char* str, float y, int size, sf::Color color)
{
    sf::Text t;
    t.setFont(docFont);
    t.setString(str);
    t.setCharacterSize(size);
    t.setFillColor(color);
    sf::FloatRect r = t.getLocalBounds();
    t.setPosition((800 - r.width) / 2 - r.left, y);
    win.draw(t);
}

static void drawBtn(sf::RenderWindow& win, sf::RectangleShape& btn, const char* label, sf::Color c)
{
    btn.setFillColor(c);
    btn.setOutlineColor(WHITE);
    btn.setOutlineThickness(2);
    win.draw(btn);

    sf::Text t;
    t.setFont(docFont);
    t.setString(label);
    t.setCharacterSize(16);
    t.setFillColor(WHITE);
    sf::FloatRect tb = t.getLocalBounds();
    sf::FloatRect bb = btn.getGlobalBounds();
    t.setPosition(bb.left + (bb.width - tb.width) / 2 - tb.left,
        bb.top + (bb.height - tb.height) / 2 - tb.top);
    win.draw(t);
}

static void drawInputBox(sf::RenderWindow& win, sf::RectangleShape& box, const char* content, bool active)
{
    box.setFillColor(WHITE);
    box.setOutlineColor(active ? MED : sf::Color(180, 180, 180));
    box.setOutlineThickness(2);
    win.draw(box);

    sf::Text t;
    t.setFont(docFont);
    t.setString(content);
    t.setCharacterSize(14);
    t.setFillColor(BLACK);
    sf::FloatRect bb = box.getGlobalBounds();
    t.setPosition(bb.left + 8, bb.top + 8);
    win.draw(t);
}

static bool isHover(sf::RectangleShape& btn, sf::RenderWindow& win)
{
    sf::Vector2i m = sf::Mouse::getPosition(win);
    return btn.getGlobalBounds().contains((float)m.x, (float)m.y);
}

static void drawHeader(sf::RenderWindow& win, const char* title)
{
    sf::RectangleShape header(sf::Vector2f(800, 70));
    header.setFillColor(DARK);
    win.draw(header);
    drawCentered(win, "MediCore Hospital", 5, 22, WHITE);
    drawCentered(win, title, 35, 16, LIGHT);
}

static void handleTextInput(sf::Event& event, char* buf, int maxLen, bool numbersOnly = false)
{
    char c = (char)event.text.unicode;
    if (c == '\b')
    {
        int len = Validator::StrLen(buf);
        if (len > 0) buf[len - 1] = '\0';
    }
    else if (c >= 32 && c < 127 && Validator::StrLen(buf) < maxLen - 1)
    {
        if (numbersOnly && (c < '0' || c > '9')) return;
        int len = Validator::StrLen(buf);
        buf[len] = c;
        buf[len + 1] = '\0';
    }
}

static void getTodayStr(char* buf)
{
    time_t now = time(0);
    struct tm t;
    localtime_s(&t, &now);
    strftime(buf, 12, "%d-%m-%Y", &t);
}


Doctor::Doctor(int id, const char* n, const char* p, const char* c, const char* spec, float fee)
    : person(id, n, p, c)
{
    Validator::StrCopy(specialization, spec);
    this->fee = fee;
}

Doctor::~Doctor() {}


const char* Doctor::getSpecialization() { return specialization; }
float Doctor::getFee() { return fee; }


bool Doctor::operator==(const Doctor& other) { return id == other.id; }

ostream& operator<<(ostream& i, const Doctor& d)
{
    i << "ID: " << d.id << " Name: " << d.name
        << " Specialization: " << d.specialization
        << " Fee: PKR " << d.fee;
    return i;
}

void Doctor::login() {}


void Doctor::displayMenu()
{
    cout << "Welcome Dr." << name << " | Specialization: " << specialization << endl;
    cout << "1. View Today's Appointments\n2. Mark Appointment Complete\n";
    cout << "3. Mark Appointment No-Show\n4. Write Prescription\n";
    cout << "5. View Patient Medical History\n6. Logout\n";
}


void Doctor::todaySchedule(Storage<Appointment>& appointments, Storage<Patient>& patients)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Today's Appointments");
    win.setFramerateLimit(60);

    char today[12];
    getTodayStr(today);

    sf::RectangleShape btnClose(sf::Vector2f(150, 40));
    btnClose.setPosition(325, 530);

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
                if (btnClose.getGlobalBounds().contains(mouse)) { win.close(); return; }
            }
        }

        win.clear(BG);
        drawHeader(win, "Today's Appointments");

        drawText(win, "ID", 30, 85, 14, LIGHT);
        drawText(win, "Patient", 100, 85, 14, LIGHT);
        drawText(win, "Time", 350, 85, 14, LIGHT);
        drawText(win, "Status", 470, 85, 14, LIGHT);

        sf::RectangleShape div(sf::Vector2f(760, 1));
        div.setFillColor(LIGHT);
        div.setPosition(20, 105);
        win.draw(div);

        int y = 115;
        bool found = false;

        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment* a = *(appointments.getAll() + i);
            if (a->getDoctorId() == id && Validator::StrEqual(a->getDate(), today))
            {
                found = true;
                Patient* p = patients.findById(a->getPatientId());

                char idStr[10];
                Validator::IntToStr(a->getId(), idStr);

                drawText(win, idStr, 30, (float)y, 13, WHITE);
                drawText(win, p ? p->getName() : "Unknown", 100, (float)y, 13, WHITE);
                drawText(win, a->getTime(), 350, (float)y, 13, WHITE);

                sf::Color sc = Validator::StrEqual(a->getStat(), "completed") ? LIGHT :
                    Validator::StrEqual(a->getStat(), "cancelled") ? sf::Color(255, 100, 100) : WHITE;
                drawText(win, a->getStat(), 470, (float)y, 13, sc);
                y += 28;
            }
        }

        if (!found)
            drawCentered(win, "No appointments scheduled for today.", 300, 18, LIGHT);

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Doctor::visitDone(Storage<Appointment>& appointments)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Mark Appointment Complete");
    win.setFramerateLimit(60);

    char today[12];
    getTodayStr(today);

    char appIdBuf[10] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=list, 1=input, 2=done

    sf::RectangleShape inputBox(sf::Vector2f(200, 35));
    sf::RectangleShape btnNext(sf::Vector2f(160, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(300, 370);
    btnNext.setPosition(320, 460);
    btnBack.setPosition(20, 20);

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered && stage == 1)
                handleTextInput(event, appIdBuf, 10, true);

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (btnBack.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0) { win.close(); return; }
                    stage--; msgBuf[0] = '\0';
                }

                if (btnNext.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0) { stage = 1; msgBuf[0] = '\0'; }
                    else if (stage == 1)
                    {
                        int appId = Validator::StrToInt(appIdBuf);
                        Appointment* a = appointments.findById(appId);

                        if (!a || a->getDoctorId() != id ||
                            !Validator::StrEqual(a->getStat(), "pending") ||
                            !Validator::StrEqual(a->getDate(), today))
                        {
                            Validator::StrCopy(msgBuf, "Invalid appointment ID.");
                        }
                        else
                        {
                            a->setStat("completed");
                            fileHandle::changeAppointment(a);
                            Validator::StrCopy(msgBuf, "Appointment marked as completed.");
                            stage = 2;
                        }
                    }
                    else if (stage == 2) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Mark Appointment Complete");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Today's Pending Appointments", 90, 20, WHITE);
            int y = 130;
            bool found = false;
            for (int i = 0; i < appointments.size(); i++)
            {
                Appointment* a = *(appointments.getAll() + i);
                if (a->getDoctorId() == id &&
                    Validator::StrEqual(a->getDate(), today) &&
                    Validator::StrEqual(a->getStat(), "pending"))
                {
                    found = true;
                    char line[80] = "ID: ";
                    char idStr[10];
                    Validator::IntToStr(a->getId(), idStr);
                    Validator::StrCopy(line + Validator::StrLen(line), idStr);
                    Validator::StrCopy(line + Validator::StrLen(line), "   Time: ");
                    Validator::StrCopy(line + Validator::StrLen(line), a->getTime());
                    drawText(win, line, 80, (float)y, 16, WHITE);
                    y += 30;
                }
            }
            if (!found)
                drawCentered(win, "No pending appointments today.", 300, 18, LIGHT);
            else
                drawBtn(win, btnNext, "Select One", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 1)
        {
            drawCentered(win, "Enter Appointment ID to Mark Complete", 200, 18, WHITE);
            drawInputBox(win, inputBox, appIdBuf, true);
            drawBtn(win, btnNext, "Confirm", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
            if (msgBuf[0] != '\0')
                drawCentered(win, msgBuf, 530, 14, sf::Color(255, 100, 100));
        }
        else if (stage == 2)
        {
            drawCentered(win, msgBuf, 270, 20, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        win.display();
    }
}


void Doctor::patientMissed(Storage<Appointment>& appointments, Storage<Bill>& bills)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Mark No-Show");
    win.setFramerateLimit(60);

    char today[12];
    getTodayStr(today);

    char appIdBuf[10] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=list, 1=input, 2=done

    sf::RectangleShape inputBox(sf::Vector2f(200, 35));
    sf::RectangleShape btnNext(sf::Vector2f(160, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(300, 370);
    btnNext.setPosition(320, 460);
    btnBack.setPosition(20, 20);

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered && stage == 1)
                handleTextInput(event, appIdBuf, 10, true);

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (btnBack.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0) { win.close(); return; }
                    stage--; msgBuf[0] = '\0';
                }

                if (btnNext.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0) { stage = 1; msgBuf[0] = '\0'; }
                    else if (stage == 1)
                    {
                        int appId = Validator::StrToInt(appIdBuf);
                        Appointment* a = appointments.findById(appId);

                        if (!a || a->getDoctorId() != id ||
                            !Validator::StrEqual(a->getStat(), "pending") ||
                            !Validator::StrEqual(a->getDate(), today))
                        {
                            Validator::StrCopy(msgBuf, "Invalid appointment ID.");
                        }
                        else
                        {
                            a->setStat("noshow");
                            fileHandle::changeAppointment(a);

                            // cancel bill, no refund
                            for (int i = 0; i < bills.size(); i++)
                            {
                                Bill* b = *(bills.getAll() + i);
                                if (b->getAppointmentId() == appId)
                                {
                                    b->setStatus("cancelled");
                                    fileHandle::changeBill(b);
                                    break;
                                }
                            }

                            Validator::StrCopy(msgBuf, "Appointment marked as no-show.");
                            stage = 2;
                        }
                    }
                    else if (stage == 2) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Mark No-Show");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Today's Pending Appointments", 90, 20, WHITE);
            int y = 130;
            bool found = false;
            for (int i = 0; i < appointments.size(); i++)
            {
                Appointment* a = *(appointments.getAll() + i);
                if (a->getDoctorId() == id &&
                    Validator::StrEqual(a->getDate(), today) &&
                    Validator::StrEqual(a->getStat(), "pending"))
                {
                    found = true;
                    char line[80] = "ID: ";
                    char idStr[10];
                    Validator::IntToStr(a->getId(), idStr);
                    Validator::StrCopy(line + Validator::StrLen(line), idStr);
                    Validator::StrCopy(line + Validator::StrLen(line), "   Time: ");
                    Validator::StrCopy(line + Validator::StrLen(line), a->getTime());
                    drawText(win, line, 80, (float)y, 16, WHITE);
                    y += 30;
                }
            }
            if (!found)
                drawCentered(win, "No pending appointments today.", 300, 18, LIGHT);
            else
                drawBtn(win, btnNext, "Select One", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 1)
        {
            drawCentered(win, "Enter Appointment ID to Mark No-Show", 200, 18, WHITE);
            drawInputBox(win, inputBox, appIdBuf, true);
            drawBtn(win, btnNext, "Confirm", isHover(btnNext, win) ? sf::Color(150, 0, 0) : RED);
            if (msgBuf[0] != '\0')
                drawCentered(win, msgBuf, 530, 14, sf::Color(255, 100, 100));
        }
        else if (stage == 2)
        {
            drawCentered(win, msgBuf, 270, 20, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        win.display();
    }
}

void Doctor::writeNotes(Storage<Appointment>& appointments, Storage<Prescription>& prescriptions)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Write Prescription");
    win.setFramerateLimit(60);

    char appIdBuf[10] = "";
    char medicines[500] = "";
    char notes[300] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=appId, 1=medicines, 2=notes, 3=done

    sf::RectangleShape inputId(sf::Vector2f(200, 35));
    sf::RectangleShape inputMed(sf::Vector2f(560, 35));
    sf::RectangleShape inputNotes(sf::Vector2f(560, 35));
    sf::RectangleShape btnNext(sf::Vector2f(160, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputId.setPosition(300, 300);
    inputMed.setPosition(120, 300);
    inputNotes.setPosition(120, 380);
    btnNext.setPosition(320, 480);
    btnBack.setPosition(20, 20);

    Appointment* selectedApp = nullptr;

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered)
            {
                if (stage == 0) handleTextInput(event, appIdBuf, 10, true);
                else if (stage == 1) handleTextInput(event, medicines, 500);
                else if (stage == 2) handleTextInput(event, notes, 300);
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (btnBack.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0) { win.close(); return; }
                    stage--; msgBuf[0] = '\0';
                }

                if (btnNext.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0)
                    {
                        int appId = Validator::StrToInt(appIdBuf);
                        selectedApp = appointments.findById(appId);

                        if (!selectedApp || selectedApp->getDoctorId() != id ||
                            !Validator::StrEqual(selectedApp->getStat(), "completed"))
                        {
                            Validator::StrCopy(msgBuf, "Invalid appointment ID.");
                        }
                        else
                        {
                            // check duplicate prescription
                            bool dup = false;
                            for (int i = 0; i < prescriptions.size(); i++)
                            {
                                Prescription* p = *(prescriptions.getAll() + i);
                                if (p->getAppointmentId() == appId) { dup = true; break; }
                            }
                            if (dup)
                                Validator::StrCopy(msgBuf, "Prescription already written for this appointment.");
                            else
                            {
                                stage = 1; msgBuf[0] = '\0';
                            }
                        }
                    }
                    else if (stage == 1)
                    {
                        if (Validator::StrLen(medicines) == 0)
                            Validator::StrCopy(msgBuf, "Medicines cannot be empty.");
                        else { stage = 2; msgBuf[0] = '\0'; }
                    }
                    else if (stage == 2)
                    {
                        // save prescription
                        int newPresId = 1;
                        for (int i = 0; i < prescriptions.size(); i++)
                        {
                            Prescription* p = *(prescriptions.getAll() + i);
                            if (p->getId() >= newPresId) newPresId = p->getId() + 1;
                        }

                        char today[12];
                        getTodayStr(today);

                        Prescription* newPres = new Prescription(
                            newPresId,
                            selectedApp->getId(),
                            selectedApp->getPatientId(),
                            id, today, medicines, notes
                        );

                        prescriptions.add(newPres);
                        fileHandle::appPrescription(newPres);
                        Validator::StrCopy(msgBuf, "Prescription saved successfully.");
                        stage = 3;
                    }
                    else if (stage == 3) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Write Prescription");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Enter Completed Appointment ID", 120, 20, WHITE);
            drawInputBox(win, inputId, appIdBuf, true);
            drawBtn(win, btnNext, "Next", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 1)
        {
            drawCentered(win, "Enter Medicines", 120, 20, WHITE);
            drawCentered(win, "(e.g. Paracetamol 500mg;Amoxicillin 250mg)", 150, 13, LIGHT);
            drawInputBox(win, inputMed, medicines, true);
            drawBtn(win, btnNext, "Next", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 2)
        {
            drawCentered(win, "Enter Medicines", 120, 20, WHITE);
            drawCentered(win, "(e.g. Paracetamol 500mg;Amoxicillin 250mg)", 150, 13, LIGHT);
            drawInputBox(win, inputMed, medicines, false);

            drawCentered(win, "Enter Notes (max 300 chars)", 320, 18, WHITE);
            drawInputBox(win, inputNotes, notes, true);
            drawBtn(win, btnNext, "Save", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 3)
        {
            drawCentered(win, msgBuf, 270, 20, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        if (msgBuf[0] != '\0' && stage != 3)
            drawCentered(win, msgBuf, 540, 14, sf::Color(255, 100, 100));

        win.display();
    }
}


void Doctor::patientRecord(Storage<Patient>& patients, Storage<Appointment>& appointments, Storage<Prescription>& prescriptions)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Patient Medical History");
    win.setFramerateLimit(60);

    char patIdBuf[10] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=input, 1=records, 2=denied

    sf::RectangleShape inputBox(sf::Vector2f(200, 35));
    sf::RectangleShape btnNext(sf::Vector2f(160, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));
    sf::RectangleShape btnClose(sf::Vector2f(150, 40));

    inputBox.setPosition(300, 300);
    btnNext.setPosition(320, 400);
    btnBack.setPosition(20, 20);
    btnClose.setPosition(325, 530);

    Patient* selectedPatient = nullptr;

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered && stage == 0)
                handleTextInput(event, patIdBuf, 10, true);

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (btnBack.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0) { win.close(); return; }
                    stage = 0; msgBuf[0] = '\0'; patIdBuf[0] = '\0';
                }

                if (stage == 0 && btnNext.getGlobalBounds().contains(mouse))
                {
                    int patId = Validator::StrToInt(patIdBuf);
                    selectedPatient = patients.findById(patId);

                    if (!selectedPatient)
                    {
                        Validator::StrCopy(msgBuf, "Access denied. You can only view records of your own patients.");
                    }
                    else
                    {
                        // check if doctor has a completed appointment with this patient
                        bool hasPatient = false;
                        for (int i = 0; i < appointments.size(); i++)
                        {
                            Appointment* a = *(appointments.getAll() + i);
                            if (a->getDoctorId() == id &&
                                a->getPatientId() == patId &&
                                Validator::StrEqual(a->getStat(), "completed"))
                            {
                                hasPatient = true; break;
                            }
                        }

                        if (!hasPatient)
                            Validator::StrCopy(msgBuf, "Access denied. You can only view records of your own patients.");
                        else
                        {
                            stage = 1; msgBuf[0] = '\0';
                        }
                    }
                }

                if (stage == 1 && btnClose.getGlobalBounds().contains(mouse))
                {
                    win.close(); return;
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Patient Medical History");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Enter Patient ID", 130, 20, WHITE);
            drawInputBox(win, inputBox, patIdBuf, true);
            drawBtn(win, btnNext, "View History", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));

            if (msgBuf[0] != '\0')
                drawCentered(win, msgBuf, 480, 14, sf::Color(255, 100, 100));
        }
        else if (stage == 1)
        {
            // column headers
            char headerLine[100] = "History for: ";
            Validator::StrCopy(headerLine + Validator::StrLen(headerLine), selectedPatient->getName());
            drawCentered(win, headerLine, 80, 18, LIGHT);

            drawText(win, "Date", 30, 110, 14, LIGHT);
            drawText(win, "Medicines", 150, 110, 14, LIGHT);
            drawText(win, "Notes", 480, 110, 14, LIGHT);

            sf::RectangleShape div(sf::Vector2f(760, 1));
            div.setFillColor(LIGHT);
            div.setPosition(20, 130);
            win.draw(div);

            int y = 140;
            bool found = false;
            int patId = Validator::StrToInt(patIdBuf);

            for (int i = 0; i < prescriptions.size(); i++)
            {
                Prescription* pres = *(prescriptions.getAll() + i);
                if (pres->getPatientId() == patId && pres->getDocId() == id)
                {
                    found = true;
                    drawText(win, pres->getDate(), 30, (float)y, 12, WHITE);
                    drawText(win, pres->getMdcn(), 150, (float)y, 12, WHITE);
                    drawText(win, pres->getNotes(), 480, (float)y, 12, WHITE);
                    y += 30;
                }
            }

            if (!found)
                drawCentered(win, "No records found.", 350, 18, LIGHT);

            drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        }

        win.display();
    }
}

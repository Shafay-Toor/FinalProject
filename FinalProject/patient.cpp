#include "Patient.h"
#include "storage.h"
#include "doctor.h"
#include "appointment.h"
#include "bill.h"
#include "filehandle.h"
#include "prescription.h"
#include "hospitalexception.h"
#include "InvalidInputException.h"
#include "InsuffiecientFundsException.h"
#include "SlotUnavailableException.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
using namespace std;

static sf::Font patFont;
static bool fontLoaded = false;

static void loadFont()
{
    if (!fontLoaded)
    {
        patFont.loadFromFile("arial.ttf");
        fontLoaded = true;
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
    t.setFont(patFont);
    t.setString(str);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setPosition(x, y);
    win.draw(t);
}

static void drawCentered(sf::RenderWindow& win, const char* str, float y, int size, sf::Color color)
{
    sf::Text t;
    t.setFont(patFont);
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
    t.setFont(patFont);
    t.setString(label);
    t.setCharacterSize(16);
    t.setFillColor(WHITE);
    sf::FloatRect tb = t.getLocalBounds();
    sf::FloatRect bb = btn.getGlobalBounds();
    t.setPosition(bb.left + (bb.width - tb.width) / 2 - tb.left,
        bb.top + (bb.height - tb.height) / 2 - tb.top);
    win.draw(t);
}

static void drawInputBox(sf::RenderWindow& win, sf::RectangleShape& box, const char* content, bool active, bool isPass)
{
    box.setFillColor(WHITE);
    box.setOutlineColor(active ? MED : sf::Color(180, 180, 180));
    box.setOutlineThickness(2);
    win.draw(box);

    char display[200] = "";
    if (isPass)
    {
        int len = Validator::StrLen(content);
        for (int i = 0; i < len && i < 199; i++) display[i] = '*';
        display[len] = '\0';
    }
    else
        Validator::StrCopy(display, content);

    sf::Text t;
    t.setFont(patFont);
    t.setString(display);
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
        if (numbersOnly && (c < '0' || c > '9') && c != '-' && c != ':' && c != '.') return;
        int len = Validator::StrLen(buf);
        buf[len] = c;
        buf[len + 1] = '\0';
    }
}


Patient::Patient(int id, const char* n, const char* p, const char* c, int age, const char* g, float balance)
    : person(id, n, p, c)
{
    this->age = age;
    this->balance = balance;
    Validator::StrCopy(gender, g);
}

Patient::~Patient() {}


int Patient::getAge() { return age; }
const char* Patient::getGender() { return gender; }
float Patient::getBalance() { return balance; }
void Patient::setBalance(float amount) { balance = amount; }


Patient& Patient::operator+=(float amount) { balance += amount; return *this; }
Patient& Patient::operator-=(float amount) { balance -= amount; return *this; }
bool Patient::operator==(const Patient& other) { return id == other.id; }

ostream& operator<<(ostream& i, const Patient& p)
{
    i << "ID: " << p.id << " Name: " << p.name << " Age: " << p.age << " Balance: PKR " << p.balance;
    return i;
}

void Patient::login() {}


void Patient::displayMenu()
{
    cout << "Welcome, " << name << endl;
    cout << "Balance: PKR " << balance << endl;
    cout << "1. Book Appointment\n2. Cancel Appointment\n3. View My Appointments\n";
    cout << "4. View My Medical Records\n5. View My Bills\n6. Pay Bill\n7. Top Up Balance\n8. Logout\n";
}

// ── SCHEDULE VISIT ───────────────────────────────────────────

void Patient::scheduleVisit(Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Book Appointment");
    win.setFramerateLimit(60);

    char spec[50] = "";
    char docIdBuf[10] = "";
    char dateBuf[12] = "";
    char slotBuf[6] = "";
    char msgBuf[200] = "";

   int stage = 0;
    int activeField = 0;

    sf::RectangleShape inputBox(sf::Vector2f(300, 35));
    sf::RectangleShape btnNext(sf::Vector2f(150, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(250, 300);
    btnNext.setPosition(325, 500);
    btnBack.setPosition(20, 20);

    // slot buttons
    sf::RectangleShape slotBtns[8];
    const char* slots[8] = { "09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00" };
    bool slotTaken[8] = { false };
    for (int i = 0; i < 8; i++)
    {
        slotBtns[i].setSize(sf::Vector2f(140, 40));
        slotBtns[i].setPosition(100.f + (i % 4) * 160.f, 300.f + (i / 4) * 60.f);
    }

    Doctor* selectedDoc = nullptr;
    int docId = 0;

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered)
            {
                if (stage == 0) handleTextInput(event, spec, 50);
                else if (stage == 2) handleTextInput(event, docIdBuf, 10, true);
                else if (stage == 3) handleTextInput(event, dateBuf, 12);
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (btnBack.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0) { win.close(); return; }
                    stage--;
                    msgBuf[0] = '\0';
                }

                if (btnNext.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0)
                    {
                        // search doctors by spec
                        bool found = false;
                        for (int i = 0; i < doctors.size(); i++)
                        {
                            Doctor* d = *(doctors.getAll() + i);
                            if (Validator::StrEqualIgnoreCase(d->getSpecialization(), spec))
                            {
                                found = true; break;
                            }
                        }
                        if (!found)
                            Validator::StrCopy(msgBuf, "No doctors found for that specialization.");
                        else
                        {
                            stage = 1; msgBuf[0] = '\0';
                        }
                    }
                    else if (stage == 1) { stage = 2; msgBuf[0] = '\0'; }
                    else if (stage == 2)
                    {
                        docId = Validator::StrToInt(docIdBuf);
                        selectedDoc = doctors.findById(docId);
                        if (!selectedDoc)
                            Validator::StrCopy(msgBuf, "Doctor not found.");
                        else
                        {
                            stage = 3; msgBuf[0] = '\0';
                        }
                    }
                    else if (stage == 3)
                    {
                        if (!Validator::isValidDate(dateBuf))
                            Validator::StrCopy(msgBuf, "Invalid date. Use DD-MM-YYYY.");
                        else
                        {
                            // compute taken slots
                            for (int i = 0; i < 8; i++)
                            {
                                slotTaken[i] = false;
                                for (int j = 0; j < appointments.size(); j++)
                                {
                                    Appointment* a = *(appointments.getAll() + j);
                                    if (a->getDoctorId() == docId &&
                                        Validator::StrEqual(a->getDate(), dateBuf) &&
                                        Validator::StrEqual(a->getTime(), slots[i]) &&
                                        Validator::StrEqual(a->getStat(), "pending"))
                                    {
                                        slotTaken[i] = true; break;
                                    }
                                }
                            }
                            stage = 4;
                            msgBuf[0] = '\0';
                        }
                    }
                }

                // slot selection
                if (stage == 4)
                {
                    for (int i = 0; i < 8; i++)
                    {
                        if (!slotTaken[i] && slotBtns[i].getGlobalBounds().contains(mouse))
                        {
                            Validator::StrCopy(slotBuf, slots[i]);
                            stage = 5;
                            msgBuf[0] = '\0';
                        }
                    }
                }

                // confirm booking
                if (stage == 5 && btnNext.getGlobalBounds().contains(mouse))
                {
                    try
                    {
                        if (balance < selectedDoc->getFee())
                            throw InsufficientFundsException("Insufficient funds.");

                        *this -= selectedDoc->getFee();

                        int newAppId = 1;
                        for (int i = 0; i < appointments.size(); i++)
                        {
                            Appointment* a = *(appointments.getAll() + i);
                            if (a->getId() >= newAppId) newAppId = a->getId() + 1;
                        }

                        char today[12];
                        time_t now = time(0);
                        struct tm t;
                        localtime_s(&t, &now);
                        strftime(today, 12, "%d-%m-%Y", &t);

                        Appointment* newApp = new Appointment(newAppId, id, docId, dateBuf, slotBuf, "pending");
                        appointments.add(newApp);
                        fileHandle::appAppointment(newApp);

                        int newBillId = 1;
                        for (int i = 0; i < bills.size(); i++)
                        {
                            Bill* b = *(bills.getAll() + i);
                            if (b->getId() >= newBillId) newBillId = b->getId() + 1;
                        }

                        Bill* newBill = new Bill(newBillId, id, newAppId, selectedDoc->getFee(), "unpaid", today);
                        bills.add(newBill);
                        fileHandle::appBill(newBill);
                        fileHandle::changePatient(this);

                        char successMsg[100] = "Appointment booked! ID: ";
                        char idStr[10];
                        Validator::IntToStr(newAppId, idStr);
                        int len = Validator::StrLen(successMsg);
                        int idlen = Validator::StrLen(idStr);
                        for (int i = 0; i <= idlen; i++) successMsg[len + i] = idStr[i];
                        Validator::StrCopy(msgBuf, successMsg);
                        stage = 6;
                    }
                    catch (InsufficientFundsException& e) { Validator::StrCopy(msgBuf, e.what()); }
                }

                // done screen
                if (stage == 6 && btnNext.getGlobalBounds().contains(mouse))
                {
                    win.close(); return;
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Book Appointment");

        // back button
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Enter Specialization", 120, 20, WHITE);
            drawInputBox(win, inputBox, spec, true, false);
            drawBtn(win, btnNext, "Search", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 1)
        {
            drawCentered(win, "Available Doctors", 80, 20, WHITE);
            int y = 130;
            for (int i = 0; i < doctors.size(); i++)
            {
                Doctor* d = *(doctors.getAll() + i);
                if (Validator::StrEqualIgnoreCase(d->getSpecialization(), spec))
                {
                    char line[150] = "";
                    char idStr[10], feeStr[15];
                    Validator::IntToStr(d->getId(), idStr);

                    // build line manually
                    Validator::StrCopy(line, "ID: ");
                    int l = Validator::StrLen(line);
                    Validator::StrCopy(line + l, idStr);
                    l = Validator::StrLen(line);
                    Validator::StrCopy(line + l, "  Name: ");
                    l = Validator::StrLen(line);
                    Validator::StrCopy(line + l, d->getName());
                    l = Validator::StrLen(line);
                    Validator::StrCopy(line + l, "  Fee: PKR ");
                    l = Validator::StrLen(line);
                    // convert fee float to string
                    int feeInt = (int)d->getFee();
                    Validator::IntToStr(feeInt, feeStr);
                    Validator::StrCopy(line + l, feeStr);

                    drawText(win, line, 80, (float)y, 16, WHITE);
                    y += 30;
                }
            }
            drawBtn(win, btnNext, "Next", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 2)
        {
            drawCentered(win, "Enter Doctor ID", 120, 20, WHITE);
            drawInputBox(win, inputBox, docIdBuf, true, false);
            drawBtn(win, btnNext, "Select", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 3)
        {
            drawCentered(win, "Enter Date (DD-MM-YYYY)", 120, 20, WHITE);
            drawInputBox(win, inputBox, dateBuf, true, false);
            drawBtn(win, btnNext, "Next", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 4)
        {
            drawCentered(win, "Select Time Slot", 80, 20, WHITE);
            drawCentered(win, "Green = Available   Red = Taken", 110, 14, LIGHT);
            for (int i = 0; i < 8; i++)
            {
                sf::Color c = slotTaken[i] ? sf::Color(150, 0, 0) : (isHover(slotBtns[i], win) ? MED : sf::Color(0, 100, 0));
                drawBtn(win, slotBtns[i], slots[i], c);
            }
        }
        else if (stage == 5)
        {
            drawCentered(win, "Confirm Booking", 100, 22, WHITE);
            char line1[100] = "Doctor: ";
            Validator::StrCopy(line1 + 8, selectedDoc->getName());
            char line2[100] = "Date: ";
            Validator::StrCopy(line2 + 6, dateBuf);
            char line3[100] = "Time: ";
            Validator::StrCopy(line3 + 6, slotBuf);
            char line4[100] = "Fee: PKR ";
            char feeStr[15];
            Validator::IntToStr((int)selectedDoc->getFee(), feeStr);
            Validator::StrCopy(line4 + 9, feeStr);

            drawCentered(win, line1, 180, 18, WHITE);
            drawCentered(win, line2, 220, 18, WHITE);
            drawCentered(win, line3, 260, 18, WHITE);
            drawCentered(win, line4, 300, 18, WHITE);
            drawBtn(win, btnNext, "Confirm", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 6)
        {
            drawCentered(win, msgBuf, 250, 20, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        if (msgBuf[0] != '\0' && stage != 6)
            drawCentered(win, msgBuf, 540, 14, sf::Color(255, 100, 100));

        win.display();
    }
}


void Patient::dropVisit(Storage<Appointment>& appointments, Storage<Bill>& bills)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Cancel Appointment");
    win.setFramerateLimit(60);

    char appIdBuf[10] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=list, 1=input, 2=confirm, 3=done

    sf::RectangleShape inputBox(sf::Vector2f(200, 35));
    sf::RectangleShape btnNext(sf::Vector2f(150, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(300, 350);
    btnNext.setPosition(325, 480);
    btnBack.setPosition(20, 20);

    Appointment* selectedApp = nullptr;
    Bill* selectedBill = nullptr;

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
                        selectedApp = appointments.findById(appId);
                        if (!selectedApp || selectedApp->getPatientId() != id ||
                            !Validator::StrEqual(selectedApp->getStat(), "pending"))
                        {
                            Validator::StrCopy(msgBuf, "Invalid appointment ID.");
                        }
                        else
                        {
                            // find bill
                            for (int i = 0; i < bills.size(); i++)
                            {
                                Bill* b = *(bills.getAll() + i);
                                if (b->getAppointmentId() == appId)
                                {
                                    selectedBill = b; break;
                                }
                            }
                            stage = 2; msgBuf[0] = '\0';
                        }
                    }
                    else if (stage == 2)
                    {
                        float refund = selectedBill ? selectedBill->getAmount() : 0;
                        *this += refund;
                        selectedApp->setStat("cancelled");
                        if (selectedBill) selectedBill->setStatus("cancelled");

                        fileHandle::changeAppointment(selectedApp);
                        fileHandle::changePatient(this);
                        if (selectedBill) fileHandle::changeBill(selectedBill);

                        char msg[100] = "Cancelled! PKR ";
                        char refStr[15];
                        Validator::IntToStr((int)refund, refStr);
                        int l = Validator::StrLen(msg);
                        Validator::StrCopy(msg + l, refStr);
                        Validator::StrCopy(msg + Validator::StrLen(msg), " refunded.");
                        Validator::StrCopy(msgBuf, msg);
                        stage = 3;
                    }
                    else if (stage == 3) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Cancel Appointment");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Your Pending Appointments", 90, 20, WHITE);
            int y = 130;
            bool found = false;
            for (int i = 0; i < appointments.size(); i++)
            {
                Appointment* a = *(appointments.getAll() + i);
                if (a->getPatientId() == id && Validator::StrEqual(a->getStat(), "pending"))
                {
                    found = true;
                    char line[100] = "ID: ";
                    char idStr[10];
                    Validator::IntToStr(a->getId(), idStr);
                    Validator::StrCopy(line + 4, idStr);
                    Validator::StrCopy(line + Validator::StrLen(line), "  Date: ");
                    Validator::StrCopy(line + Validator::StrLen(line), a->getDate());
                    Validator::StrCopy(line + Validator::StrLen(line), "  Time: ");
                    Validator::StrCopy(line + Validator::StrLen(line), a->getTime());
                    drawText(win, line, 80, (float)y, 16, WHITE);
                    y += 30;
                }
            }
            if (!found) drawCentered(win, "No pending appointments.", 250, 18, LIGHT);
            else drawBtn(win, btnNext, "Cancel One", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 1)
        {
            drawCentered(win, "Enter Appointment ID to Cancel", 200, 20, WHITE);
            drawInputBox(win, inputBox, appIdBuf, true, false);
            drawBtn(win, btnNext, "Next", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 2)
        {
            drawCentered(win, "Confirm Cancellation?", 200, 22, WHITE);
            char line[100] = "Appointment ID: ";
            Validator::StrCopy(line + Validator::StrLen(line), appIdBuf);
            drawCentered(win, line, 260, 18, WHITE);
            float refund = selectedBill ? selectedBill->getAmount() : 0;
            char refLine[50] = "Refund: PKR ";
            char refStr[15];
            Validator::IntToStr((int)refund, refStr);
            Validator::StrCopy(refLine + Validator::StrLen(refLine), refStr);
            drawCentered(win, refLine, 300, 18, LIGHT);
            drawBtn(win, btnNext, "Confirm", isHover(btnNext, win) ? sf::Color(150, 0, 0) : RED);
        }
        else if (stage == 3)
        {
            drawCentered(win, msgBuf, 250, 20, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        if (msgBuf[0] != '\0' && stage != 3)
            drawCentered(win, msgBuf, 540, 14, sf::Color(255, 100, 100));

        win.display();
    }
}


void Patient::myVisits(Storage<Appointment>& appointments, Storage<Doctor>& doctors)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "My Appointments");
    win.setFramerateLimit(60);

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
        drawHeader(win, "My Appointments");

        // column headers
        drawText(win, "ID", 30, 85, 14, LIGHT);
        drawText(win, "Doctor", 80, 85, 14, LIGHT);
        drawText(win, "Specialization", 230, 85, 14, LIGHT);
        drawText(win, "Date", 390, 85, 14, LIGHT);
        drawText(win, "Time", 490, 85, 14, LIGHT);
        drawText(win, "Status", 570, 85, 14, LIGHT);

        sf::RectangleShape divider(sf::Vector2f(760, 1));
        divider.setFillColor(LIGHT);
        divider.setPosition(20, 105);
        win.draw(divider);

        int y = 115;
        bool found = false;
        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment* a = *(appointments.getAll() + i);
            if (a->getPatientId() == id)
            {
                found = true;
                Doctor* d = doctors.findById(a->getDoctorId());
                char idStr[10];
                Validator::IntToStr(a->getId(), idStr);

                drawText(win, idStr, 30, (float)y, 13, WHITE);
                drawText(win, d ? d->getName() : "Unknown", 80, (float)y, 13, WHITE);
                drawText(win, d ? d->getSpecialization() : "Unknown", 230, (float)y, 13, WHITE);
                drawText(win, a->getDate(), 390, (float)y, 13, WHITE);
                drawText(win, a->getTime(), 490, (float)y, 13, WHITE);

                sf::Color statusColor = Validator::StrEqual(a->getStat(), "completed") ? LIGHT :
                    Validator::StrEqual(a->getStat(), "cancelled") ? sf::Color(255, 100, 100) : WHITE;
                drawText(win, a->getStat(), 570, (float)y, 13, statusColor);
                y += 28;
            }
        }

        if (!found) drawCentered(win, "No appointments found.", 300, 18, LIGHT);

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Patient::myHistory(Storage<Prescription>& prescriptions, Storage<Doctor>& doctors)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Medical Records");
    win.setFramerateLimit(60);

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
        drawHeader(win, "My Medical Records");

        drawText(win, "Date", 30, 85, 14, LIGHT);
        drawText(win, "Doctor", 130, 85, 14, LIGHT);
        drawText(win, "Medicines", 280, 85, 14, LIGHT);
        drawText(win, "Notes", 530, 85, 14, LIGHT);

        sf::RectangleShape divider(sf::Vector2f(760, 1));
        divider.setFillColor(LIGHT);
        divider.setPosition(20, 105);
        win.draw(divider);

        int y = 115;
        bool found = false;
        for (int i = 0; i < prescriptions.size(); i++)
        {
            Prescription* p = *(prescriptions.getAll() + i);
            if (p->getPatientId() == id)
            {
                found = true;
                Doctor* d = doctors.findById(p->getDocId());
                drawText(win, p->getDate(), 30, (float)y, 12, WHITE);
                drawText(win, d ? d->getName() : "Unknown", 130, (float)y, 12, WHITE);
                drawText(win, p->getMdcn(), 280, (float)y, 12, WHITE);
                drawText(win, p->getNotes(), 530, (float)y, 12, WHITE);
                y += 30;
            }
        }

        if (!found) drawCentered(win, "No medical records found.", 300, 18, LIGHT);

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Patient::myCharges(Storage<Bill>& bills)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "My Bills");
    win.setFramerateLimit(60);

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
        drawHeader(win, "My Bills");

        drawText(win, "Bill ID", 30, 85, 14, LIGHT);
        drawText(win, "App ID", 130, 85, 14, LIGHT);
        drawText(win, "Amount", 230, 85, 14, LIGHT);
        drawText(win, "Status", 380, 85, 14, LIGHT);
        drawText(win, "Date", 530, 85, 14, LIGHT);

        sf::RectangleShape divider(sf::Vector2f(760, 1));
        divider.setFillColor(LIGHT);
        divider.setPosition(20, 105);
        win.draw(divider);

        int y = 115;
        bool found = false;
        float total = 0;

        for (int i = 0; i < bills.size(); i++)
        {
            Bill* b = *(bills.getAll() + i);
            if (b->getPatientId() == id)
            {
                found = true;
                char billIdStr[10], appIdStr[10], amtStr[15];
                Validator::IntToStr(b->getId(), billIdStr);
                Validator::IntToStr(b->getAppointmentId(), appIdStr);
                Validator::IntToStr((int)b->getAmount(), amtStr);

                drawText(win, billIdStr, 30, (float)y, 13, WHITE);
                drawText(win, appIdStr, 130, (float)y, 13, WHITE);
                drawText(win, amtStr, 230, (float)y, 13, WHITE);

                sf::Color sc = Validator::StrEqual(b->getStat(), "paid") ? LIGHT :
                    Validator::StrEqual(b->getStat(), "cancelled") ? sf::Color(255, 100, 100) : WHITE;
                drawText(win, b->getStat(), 380, (float)y, 13, sc);
                drawText(win, b->getDate(), 530, (float)y, 13, WHITE);

                if (Validator::StrEqual(b->getStat(), "unpaid")) total += b->getAmount();
                y += 28;
            }
        }

        if (!found)
            drawCentered(win, "No bills found.", 300, 18, LIGHT);
        else
        {
            char totalLine[50] = "Total Outstanding: PKR ";
            char totalStr[15];
            Validator::IntToStr((int)total, totalStr);
            Validator::StrCopy(totalLine + Validator::StrLen(totalLine), totalStr);
            drawCentered(win, totalLine, 490, 16, LIGHT);
        }

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Patient::settleCharge(Storage<Bill>& bills)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Pay Bill");
    win.setFramerateLimit(60);

    char billIdBuf[10] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=list, 1=input, 2=confirm, 3=done

    sf::RectangleShape inputBox(sf::Vector2f(200, 35));
    sf::RectangleShape btnNext(sf::Vector2f(150, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(300, 350);
    btnNext.setPosition(325, 480);
    btnBack.setPosition(20, 20);

    Bill* selectedBill = nullptr;

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered && stage == 1)
                handleTextInput(event, billIdBuf, 10, true);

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
                        int billId = Validator::StrToInt(billIdBuf);
                        selectedBill = bills.findById(billId);
                        if (!selectedBill || selectedBill->getPatientId() != id ||
                            !Validator::StrEqual(selectedBill->getStat(), "unpaid"))
                            Validator::StrCopy(msgBuf, "Invalid Bill ID.");
                        else { stage = 2; msgBuf[0] = '\0'; }
                    }
                    else if (stage == 2)
                    {
                        try
                        {
                            if (balance < selectedBill->getAmount())
                                throw InsufficientFundsException("Insufficient funds.");

                            *this -= selectedBill->getAmount();
                            selectedBill->setStatus("paid");
                            fileHandle::changePatient(this);
                            fileHandle::changeBill(selectedBill);

                            char msg[100] = "Bill paid! Remaining balance: PKR ";
                            char balStr[15];
                            Validator::IntToStr((int)balance, balStr);
                            Validator::StrCopy(msg + Validator::StrLen(msg), balStr);
                            Validator::StrCopy(msgBuf, msg);
                            stage = 3;
                        }
                        catch (InsufficientFundsException& e)
                        {
                            Validator::StrCopy(msgBuf, e.what());
                        }
                    }
                    else if (stage == 3) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Pay Bill");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Your Unpaid Bills", 90, 20, WHITE);
            int y = 130;
            bool found = false;
            for (int i = 0; i < bills.size(); i++)
            {
                Bill* b = *(bills.getAll() + i);
                if (b->getPatientId() == id && Validator::StrEqual(b->getStat(), "unpaid"))
                {
                    found = true;
                    char line[100] = "Bill ID: ";
                    char idStr[10], amtStr[15];
                    Validator::IntToStr(b->getId(), idStr);
                    Validator::IntToStr((int)b->getAmount(), amtStr);
                    Validator::StrCopy(line + Validator::StrLen(line), idStr);
                    Validator::StrCopy(line + Validator::StrLen(line), "   Amount: PKR ");
                    Validator::StrCopy(line + Validator::StrLen(line), amtStr);
                    Validator::StrCopy(line + Validator::StrLen(line), "   Date: ");
                    Validator::StrCopy(line + Validator::StrLen(line), b->getDate());
                    drawText(win, line, 80, (float)y, 15, WHITE);
                    y += 30;
                }
            }
            if (!found) drawCentered(win, "No unpaid bills.", 300, 18, LIGHT);
            else drawBtn(win, btnNext, "Pay", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 1)
        {
            drawCentered(win, "Enter Bill ID to Pay", 200, 20, WHITE);
            drawInputBox(win, inputBox, billIdBuf, true, false);
            drawBtn(win, btnNext, "Next", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 2 && selectedBill)
        {
            drawCentered(win, "Confirm Payment?", 200, 22, WHITE);
            char amtLine[50] = "Amount: PKR ";
            char amtStr[15];
            Validator::IntToStr((int)selectedBill->getAmount(), amtStr);
            Validator::StrCopy(amtLine + Validator::StrLen(amtLine), amtStr);
            drawCentered(win, amtLine, 270, 18, WHITE);
            char balLine[50] = "Your Balance: PKR ";
            char balStr[15];
            Validator::IntToStr((int)balance, balStr);
            Validator::StrCopy(balLine + Validator::StrLen(balLine), balStr);
            drawCentered(win, balLine, 310, 18, LIGHT);
            drawBtn(win, btnNext, "Pay Now", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }
        else if (stage == 3)
        {
            drawCentered(win, msgBuf, 280, 18, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        if (msgBuf[0] != '\0' && stage != 3)
            drawCentered(win, msgBuf, 540, 14, sf::Color(255, 100, 100));

        win.display();
    }
}


void Patient::addFunds()
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Top Up Balance");
    win.setFramerateLimit(60);

    char amountBuf[15] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=input, 1=done

    sf::RectangleShape inputBox(sf::Vector2f(250, 35));
    sf::RectangleShape btnAdd(sf::Vector2f(150, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(275, 300);
    btnAdd.setPosition(325, 420);
    btnBack.setPosition(20, 20);

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered && stage == 0)
                handleTextInput(event, amountBuf, 15, true);

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                if (btnBack.getGlobalBounds().contains(mouse)) { win.close(); return; }

                if (btnAdd.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0)
                    {
                        float amount = Validator::StrToFloat(amountBuf);
                        if (!Validator::isPositiveNum(amount))
                        {
                            Validator::StrCopy(msgBuf, "Invalid amount. Must be greater than 0.");
                        }
                        else
                        {
                            *this += amount;
                            fileHandle::changePatient(this);
                            char msg[100] = "Balance updated! New balance: PKR ";
                            char balStr[15];
                            Validator::IntToStr((int)balance, balStr);
                            Validator::StrCopy(msg + Validator::StrLen(msg), balStr);
                            Validator::StrCopy(msgBuf, msg);
                            stage = 1;
                        }
                    }
                    else if (stage == 1) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Top Up Balance");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            char balLine[50] = "Current Balance: PKR ";
            char balStr[15];
            Validator::IntToStr((int)balance, balStr);
            Validator::StrCopy(balLine + Validator::StrLen(balLine), balStr);
            drawCentered(win, balLine, 150, 20, LIGHT);
            drawCentered(win, "Enter Amount to Add (PKR):", 240, 18, WHITE);
            drawInputBox(win, inputBox, amountBuf, true, false);
            drawBtn(win, btnAdd, "Add Funds", isHover(btnAdd, win) ? MED : sf::Color(0, 80, 0));

            if (msgBuf[0] != '\0')
                drawCentered(win, msgBuf, 490, 14, sf::Color(255, 100, 100));
        }
        else if (stage == 1)
        {
            drawCentered(win, msgBuf, 270, 20, LIGHT);
            drawBtn(win, btnAdd, "OK", isHover(btnAdd, win) ? MED : sf::Color(0, 80, 0));
        }

        win.display();
    }
}
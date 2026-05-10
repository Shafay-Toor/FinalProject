#include "admin.h"
#include "storage.h"
#include "doctor.h"
#include "patient.h"
#include "appointment.h"
#include "bill.h"
#include "filehandle.h"
#include "prescription.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;

static sf::Font adminFont;
static bool adminFontLoaded = false;

static void loadFont()
{
    if (!adminFontLoaded)
    {
        adminFont.loadFromFile("arial.ttf");
        adminFontLoaded = true;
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
    t.setFont(adminFont);
    t.setString(str);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setPosition(x, y);
    win.draw(t);
}

static void drawCentered(sf::RenderWindow& win, const char* str, float y, int size, sf::Color color)
{
    sf::Text t;
    t.setFont(adminFont);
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
    t.setFont(adminFont);
    t.setString(label);
    t.setCharacterSize(16);
    t.setFillColor(WHITE);
    sf::FloatRect tb = t.getLocalBounds();
    sf::FloatRect bb = btn.getGlobalBounds();
    t.setPosition(bb.left + (bb.width - tb.width) / 2 - tb.left,
        bb.top + (bb.height - tb.height) / 2 - tb.top);
    win.draw(t);
}

static void drawInputBox(sf::RenderWindow& win, sf::RectangleShape& box, const char* content, bool active, bool isPass = false)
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
    t.setFont(adminFont);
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
    drawCentered(win, "MediCore Hospital — Admin Panel", 5, 22, WHITE);
    drawCentered(win, title, 35, 16, LIGHT);
}

static void drawDivider(sf::RenderWindow& win, float y)
{
    sf::RectangleShape div(sf::Vector2f(760, 1));
    div.setFillColor(LIGHT);
    div.setPosition(20, y);
    win.draw(div);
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
        if (numbersOnly && (c < '0' || c > '9') && c != '.') return;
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


Admin::Admin(int id, const char* n, const char* p, const char* c) : person(id, n, p, c) {}
Admin::~Admin() {}
void Admin::login() {}


void Admin::displayMenu()
{
    cout << "Admin Panel - MediCore\n";
    cout << "1. Add Doctor\n2. Remove Doctor\n3. View All Patients\n";
    cout << "4. View All Doctors\n5. View All Appointments\n6. View Unpaid Bills\n";
    cout << "7. Discharge Patient\n8. View Security Log\n9. Generate Daily Report\n10. Logout\n";
}


void Admin::hireDoc(Storage<Doctor>& doctors)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Add Doctor");
    win.setFramerateLimit(60);

    char name[50] = "";
    char spec[50] = "";
    char contact[12] = "";
    char pass[30] = "";
    char feeBuf[15] = "";
    char msgBuf[200] = "";

    int activeField = 0;
    int stage = 0; // 0=form, 1=done

    sf::RectangleShape fields[5];
    float fieldY[5] = { 160, 230, 300, 370, 440 };
    for (int i = 0; i < 5; i++)
    {
        fields[i].setSize(sf::Vector2f(340, 32));
        fields[i].setPosition(350, fieldY[i]);
    }

    sf::RectangleShape btnSave(sf::Vector2f(150, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));
    btnSave.setPosition(325, 510);
    btnBack.setPosition(20, 20);

    const char* fieldLabels[5] = { "Name:", "Specialization:", "Contact (11 digits):", "Password (min 6):", "Fee (PKR):" };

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

                if (btnBack.getGlobalBounds().contains(mouse)) { win.close(); return; }

                // click to focus field
                for (int i = 0; i < 5; i++)
                    if (fields[i].getGlobalBounds().contains(mouse)) activeField = i;

                if (btnSave.getGlobalBounds().contains(mouse) && stage == 0)
                {
                    // validate
                    if (Validator::StrLen(name) == 0)
                    {
                        Validator::StrCopy(msgBuf, "Name cannot be empty.");
                    }
                    else if (Validator::StrLen(spec) == 0)
                    {
                        Validator::StrCopy(msgBuf, "Specialization cannot be empty.");
                    }
                    else if (!Validator::isValidContact(contact))
                    {
                        Validator::StrCopy(msgBuf, "Contact must be exactly 11 digits.");
                    }
                    else if (!Validator::isValidPass(pass))
                    {
                        Validator::StrCopy(msgBuf, "Password must be at least 6 characters.");
                    }
                    else
                    {
                        float fee = Validator::StrToFloat(feeBuf);
                        if (!Validator::isPositiveNum(fee))
                        {
                            Validator::StrCopy(msgBuf, "Fee must be a positive number.");
                        }
                        else
                        {
                            int newId = 1;
                            for (int i = 0; i < doctors.size(); i++)
                            {
                                Doctor* d = *(doctors.getAll() + i);
                                if (d->getId() >= newId) newId = d->getId() + 1;
                            }
                            Doctor* newDoc = new Doctor(newId, name, pass, contact, spec, fee);
                            doctors.add(newDoc);
                            fileHandle::appDoctor(newDoc);

                            char msg[80] = "Doctor added! ID: ";
                            char idStr[10];
                            Validator::IntToStr(newId, idStr);
                            Validator::StrCopy(msg + Validator::StrLen(msg), idStr);
                            Validator::StrCopy(msgBuf, msg);
                            stage = 1;
                        }
                    }
                }
                else if (btnSave.getGlobalBounds().contains(mouse) && stage == 1)
                {
                    win.close(); return;
                }
            }

            if (event.type == sf::Event::TextEntered && stage == 0)
            {
                if (activeField == 0) handleTextInput(event, name, 50);
                else if (activeField == 1) handleTextInput(event, spec, 50);
                else if (activeField == 2) handleTextInput(event, contact, 12, true);
                else if (activeField == 3) handleTextInput(event, pass, 30);
                else if (activeField == 4) handleTextInput(event, feeBuf, 15, true);
            }
        }

        win.clear(BG);
        drawHeader(win, "Add Doctor");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            char* bufs[5] = { name, spec, contact, pass, feeBuf };
            bool isPassField[5] = { false, false, false, true, false };
            for (int i = 0; i < 5; i++)
            {
                drawText(win, fieldLabels[i], 120, fieldY[i] + 7, 15, WHITE);
                drawInputBox(win, fields[i], bufs[i], activeField == i, isPassField[i]);
            }
            drawBtn(win, btnSave, "Add Doctor", isHover(btnSave, win) ? MED : sf::Color(0, 80, 0));

            if (msgBuf[0] != '\0')
                drawCentered(win, msgBuf, 560, 13, sf::Color(255, 100, 100));
        }
        else
        {
            drawCentered(win, msgBuf, 270, 20, LIGHT);
            drawBtn(win, btnSave, "OK", isHover(btnSave, win) ? MED : sf::Color(0, 80, 0));
        }

        win.display();
    }
}


void Admin::fireDoc(Storage<Doctor>& doctors, Storage<Appointment>& appointments)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Remove Doctor");
    win.setFramerateLimit(60);

    char docIdBuf[10] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=list, 1=input, 2=done

    sf::RectangleShape inputBox(sf::Vector2f(200, 35));
    sf::RectangleShape btnNext(sf::Vector2f(160, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(300, 400);
    btnNext.setPosition(320, 460);
    btnBack.setPosition(20, 20);

    while (win.isOpen())
    {
        sf::Event event;
        while (win.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) { win.close(); return; }

            if (event.type == sf::Event::TextEntered && stage == 1)
                handleTextInput(event, docIdBuf, 10, true);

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
                        int docId = Validator::StrToInt(docIdBuf);
                        bool hasPending = false;
                        for (int i = 0; i < appointments.size(); i++)
                        {
                            Appointment* a = *(appointments.getAll() + i);
                            if (a->getDoctorId() == docId &&
                                Validator::StrEqual(a->getStat(), "pending"))
                            {
                                hasPending = true; break;
                            }
                        }

                        if (hasPending)
                            Validator::StrCopy(msgBuf, "Cannot remove doctor with pending appointments.");
                        else
                        {
                            doctors.remove(docId);
                            fileHandle::deleteDoctor(docId);
                            Validator::StrCopy(msgBuf, "Doctor removed successfully.");
                            stage = 2;
                        }
                    }
                    else if (stage == 2) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Remove Doctor");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "All Doctors", 80, 20, WHITE);
            drawText(win, "ID", 30, 110, 13, LIGHT);
            drawText(win, "Name", 90, 110, 13, LIGHT);
            drawText(win, "Specialization", 280, 110, 13, LIGHT);
            drawText(win, "Fee", 550, 110, 13, LIGHT);
            drawDivider(win, 130);

            int y = 138;
            for (int i = 0; i < doctors.size(); i++)
            {
                Doctor* d = *(doctors.getAll() + i);
                char idStr[10], feeStr[15];
                Validator::IntToStr(d->getId(), idStr);
                Validator::IntToStr((int)d->getFee(), feeStr);

                drawText(win, idStr, 30, (float)y, 13, WHITE);
                drawText(win, d->getName(), 90, (float)y, 13, WHITE);
                drawText(win, d->getSpecialization(), 280, (float)y, 13, WHITE);
                drawText(win, feeStr, 550, (float)y, 13, WHITE);
                y += 26;
            }
            drawBtn(win, btnNext, "Remove One", isHover(btnNext, win) ? sf::Color(150, 0, 0) : RED);
        }
        else if (stage == 1)
        {
            drawCentered(win, "Enter Doctor ID to Remove", 200, 18, WHITE);
            drawInputBox(win, inputBox, docIdBuf, true);
            drawBtn(win, btnNext, "Remove", isHover(btnNext, win) ? sf::Color(150, 0, 0) : RED);
            if (msgBuf[0] != '\0')
                drawCentered(win, msgBuf, 530, 13, sf::Color(255, 100, 100));
        }
        else if (stage == 2)
        {
            drawCentered(win, msgBuf, 270, 20, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        win.display();
    }
}


void Admin::allPatients(Storage<Patient>& patients, Storage<Bill>& bills)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(900, 600), "All Patients");
    win.setFramerateLimit(60);

    sf::RectangleShape btnClose(sf::Vector2f(150, 40));
    btnClose.setPosition(375, 540);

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

        sf::RectangleShape header(sf::Vector2f(900, 70));
        header.setFillColor(DARK);
        win.draw(header);

        sf::Text title;
        title.setFont(adminFont);
        title.setString("MediCore Hospital — Admin Panel");
        title.setCharacterSize(22);
        title.setFillColor(WHITE);
        sf::FloatRect r = title.getLocalBounds();
        title.setPosition((900 - r.width) / 2 - r.left, 5);
        win.draw(title);

        sf::Text sub;
        sub.setFont(adminFont);
        sub.setString("All Patients");
        sub.setCharacterSize(16);
        sub.setFillColor(LIGHT);
        r = sub.getLocalBounds();
        sub.setPosition((900 - r.width) / 2 - r.left, 35);
        win.draw(sub);

        // headers
        drawText(win, "ID", 20, 85, 13, LIGHT);
        drawText(win, "Name", 70, 85, 13, LIGHT);
        drawText(win, "Age", 230, 85, 13, LIGHT);
        drawText(win, "Gender", 280, 85, 13, LIGHT);
        drawText(win, "Contact", 340, 85, 13, LIGHT);
        drawText(win, "Balance", 470, 85, 13, LIGHT);
        drawText(win, "Unpaid", 620, 85, 13, LIGHT);

        sf::RectangleShape div(sf::Vector2f(860, 1));
        div.setFillColor(LIGHT);
        div.setPosition(20, 103);
        win.draw(div);

        int y = 110;
        for (int i = 0; i < patients.size(); i++)
        {
            Patient* p = *(patients.getAll() + i);
            int unpaid = 0;
            for (int j = 0; j < bills.size(); j++)
            {
                Bill* b = *(bills.getAll() + j);
                if (b->getPatientId() == p->getId() && Validator::StrEqual(b->getStat(), "unpaid"))
                    unpaid++;
            }

            char idStr[10], ageStr[10], balStr[15], unpaidStr[10];
            Validator::IntToStr(p->getId(), idStr);
            Validator::IntToStr(p->getAge(), ageStr);
            Validator::IntToStr((int)p->getBalance(), balStr);
            Validator::IntToStr(unpaid, unpaidStr);

            drawText(win, idStr, 20, (float)y, 12, WHITE);
            drawText(win, p->getName(), 70, (float)y, 12, WHITE);
            drawText(win, ageStr, 230, (float)y, 12, WHITE);
            drawText(win, p->getGender(), 280, (float)y, 12, WHITE);
            drawText(win, p->getContact(), 340, (float)y, 12, WHITE);
            drawText(win, balStr, 470, (float)y, 12, WHITE);
            sf::Color uc = unpaid > 0 ? sf::Color(255, 100, 100) : LIGHT;
            drawText(win, unpaidStr, 620, (float)y, 12, uc);
            y += 25;
        }

        if (patients.size() == 0)
        {
            sf::Text none;
            none.setFont(adminFont);
            none.setString("No patients found.");
            none.setCharacterSize(18);
            none.setFillColor(LIGHT);
            r = none.getLocalBounds();
            none.setPosition((900 - r.width) / 2 - r.left, 300);
            win.draw(none);
        }

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Admin::allDoc(Storage<Doctor>& doctors)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "All Doctors");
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
        drawHeader(win, "All Doctors");

        drawText(win, "ID", 30, 85, 13, LIGHT);
        drawText(win, "Name", 80, 85, 13, LIGHT);
        drawText(win, "Specialization", 260, 85, 13, LIGHT);
        drawText(win, "Contact", 430, 85, 13, LIGHT);
        drawText(win, "Fee (PKR)", 570, 85, 13, LIGHT);
        drawDivider(win, 105);

        int y = 113;
        for (int i = 0; i < doctors.size(); i++)
        {
            Doctor* d = *(doctors.getAll() + i);
            char idStr[10], feeStr[15];
            Validator::IntToStr(d->getId(), idStr);
            Validator::IntToStr((int)d->getFee(), feeStr);

            drawText(win, idStr, 30, (float)y, 13, WHITE);
            drawText(win, d->getName(), 80, (float)y, 13, WHITE);
            drawText(win, d->getSpecialization(), 260, (float)y, 13, WHITE);
            drawText(win, d->getContact(), 430, (float)y, 13, WHITE);
            drawText(win, feeStr, 570, (float)y, 13, WHITE);
            y += 26;
        }

        if (doctors.size() == 0)
            drawCentered(win, "No doctors found.", 300, 18, LIGHT);

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Admin::allVisits(Storage<Appointment>& appointments, Storage<Patient>& patients, Storage<Doctor>& doctors)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(900, 600), "All Appointments");
    win.setFramerateLimit(60);

    sf::RectangleShape btnClose(sf::Vector2f(150, 40));
    btnClose.setPosition(375, 540);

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

        sf::RectangleShape header(sf::Vector2f(900, 70));
        header.setFillColor(DARK);
        win.draw(header);
        sf::Text title; title.setFont(adminFont); title.setString("MediCore Hospital — Admin Panel");
        title.setCharacterSize(22); title.setFillColor(WHITE);
        sf::FloatRect r = title.getLocalBounds();
        title.setPosition((900 - r.width) / 2 - r.left, 5); win.draw(title);
        sf::Text sub; sub.setFont(adminFont); sub.setString("All Appointments");
        sub.setCharacterSize(16); sub.setFillColor(LIGHT);
        r = sub.getLocalBounds(); sub.setPosition((900 - r.width) / 2 - r.left, 35); win.draw(sub);

        drawText(win, "ID", 20, 85, 13, LIGHT);
        drawText(win, "Patient", 60, 85, 13, LIGHT);
        drawText(win, "Doctor", 220, 85, 13, LIGHT);
        drawText(win, "Date", 380, 85, 13, LIGHT);
        drawText(win, "Time", 490, 85, 13, LIGHT);
        drawText(win, "Status", 570, 85, 13, LIGHT);

        sf::RectangleShape div(sf::Vector2f(860, 1));
        div.setFillColor(LIGHT); div.setPosition(20, 103); win.draw(div);

        int y = 110;
        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment* a = *(appointments.getAll() + i);
            Patient* p = patients.findById(a->getPatientId());
            Doctor* d = doctors.findById(a->getDoctorId());

            char idStr[10];
            Validator::IntToStr(a->getId(), idStr);

            drawText(win, idStr, 20, (float)y, 12, WHITE);
            drawText(win, p ? p->getName() : "Unknown", 60, (float)y, 12, WHITE);
            drawText(win, d ? d->getName() : "Unknown", 220, (float)y, 12, WHITE);
            drawText(win, a->getDate(), 380, (float)y, 12, WHITE);
            drawText(win, a->getTime(), 490, (float)y, 12, WHITE);

            sf::Color sc = Validator::StrEqual(a->getStat(), "completed") ? LIGHT :
                Validator::StrEqual(a->getStat(), "cancelled") ? sf::Color(255, 100, 100) :
                Validator::StrEqual(a->getStat(), "noshow") ? sf::Color(255, 165, 0) : WHITE;
            drawText(win, a->getStat(), 570, (float)y, 12, sc);
            y += 25;
        }

        if (appointments.size() == 0)
        {
            sf::Text none; none.setFont(adminFont); none.setString("No appointments found.");
            none.setCharacterSize(18); none.setFillColor(LIGHT);
            r = none.getLocalBounds(); none.setPosition((900 - r.width) / 2 - r.left, 300); win.draw(none);
        }

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Admin::pendingCharges(Storage<Bill>& bills, Storage<Patient>& patients)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Unpaid Bills");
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
        drawHeader(win, "Unpaid Bills");

        drawText(win, "Bill ID", 30, 85, 13, LIGHT);
        drawText(win, "Patient", 120, 85, 13, LIGHT);
        drawText(win, "Amount", 310, 85, 13, LIGHT);
        drawText(win, "Date", 430, 85, 13, LIGHT);
        drawDivider(win, 105);

        int y = 113;
        bool found = false;

        for (int i = 0; i < bills.size(); i++)
        {
            Bill* b = *(bills.getAll() + i);
            if (!Validator::StrEqual(b->getStat(), "unpaid")) continue;

            found = true;
            Patient* p = patients.findById(b->getPatientId());

            char idStr[10], amtStr[15];
            Validator::IntToStr(b->getId(), idStr);
            Validator::IntToStr((int)b->getAmount(), amtStr);

            char bDay[3] = { b->getDate()[0], b->getDate()[1], '\0' };
            char bMon[3] = { b->getDate()[3], b->getDate()[4], '\0' };
            char bYr[5] = { b->getDate()[6], b->getDate()[7], b->getDate()[8], b->getDate()[9], '\0' };
            char tDay[3] = { today[0], today[1], '\0' };
            char tMon[3] = { today[3], today[4], '\0' };
            char tYr[5] = { today[6], today[7], today[8], today[9], '\0' };

            int daysDiff = (Validator::StrToInt(tYr) - Validator::StrToInt(bYr)) * 365 +
                (Validator::StrToInt(tMon) - Validator::StrToInt(bMon)) * 30 +
                (Validator::StrToInt(tDay) - Validator::StrToInt(bDay));

            char dateCol[30] = "";
            Validator::StrCopy(dateCol, b->getDate());
            if (daysDiff > 7)
                Validator::StrCopy(dateCol + Validator::StrLen(dateCol), " [OVERDUE]");

            drawText(win, idStr, 30, (float)y, 13, WHITE);
            drawText(win, p ? p->getName() : "Unknown", 120, (float)y, 13, WHITE);
            drawText(win, amtStr, 310, (float)y, 13, WHITE);
            drawText(win, dateCol, 430, (float)y, 13,
                daysDiff > 7 ? sf::Color(255, 100, 100) : WHITE);
            y += 26;
        }

        if (!found)
            drawCentered(win, "No unpaid bills.", 300, 18, LIGHT);

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Admin::removePatient(Storage<Patient>& patients, Storage<Appointment>& appointments,
    Storage<Bill>& bills, Storage<Prescription>& prescriptions)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Discharge Patient");
    win.setFramerateLimit(60);

    char patIdBuf[10] = "";
    char msgBuf[200] = "";
    int stage = 0; // 0=input, 1=confirm, 2=done

    sf::RectangleShape inputBox(sf::Vector2f(200, 35));
    sf::RectangleShape btnNext(sf::Vector2f(160, 40));
    sf::RectangleShape btnBack(sf::Vector2f(100, 35));

    inputBox.setPosition(300, 280);
    btnNext.setPosition(320, 360);
    btnBack.setPosition(20, 20);

    Patient* selectedPat = nullptr;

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

                if (btnNext.getGlobalBounds().contains(mouse))
                {
                    if (stage == 0)
                    {
                        int patId = Validator::StrToInt(patIdBuf);
                        selectedPat = patients.findById(patId);

                        if (!selectedPat)
                        {
                            Validator::StrCopy(msgBuf, "Patient not found.");
                        }
                        else
                        {
                            bool hasUnpaid = false;
                            for (int i = 0; i < bills.size(); i++)
                            {
                                Bill* b = *(bills.getAll() + i);
                                if (b->getPatientId() == patId && Validator::StrEqual(b->getStat(), "unpaid"))
                                {
                                    hasUnpaid = true; break;
                                }
                            }
                            if (hasUnpaid)
                            {
                                Validator::StrCopy(msgBuf, "Cannot discharge: patient has unpaid bills.");
                            }
                            else
                            {
                                bool hasPending = false;
                                for (int i = 0; i < appointments.size(); i++)
                                {
                                    Appointment* a = *(appointments.getAll() + i);
                                    if (a->getPatientId() == patId && Validator::StrEqual(a->getStat(), "pending"))
                                    {
                                        hasPending = true; break;
                                    }
                                }
                                if (hasPending)
                                {
                                    Validator::StrCopy(msgBuf, "Cannot discharge: patient has pending appointments.");
                                }
                                else
                                {
                                    stage = 1; msgBuf[0] = '\0';
                                }
                            }
                        }
                    }
                    else if (stage == 1)
                    {
                        int patId = Validator::StrToInt(patIdBuf);
                        fileHandle::dischargePatient(patId);
                        patients.remove(patId);
                        Validator::StrCopy(msgBuf, "Patient discharged and archived successfully.");
                        stage = 2;
                    }
                    else if (stage == 2) { win.close(); return; }
                }
            }
        }

        win.clear(BG);
        drawHeader(win, "Discharge Patient");
        drawBtn(win, btnBack, "Back", isHover(btnBack, win) ? sf::Color(80, 80, 80) : sf::Color(50, 50, 50));

        if (stage == 0)
        {
            drawCentered(win, "Enter Patient ID to Discharge", 130, 20, WHITE);
            drawInputBox(win, inputBox, patIdBuf, true);
            drawBtn(win, btnNext, "Check", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
            if (msgBuf[0] != '\0')
                drawCentered(win, msgBuf, 440, 13, sf::Color(255, 100, 100));
        }
        else if (stage == 1 && selectedPat)
        {
            drawCentered(win, "Confirm Discharge?", 150, 22, WHITE);
            char line[80] = "Patient: ";
            Validator::StrCopy(line + Validator::StrLen(line), selectedPat->getName());
            drawCentered(win, line, 210, 18, WHITE);
            drawCentered(win, "This will archive all records.", 255, 15, LIGHT);
            drawBtn(win, btnNext, "Discharge", isHover(btnNext, win) ? sf::Color(150, 0, 0) : RED);
        }
        else if (stage == 2)
        {
            drawCentered(win, msgBuf, 270, 18, LIGHT);
            drawBtn(win, btnNext, "OK", isHover(btnNext, win) ? MED : sf::Color(0, 80, 0));
        }

        win.display();
    }
}


void Admin::securityEvents()
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 600), "Security Log");
    win.setFramerateLimit(60);

    // read log into lines array
    char lines[50][200];
    int lineCount = 0;

    ifstream file("security_log.txt");
    if (file.is_open())
    {
        char buf[200];
        while (file.getline(buf, 200) && lineCount < 50)
        {
            if (buf[0] != '\0')
            {
                Validator::StrCopy(lines[lineCount], buf);
                lineCount++;
            }
        }
        file.close();
    }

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
        drawHeader(win, "Security Log");
        drawDivider(win, 80);

        if (lineCount == 0)
        {
            drawCentered(win, "No security events logged.", 300, 18, LIGHT);
        }
        else
        {
            int y = 90;
            for (int i = 0; i < lineCount && y < 510; i++)
            {
                sf::Color c = WHITE;
                // highlight LOCKED events in red
                for (int j = 0; lines[i][j] != '\0'; j++)
                {
                    if (lines[i][j] == 'L' && lines[i][j + 1] == 'O' && lines[i][j + 2] == 'C')
                    {
                        c = sf::Color(255, 100, 100); break;
                    }
                    if (lines[i][j] == 'F' && lines[i][j + 1] == 'A' && lines[i][j + 2] == 'I')
                    {
                        c = sf::Color(255, 165, 0); break;
                    }
                }
                drawText(win, lines[i], 25, (float)y, 13, c);
                y += 22;
            }
        }

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}


void Admin::dailySummary(Storage<Appointment>& appointments, Storage<Bill>& bills,
    Storage<Patient>& patients, Storage<Doctor>& doctors)
{
    loadFont();
    sf::RenderWindow win(sf::VideoMode(800, 650), "Daily Report");
    win.setFramerateLimit(60);

    char today[12];
    getTodayStr(today);

    int total = 0, pending = 0, completed = 0, noshow = 0, cancelled = 0;
    float revenue = 0;

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = *(appointments.getAll() + i);
        if (Validator::StrEqual(a->getDate(), today))
        {
            total++;
            if (Validator::StrEqual(a->getStat(), "pending"))   pending++;
            else if (Validator::StrEqual(a->getStat(), "completed")) completed++;
            else if (Validator::StrEqual(a->getStat(), "noshow"))    noshow++;
            else if (Validator::StrEqual(a->getStat(), "cancelled")) cancelled++;
        }
    }

    for (int i = 0; i < bills.size(); i++)
    {
        Bill* b = *(bills.getAll() + i);
        if (Validator::StrEqual(b->getStat(), "paid") && Validator::StrEqual(b->getDate(), today))
            revenue += b->getAmount();
    }

    sf::RectangleShape btnClose(sf::Vector2f(150, 40));
    btnClose.setPosition(325, 590);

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
        drawHeader(win, "Daily Report");

        // date line
        char dateTitle[40] = "Report for: ";
        Validator::StrCopy(dateTitle + Validator::StrLen(dateTitle), today);
        drawCentered(win, dateTitle, 78, 16, LIGHT);
        drawDivider(win, 100);

        // appointments summary
        drawText(win, "Appointments Today:", 30, 110, 15, WHITE);
        char apptLine[120] = "";
        char totalStr[10], pendStr[10], compStr[10], noshStr[10], canStr[10];
        Validator::IntToStr(total, totalStr);
        Validator::IntToStr(pending, pendStr);
        Validator::IntToStr(completed, compStr);
        Validator::IntToStr(noshow, noshStr);
        Validator::IntToStr(cancelled, canStr);
        Validator::StrCopy(apptLine, "Total: "); Validator::StrCopy(apptLine + Validator::StrLen(apptLine), totalStr);
        Validator::StrCopy(apptLine + Validator::StrLen(apptLine), "   Pending: "); Validator::StrCopy(apptLine + Validator::StrLen(apptLine), pendStr);
        Validator::StrCopy(apptLine + Validator::StrLen(apptLine), "   Completed: "); Validator::StrCopy(apptLine + Validator::StrLen(apptLine), compStr);
        Validator::StrCopy(apptLine + Validator::StrLen(apptLine), "   No-show: "); Validator::StrCopy(apptLine + Validator::StrLen(apptLine), noshStr);
        Validator::StrCopy(apptLine + Validator::StrLen(apptLine), "   Cancelled: "); Validator::StrCopy(apptLine + Validator::StrLen(apptLine), canStr);
        drawText(win, apptLine, 30, 135, 13, LIGHT);

        // revenue
        char revLine[50] = "Revenue Collected (PKR): ";
        char revStr[15];
        Validator::IntToStr((int)revenue, revStr);
        Validator::StrCopy(revLine + Validator::StrLen(revLine), revStr);
        drawText(win, revLine, 30, 165, 15, WHITE);
        drawDivider(win, 190);

        // outstanding patients
        drawText(win, "Patients with Outstanding Bills:", 30, 198, 15, WHITE);
        int y = 222;
        bool foundOwed = false;
        for (int i = 0; i < patients.size(); i++)
        {
            Patient* p = *(patients.getAll() + i);
            float owed = 0;
            for (int j = 0; j < bills.size(); j++)
            {
                Bill* b = *(bills.getAll() + j);
                if (b->getPatientId() == p->getId() && Validator::StrEqual(b->getStat(), "unpaid"))
                    owed += b->getAmount();
            }
            if (owed > 0)
            {
                foundOwed = true;
                char owedLine[80] = "";
                Validator::StrCopy(owedLine, p->getName());
                Validator::StrCopy(owedLine + Validator::StrLen(owedLine), " — PKR ");
                char owedStr[15]; Validator::IntToStr((int)owed, owedStr);
                Validator::StrCopy(owedLine + Validator::StrLen(owedLine), owedStr);
                drawText(win, owedLine, 40, (float)y, 13, sf::Color(255, 100, 100));
                y += 22;
            }
        }
        if (!foundOwed) drawText(win, "None", 40, (float)y, 13, LIGHT);
        y += 10;
        drawDivider(win, (float)y);
        y += 8;

        // doctor summary
        drawText(win, "Doctor-wise Summary:", 30, (float)y, 15, WHITE);
        y += 24;
        drawText(win, "Doctor", 40, (float)y, 13, LIGHT);
        drawText(win, "Completed", 280, (float)y, 13, LIGHT);
        drawText(win, "Pending", 420, (float)y, 13, LIGHT);
        drawText(win, "No-show", 540, (float)y, 13, LIGHT);
        y += 20;

        for (int i = 0; i < doctors.size(); i++)
        {
            Doctor* d = *(doctors.getAll() + i);
            int dc = 0, dp = 0, dn = 0;
            for (int j = 0; j < appointments.size(); j++)
            {
                Appointment* a = *(appointments.getAll() + j);
                if (a->getDoctorId() == d->getId() && Validator::StrEqual(a->getDate(), today))
                {
                    if (Validator::StrEqual(a->getStat(), "completed")) dc++;
                    else if (Validator::StrEqual(a->getStat(), "pending"))   dp++;
                    else if (Validator::StrEqual(a->getStat(), "noshow"))    dn++;
                }
            }
            char dcS[5], dpS[5], dnS[5];
            Validator::IntToStr(dc, dcS);
            Validator::IntToStr(dp, dpS);
            Validator::IntToStr(dn, dnS);

            drawText(win, d->getName(), 40, (float)y, 13, WHITE);
            drawText(win, dcS, 280, (float)y, 13, WHITE);
            drawText(win, dpS, 420, (float)y, 13, WHITE);
            drawText(win, dnS, 540, (float)y, 13, WHITE);
            y += 22;
        }

        drawBtn(win, btnClose, "Close", isHover(btnClose, win) ? MED : sf::Color(0, 80, 0));
        win.display();
    }
}

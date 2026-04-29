// ============================================================
// College Event Management System
// OOP Mini Project - C++
// Concepts: Classes, Inheritance, Polymorphism, Exception
//           Handling, Templates, STL, File Handling
// ============================================================

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <iomanip>
#include <sstream>

using namespace std;

// ============================================================
//  CUSTOM EXCEPTION CLASSES
// ============================================================

class DuplicateRegistrationException : public exception {
    string message;
public:
    DuplicateRegistrationException(const string& sid, const string& eid) {
        message = "Student " + sid + " is already registered for event " + eid + "!";
    }
    const char* what() const noexcept override { return message.c_str(); }
};

class EventNotFoundException : public exception {
    string message;
public:
    EventNotFoundException(const string& eid) {
        message = "Event with ID '" + eid + "' not found!";
    }
    const char* what() const noexcept override { return message.c_str(); }
};

class StudentNotFoundException : public exception {
    string message;
public:
    StudentNotFoundException(const string& sid) {
        message = "Student with ID '" + sid + "' not found!";
    }
    const char* what() const noexcept override { return message.c_str(); }
};

class InvalidInputException : public exception {
    string message;
public:
    InvalidInputException(const string& msg) : message("Invalid Input: " + msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

// ============================================================
//  TEMPLATE SEARCH FUNCTIONS (STL + Templates)
// ============================================================

template <typename T>
T* searchById(vector<T*>& items, const string& id) {
    for (auto& item : items)
        if (item->getId() == id) return item;
    return nullptr;
}

template <typename T>
vector<T*> searchByName(vector<T*>& items, const string& keyword) {
    vector<T*> results;
    for (auto& item : items) {
        string lower = item->getName();
        string lowerKey = keyword;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        transform(lowerKey.begin(), lowerKey.end(), lowerKey.begin(), ::tolower);
        if (lower.find(lowerKey) != string::npos)
            results.push_back(item);
    }
    return results;
}

// ============================================================
//  STUDENT CLASS
// ============================================================

class Student {
private:
    string studentId;
    string name;
    string department;
    string email;
    int year;

public:
    Student() : year(1) {}

    Student(string id, string n, string dept, string mail, int yr)
        : studentId(id), name(n), department(dept), email(mail), year(yr) {
        if (id.empty())   throw InvalidInputException("Student ID cannot be empty.");
        if (n.empty())    throw InvalidInputException("Student name cannot be empty.");
        if (yr < 1 || yr > 4) throw InvalidInputException("Year must be between 1 and 4.");
    }

    string getId()         const { return studentId; }
    string getName()       const { return name; }
    string getDepartment() const { return department; }
    string getEmail()      const { return email; }
    int    getYear()       const { return year; }

    void display() const {
        cout << left << setw(12) << studentId << setw(22) << name
             << setw(15) << department << setw(6) << year << email << "\n";
    }

    void saveToFile(ofstream& out) const {
        out << studentId << "|" << name << "|" << department
            << "|" << email << "|" << year << "\n";
    }

    static Student* loadFromFile(const string& line) {
        stringstream ss(line);
        string id, n, dept, mail, yr;
        getline(ss, id,   '|');
        getline(ss, n,    '|');
        getline(ss, dept, '|');
        getline(ss, mail, '|');
        getline(ss, yr,   '|');
        return new Student(id, n, dept, mail, stoi(yr));
    }
};

// ============================================================
//  EVENT BASE CLASS (Abstract)
// ============================================================

class Event {
protected:
    string eventId;
    string name;
    string date;
    string venue;
    int    maxParticipants;
    int    currentParticipants;
    string description;

public:
    Event() : maxParticipants(50), currentParticipants(0) {}

    Event(string id, string n, string dt, string ven, int maxP, string desc)
        : eventId(id), name(n), date(dt), venue(ven),
          maxParticipants(maxP), currentParticipants(0), description(desc) {
        if (id.empty())  throw InvalidInputException("Event ID cannot be empty.");
        if (n.empty())   throw InvalidInputException("Event name cannot be empty.");
        if (maxP <= 0)   throw InvalidInputException("Max participants must be positive.");
    }

    virtual ~Event() {}

    string getId()                 const { return eventId; }
    string getName()               const { return name; }
    string getDate()               const { return date; }
    string getVenue()              const { return venue; }
    int    getMaxParticipants()    const { return maxParticipants; }
    int    getCurrentParticipants()const { return currentParticipants; }
    string getDescription()        const { return description; }

    bool isFull()                  const { return currentParticipants >= maxParticipants; }
    void incrementParticipants()         { currentParticipants++; }
    void decrementParticipants()         { if (currentParticipants > 0) currentParticipants--; }
    void setCurrentParticipants(int n)   { currentParticipants = n; }

    // Pure virtual functions - Polymorphism
    virtual double getRegistrationFee() const = 0;
    virtual string getEventType()       const = 0;

    virtual void display() const {
        cout << left
             << setw(10) << eventId
             << setw(24) << name
             << setw(14) << getEventType()
             << setw(12) << date
             << setw(16) << venue
             << setw(6)  << maxParticipants
             << setw(6)  << currentParticipants
             << "Rs." << fixed << setprecision(0) << getRegistrationFee() << "\n";
    }

    virtual void saveToFile(ofstream& out) const {
        out << getEventType() << "|" << eventId << "|" << name << "|"
            << date << "|" << venue << "|" << maxParticipants << "|"
            << currentParticipants << "|" << description;
    }
};

// ============================================================
//  DERIVED CLASS: TechnicalEvent  (Inheritance)
// ============================================================

class TechnicalEvent : public Event {
private:
    string techDomain;
    double baseFee;

public:
    TechnicalEvent() : baseFee(200.0) {}

    TechnicalEvent(string id, string n, string dt, string ven,
                   int maxP, string desc, string domain, double fee)
        : Event(id, n, dt, ven, maxP, desc), techDomain(domain), baseFee(fee) {}

    string getTechDomain() const { return techDomain; }

    // Polymorphism: fee calculation overridden per domain
    double getRegistrationFee() const override {
        if (techDomain == "AI" || techDomain == "ML")  return baseFee * 1.5;
        if (techDomain == "Cybersecurity")              return baseFee * 1.3;
        return baseFee;
    }

    string getEventType() const override { return "Technical"; }

    void display() const override {
        Event::display();
        cout << "   >> Domain: " << techDomain << "\n";
    }

    void saveToFile(ofstream& out) const override {
        Event::saveToFile(out);
        out << "|" << techDomain << "|" << baseFee << "\n";
    }

    static TechnicalEvent* loadFromFile(const string& line) {
        stringstream ss(line);
        string tok[10];
        for (int i = 0; i < 10; i++) getline(ss, tok[i], '|');
        // tok[0]=type, [1]=id, [2]=name, [3]=date, [4]=venue,
        // [5]=maxP, [6]=curP, [7]=desc, [8]=domain, [9]=fee
        TechnicalEvent* e = new TechnicalEvent(
            tok[1], tok[2], tok[3], tok[4], stoi(tok[5]),
            tok[7], tok[8], stod(tok[9]));
        e->setCurrentParticipants(stoi(tok[6]));
        return e;
    }
};

// ============================================================
//  DERIVED CLASS: CulturalEvent  (Inheritance)
// ============================================================

class CulturalEvent : public Event {
private:
    string category;
    double baseFee;
    bool   isTeamEvent;
    int    teamSize;

public:
    CulturalEvent() : baseFee(100.0), isTeamEvent(false), teamSize(1) {}

    CulturalEvent(string id, string n, string dt, string ven, int maxP,
                  string desc, string cat, double fee, bool team, int tSz)
        : Event(id, n, dt, ven, maxP, desc),
          category(cat), baseFee(fee), isTeamEvent(team), teamSize(tSz) {}

    string getCategory()    const { return category; }
    bool   getIsTeamEvent() const { return isTeamEvent; }
    int    getTeamSize()    const { return teamSize; }

    // Polymorphism: team events get discounted fee
    double getRegistrationFee() const override {
        if (isTeamEvent) return (baseFee * teamSize) * 0.8;
        return baseFee;
    }

    string getEventType() const override { return "Cultural"; }

    void display() const override {
        Event::display();
        cout << "   >> Category: " << category;
        if (isTeamEvent) cout << "  |  Team Event (Size: " << teamSize << ")";
        cout << "\n";
    }

    void saveToFile(ofstream& out) const override {
        Event::saveToFile(out);
        out << "|" << category << "|" << baseFee
            << "|" << isTeamEvent << "|" << teamSize << "\n";
    }

    static CulturalEvent* loadFromFile(const string& line) {
        stringstream ss(line);
        string tok[12];
        for (int i = 0; i < 12; i++) getline(ss, tok[i], '|');
        // tok[0]=type, [1]=id, [2]=name, [3]=date, [4]=venue,
        // [5]=maxP, [6]=curP, [7]=desc, [8]=cat, [9]=fee, [10]=team, [11]=tSz
        CulturalEvent* e = new CulturalEvent(
            tok[1], tok[2], tok[3], tok[4], stoi(tok[5]),
            tok[7], tok[8], stod(tok[9]), stoi(tok[10]), stoi(tok[11]));
        e->setCurrentParticipants(stoi(tok[6]));
        return e;
    }
};

// ============================================================
//  REGISTRATION CLASS
// ============================================================

class Registration {
private:
    string registrationId;
    string studentId;
    string eventId;
    string registrationDate;
    double feePaid;
    string status; // "Confirmed" | "Cancelled"

public:
    Registration() : feePaid(0.0), status("Confirmed") {}

    Registration(string rId, string sId, string eId, string dt, double fee)
        : registrationId(rId), studentId(sId), eventId(eId),
          registrationDate(dt), feePaid(fee), status("Confirmed") {}

    string getId()               const { return registrationId; }
    string getName()             const { return registrationId; }
    string getStudentId()        const { return studentId; }
    string getEventId()          const { return eventId; }
    string getRegistrationDate() const { return registrationDate; }
    double getFeePaid()          const { return feePaid; }
    string getStatus()           const { return status; }
    void   setStatus(const string& s)  { status = s; }

    void display() const {
        cout << left
             << setw(14) << registrationId
             << setw(12) << studentId
             << setw(12) << eventId
             << setw(14) << registrationDate
             << setw(12) << ("Rs." + to_string((int)feePaid))
             << status << "\n";
    }

    void saveToFile(ofstream& out) const {
        out << registrationId << "|" << studentId << "|" << eventId << "|"
            << registrationDate << "|" << feePaid << "|" << status << "\n";
    }

    static Registration* loadFromFile(const string& line) {
        stringstream ss(line);
        string rId, sId, eId, dt, fee, st;
        getline(ss, rId, '|'); getline(ss, sId, '|'); getline(ss, eId, '|');
        getline(ss, dt,  '|'); getline(ss, fee, '|'); getline(ss, st,  '|');
        Registration* r = new Registration(rId, sId, eId, dt, stod(fee));
        r->setStatus(st);
        return r;
    }
};

// ============================================================
//  MAIN SYSTEM CLASS
// ============================================================

class EventManagementSystem {
private:
    vector<Student*>      students;
    vector<Event*>        events;
    vector<Registration*> registrations;
    int regCounter;

    const string STUDENTS_FILE      = "students.dat";
    const string EVENTS_FILE        = "events.dat";
    const string REGISTRATIONS_FILE = "registrations.dat";

    string generateRegId() { return "REG" + to_string(++regCounter); }

    void printLine(char c = '=', int n = 70) { cout << string(n, c) << "\n"; }

    void printHeader(const string& title) {
        cout << "\n"; printLine();
        cout << "  " << title << "\n";
        printLine();
    }

public:
    EventManagementSystem() : regCounter(0) { loadAllData(); }

    ~EventManagementSystem() {
        saveAllData();
        for (auto s : students)      delete s;
        for (auto e : events)        delete e;
        for (auto r : registrations) delete r;
    }

    // ---- STUDENT OPERATIONS ----

    void addStudent() {
        printHeader("ADD NEW STUDENT");
        string id, name, dept, email; int year;
        cout << "Student ID   : "; cin >> id;  cin.ignore();
        cout << "Full Name    : "; getline(cin, name);
        cout << "Department   : "; getline(cin, dept);
        cout << "Email        : "; cin >> email;
        cout << "Year (1-4)   : "; cin >> year;
        try {
            if (searchById(students, id))
                throw InvalidInputException("Student ID already exists!");
            students.push_back(new Student(id, name, dept, email, year));
            cout << "\n[OK] Student added successfully!\n";
        } catch (exception& e) { cout << "\n[ERR] " << e.what() << "\n"; }
    }

    void displayAllStudents() {
        printHeader("ALL REGISTERED STUDENTS");
        if (students.empty()) { cout << "  No students found.\n"; return; }
        cout << left << setw(12) << "ID" << setw(22) << "Name"
             << setw(15) << "Department" << setw(6) << "Year" << "Email\n";
        printLine('-');
        for (auto s : students) s->display();
    }

    void searchStudent() {
        printHeader("SEARCH STUDENT");
        int choice;
        cout << "1. Search by ID\n2. Search by Name\nChoice: "; cin >> choice; cin.ignore();
        try {
            if (choice == 1) {
                string id; cout << "Student ID: "; cin >> id;
                Student* s = searchById(students, id);
                if (!s) throw StudentNotFoundException(id);
                cout << left << setw(12) << "ID" << setw(22) << "Name"
                     << setw(15) << "Department" << setw(6) << "Year" << "Email\n";
                printLine('-');
                s->display();
            } else {
                string kw; cout << "Name keyword: "; getline(cin, kw);
                auto res = searchByName(students, kw);
                if (res.empty()) { cout << "  No matching students found.\n"; return; }
                cout << left << setw(12) << "ID" << setw(22) << "Name"
                     << setw(15) << "Department" << setw(6) << "Year" << "Email\n";
                printLine('-');
                for (auto s : res) s->display();
            }
        } catch (exception& e) { cout << "\n[ERR] " << e.what() << "\n"; }
    }

    // ---- EVENT OPERATIONS ----

    void addEvent() {
        printHeader("ADD NEW EVENT");
        int type;
        cout << "Event Type:\n  1. Technical Event\n  2. Cultural Event\nChoice: ";
        cin >> type; cin.ignore();

        string id, name, date, venue, desc; int maxP;
        cout << "Event ID         : "; cin >> id;  cin.ignore();
        cout << "Event Name       : "; getline(cin, name);
        cout << "Date (DD/MM/YYYY): "; cin >> date; cin.ignore();
        cout << "Venue            : "; getline(cin, venue);
        cout << "Max Participants : "; cin >> maxP; cin.ignore();
        cout << "Description      : "; getline(cin, desc);

        try {
            if (searchById(events, id))
                throw InvalidInputException("Event ID already exists!");

            if (type == 1) {
                string domain; double fee;
                cout << "Tech Domain (AI/ML/Web/Cybersecurity/IoT/etc): "; cin >> domain;
                cout << "Base Registration Fee (Rs)                    : "; cin >> fee;
                events.push_back(new TechnicalEvent(id, name, date, venue, maxP, desc, domain, fee));
            } else {
                string cat; double fee; bool team; int tSz = 1;
                cout << "Category (Dance/Music/Drama/Art/etc): "; cin >> cat;
                cout << "Base Registration Fee (Rs)          : "; cin >> fee;
                cout << "Is Team Event? (1=Yes / 0=No)       : "; cin >> team;
                if (team) { cout << "Team Size: "; cin >> tSz; }
                events.push_back(new CulturalEvent(id, name, date, venue, maxP, desc, cat, fee, team, tSz));
            }
            cout << "\n[OK] Event added successfully!\n";
        } catch (exception& e) { cout << "\n[ERR] " << e.what() << "\n"; }
    }

    void displayAllEvents() {
        printHeader("ALL EVENTS");
        if (events.empty()) { cout << "  No events found.\n"; return; }
        cout << left << setw(10) << "ID" << setw(24) << "Name"
             << setw(14) << "Type" << setw(12) << "Date"
             << setw(16) << "Venue" << setw(6) << "Max" << setw(6) << "Reg" << "Fee\n";
        printLine('-', 90);
        for (auto e : events) e->display();
    }

    void searchEvent() {
        printHeader("SEARCH EVENT");
        int choice;
        cout << "1. Search by ID\n2. Search by Name\nChoice: "; cin >> choice; cin.ignore();
        try {
            if (choice == 1) {
                string id; cout << "Event ID: "; cin >> id;
                Event* e = searchById(events, id);
                if (!e) throw EventNotFoundException(id);
                e->display();
            } else {
                string kw; cout << "Name keyword: "; getline(cin, kw);
                auto res = searchByName(events, kw);
                if (res.empty()) { cout << "  No matching events found.\n"; return; }
                for (auto e : res) e->display();
            }
        } catch (exception& e) { cout << "\n[ERR] " << e.what() << "\n"; }
    }

    // ---- REGISTRATION OPERATIONS ----

    void registerStudent() {
        printHeader("REGISTER STUDENT FOR EVENT");
        string sId, eId;
        cout << "Student ID : "; cin >> sId;
        cout << "Event ID   : "; cin >> eId;
        try {
            Student* student = searchById(students, sId);
            if (!student) throw StudentNotFoundException(sId);

            Event* event = searchById(events, eId);
            if (!event) throw EventNotFoundException(eId);

            if (event->isFull())
                throw InvalidInputException("This event is fully booked!");

            for (auto r : registrations)
                if (r->getStudentId() == sId && r->getEventId() == eId
                    && r->getStatus() == "Confirmed")
                    throw DuplicateRegistrationException(sId, eId);

            double fee   = event->getRegistrationFee();
            string regId = generateRegId();
            string today = "19/04/2026";

            registrations.push_back(new Registration(regId, sId, eId, today, fee));
            event->incrementParticipants();

            cout << "\n[OK] Registration Successful!\n";
            cout << "  Registration ID : " << regId           << "\n";
            cout << "  Student         : " << student->getName() << "\n";
            cout << "  Event           : " << event->getName()   << "\n";
            cout << "  Fee Paid        : Rs." << fixed << setprecision(0) << fee << "\n";

        } catch (DuplicateRegistrationException& e) {
            cout << "\n[ERR] " << e.what() << "\n";
        } catch (exception& e) {
            cout << "\n[ERR] " << e.what() << "\n";
        }
    }

    void cancelRegistration() {
        printHeader("CANCEL REGISTRATION");
        string regId;
        cout << "Registration ID: "; cin >> regId;
        try {
            Registration* reg = searchById(registrations, regId);
            if (!reg)
                throw InvalidInputException("Registration ID not found!");
            if (reg->getStatus() == "Cancelled")
                throw InvalidInputException("This registration is already cancelled!");

            reg->setStatus("Cancelled");
            Event* ev = searchById(events, reg->getEventId());
            if (ev) ev->decrementParticipants();

            cout << "\n[OK] Registration cancelled successfully!\n";
        } catch (exception& e) { cout << "\n[ERR] " << e.what() << "\n"; }
    }

    void displayAllRegistrations() {
        printHeader("ALL REGISTRATIONS");
        if (registrations.empty()) { cout << "  No registrations found.\n"; return; }
        cout << left << setw(14) << "Reg ID" << setw(12) << "Student ID"
             << setw(12) << "Event ID" << setw(14) << "Date"
             << setw(12) << "Fee" << "Status\n";
        printLine('-', 76);
        for (auto r : registrations) r->display();
    }

    void viewStudentRegistrations() {
        printHeader("STUDENT REGISTRATION HISTORY");
        string sId; cout << "Student ID: "; cin >> sId;
        Student* s = searchById(students, sId);
        if (!s) { cout << "  [ERR] Student not found.\n"; return; }
        cout << "\n  Registrations for: " << s->getName() << "\n";
        printLine('-');
        bool found = false;
        for (auto r : registrations) {
            if (r->getStudentId() == sId) { r->display(); found = true; }
        }
        if (!found) cout << "  No registrations found for this student.\n";
    }

    // ---- REPORT ----

    void generateReport() {
        printHeader("SUMMARY REPORT");
        cout << "\n  Total Students      : " << students.size()      << "\n";
        cout << "  Total Events        : " << events.size()         << "\n";
        cout << "  Total Registrations : " << registrations.size()  << "\n";

        double totalRevenue = 0; int confirmed = 0, cancelled = 0;
        for (auto r : registrations) {
            if (r->getStatus() == "Confirmed") { totalRevenue += r->getFeePaid(); confirmed++; }
            else cancelled++;
        }
        cout << "  Confirmed           : " << confirmed             << "\n";
        cout << "  Cancelled           : " << cancelled             << "\n";
        cout << "  Total Revenue       : Rs." << fixed << setprecision(0) << totalRevenue << "\n";

        cout << "\n  -- Event-wise Participation --\n";
        printLine('-', 50);
        for (auto e : events) {
            cout << "  " << left << setw(25) << e->getName()
                 << e->getCurrentParticipants() << "/" << e->getMaxParticipants()
                 << " participants\n";
        }
    }

    // ---- FILE HANDLING ----

    void saveAllData() {
        ofstream sf(STUDENTS_FILE), ef(EVENTS_FILE), rf(REGISTRATIONS_FILE);
        for (auto s : students)      s->saveToFile(sf);
        for (auto e : events)        e->saveToFile(ef);
        for (auto r : registrations) r->saveToFile(rf);
        rf << "__COUNTER__|" << regCounter << "\n";
        cout << "\n  [DATA] All data saved successfully.\n";
    }

    void loadAllData() {
        // Load Students
        ifstream sf(STUDENTS_FILE);
        if (sf.is_open()) {
            string line;
            while (getline(sf, line))
                if (!line.empty()) try { students.push_back(Student::loadFromFile(line)); } catch (...) {}
        }

        // Load Events
        ifstream ef(EVENTS_FILE);
        if (ef.is_open()) {
            string line;
            while (getline(ef, line)) {
                if (line.empty()) continue;
                try {
                    string type = line.substr(0, line.find('|'));
                    if (type == "Technical") events.push_back(TechnicalEvent::loadFromFile(line));
                    else if (type == "Cultural") events.push_back(CulturalEvent::loadFromFile(line));
                } catch (...) {}
            }
        }

        // Load Registrations
        ifstream rf(REGISTRATIONS_FILE);
        if (rf.is_open()) {
            string line;
            while (getline(rf, line)) {
                if (line.empty()) continue;
                if (line.substr(0, 9) == "__COUNTER")
                    regCounter = stoi(line.substr(line.find('|') + 1));
                else try { registrations.push_back(Registration::loadFromFile(line)); } catch (...) {}
            }
        }
    }

    // ---- MENU ----

    void run() {
        int choice;
        do {
            cout << "\n";
            printLine('*');
            cout << "*       COLLEGE EVENT MANAGEMENT SYSTEM              *\n";
            printLine('*');
            cout << "*  STUDENT MENU                                      *\n";
            cout << "*   1. Add Student          2. View All Students     *\n";
            cout << "*   3. Search Student                                *\n";
            cout << "*  EVENT MENU                                        *\n";
            cout << "*   4. Add Event            5. View All Events       *\n";
            cout << "*   6. Search Event                                  *\n";
            cout << "*  REGISTRATION MENU                                 *\n";
            cout << "*   7. Register for Event   8. Cancel Registration   *\n";
            cout << "*   9. View All Registrations                        *\n";
            cout << "*  10. View Student Registrations                    *\n";
            cout << "*  11. Summary Report       0. Save & Exit           *\n";
            printLine('*');
            cout << "  Enter Choice: "; cin >> choice;

            switch (choice) {
                case  1: addStudent();               break;
                case  2: displayAllStudents();        break;
                case  3: searchStudent();             break;
                case  4: addEvent();                 break;
                case  5: displayAllEvents();          break;
                case  6: searchEvent();               break;
                case  7: registerStudent();           break;
                case  8: cancelRegistration();        break;
                case  9: displayAllRegistrations();   break;
                case 10: viewStudentRegistrations();  break;
                case 11: generateReport();            break;
                case  0: cout << "\n  Goodbye!\n"; break;
                default: cout << "\n  [ERR] Invalid choice! Try again.\n";
            }
        } while (choice != 0);
    }
};

// ============================================================
//  MAIN
// ============================================================

int main() {
    cout << "\n";
    cout << "  ================================================\n";
    cout << "    COLLEGE EVENT MANAGEMENT SYSTEM\n";
    cout << "    OOP Mini Project | C++\n";
    cout << "  ================================================\n";

    try {
        EventManagementSystem ems;
        ems.run();
    } catch (exception& e) {
        cout << "\n[FATAL] " << e.what() << "\n";
        return 1;
    }

    return 0;
}
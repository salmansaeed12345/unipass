#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

struct Student {
    string cms;
    string name;
};

struct Guest {
    string cms;       // CMS of the student who registered this guest
    string cnic;      // 13 digit CNIC of the guest
    string name;      // name of the guest
};

vector<Student> students;
vector<Guest> guests;
const string FILE_NAME = "students.txt";
const string GUEST_FILE = "guests.txt";

// lowercase copy, so "Ali" and "ali" count as the same name
string toLower(string s) {
    for (char &ch : s) ch = tolower((unsigned char)ch);
    return s;
}

void loadStudents() {
    ifstream in(FILE_NAME);
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        stringstream ss(line);
        Student s;
        getline(ss, s.cms, ',');
        getline(ss, s.name);
        if (!s.cms.empty()) students.push_back(s);
    }
}

int findStudent(const string& cms) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].cms == cms) return (int)i;
    }
    return -1;
}

void saveStudent(const Student& s) {
    ofstream out(FILE_NAME, ios::app);      // append to the end
    out << s.cms << "," << s.name << "\n";
}

// returns the logged-in student's index, or -1 on failure
int loginOrRegister(const Student& input) {
    int i = findStudent(input.cms);

    if (i != -1) {                                          // CMS already exists
        if (toLower(students[i].name) == toLower(input.name)) {
            cout << "Welcome back, " << students[i].name << "!\n";
            return i;
        }
        cout << "This CMS is registered under a different name.\n";
        return -1;
    }

    students.push_back(input);                              // new student
    saveStudent(input);
    cout << "Registered successfully. Welcome, " << input.name << "!\n";
    return (int)students.size() - 1;
}

// ---------------- GUEST PART ----------------

// read guests.txt into the guests vector (one guest per line: cms,cnic,name)
void loadGuests() {
    ifstream in(GUEST_FILE);
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        stringstream ss(line);
        Guest g;
        getline(ss, g.cms, ',');
        getline(ss, g.cnic, ',');
        getline(ss, g.name);
        if (!g.cnic.empty()) guests.push_back(g);
    }
}

// add one guest at the end of guests.txt
void saveGuest(const Guest& g) {
    ofstream out(GUEST_FILE, ios::app);
    out << g.cms << "," << g.cnic << "," << g.name << "\n";
}

// true only if the CNIC is exactly 13 characters and all of them are digits
bool isValidCnic(const string& cnic) {
    if (cnic.length() != 13) return false;
    for (size_t i = 0; i < cnic.length(); i++) {
        if (!isdigit((unsigned char)cnic[i])) return false;
    }
    return true;
}

// returns the position of the guest with this CNIC, or -1 if not found
int findGuest(const string& cnic) {
    for (size_t i = 0; i < guests.size(); i++) {
        if (guests[i].cnic == cnic) return (int)i;
    }
    return -1;
}

// how many guests this student has already registered
int countGuestsOf(const string& cms) {
    int count = 0;
    for (size_t i = 0; i < guests.size(); i++) {
        if (guests[i].cms == cms) count++;
    }
    return count;
}

void showGuestsOf(const string& cms) {
    int number = 1;
    for (size_t i = 0; i < guests.size(); i++) {
        if (guests[i].cms == cms) {
            cout << number << ". " << guests[i].name << " (CNIC: " << guests[i].cnic << ")\n";
            number++;
        }
    }
}

// the student registers up to 3 permanent guests
void registerGuests(const string& studentCms) {
    int have = countGuestsOf(studentCms);

    if (have >= 3) {
        cout << "\nYou have already registered your 3 permanent guests:\n";
        showGuestsOf(studentCms);
        return;
    }

    cout << "\nYou have registered " << have << " guest(s). Register "
         << 3 - have << " more.\n";
    cout << "Guests are permanent and cannot be changed later.\n";

    while (have < 3) {
        Guest g;
        g.cms = studentCms;

        cout << "\nGuest " << have + 1 << " name: ";
        getline(cin, g.name);
        if (g.name.empty()) {
            cout << "Name cannot be empty.\n";
            continue;
        }

        cout << "Guest " << have + 1 << " CNIC (13 digits, no dashes): ";
        getline(cin, g.cnic);
        if (!isValidCnic(g.cnic)) {
            cout << "CNIC must be exactly 13 digits.\n";
            continue;
        }
        if (findGuest(g.cnic) != -1) {
            cout << "This CNIC is already registered.\n";
            continue;
        }

        guests.push_back(g);        // keep it in memory
        saveGuest(g);               // and save it in the file forever
        have++;
        cout << "Guest registered.\n";
    }

    cout << "\nAll 3 guests registered. They will stay registered permanently.\n";
}

// the gate: a guest enters his CNIC and is allowed in or refused
void guestEntryCheck() {
    cout << "\n===== NUST GATE: GUEST ENTRY =====\n";
    string cnic;

    while (true) {
        cout << "\nEnter CNIC (13 digits), or 0 to close the gate: ";
        getline(cin, cnic);

        if (cnic == "0") {
            cout << "Gate closed.\n";
            break;
        }

        if (!isValidCnic(cnic)) {
            cout << "CNIC must be exactly 13 digits.\n";
            continue;
        }

        int i = findGuest(cnic);
        if (i == -1) {
            cout << "You are not registered. You can't enter NUST.\n";
        } else {
            cout << "Welcome, " << guests[i].name
                 << ". You are permitted to enter NUST.\n";
        }
    }
}

int main() {
    loadStudents();
    loadGuests();

    Student s;
    int loggedIn = -1;

    while (loggedIn == -1) {
        cout << "\nEnter CMS: ";
        getline(cin, s.cms);
        cout << "Enter name: ";
        getline(cin, s.name);

        if (s.cms.empty() || s.name.empty()) {
            cout << "CMS and name cannot be empty.\n";
            continue;
        }

        loggedIn = loginOrRegister(s);
    }

    // from here on, students[loggedIn] is the current user
    cout << "\nLogged in as: " << students[loggedIn].cms
         << " - " << students[loggedIn].name << "\n";

    registerGuests(students[loggedIn].cms);   // register guests (only if less than 3)

    // call your hash function here, e.g.
    // hash_maker(students[loggedIn].cms, cnic, students[loggedIn].name, guest_name);

    guestEntryCheck();                        // gate check for guests

    return 0;
}

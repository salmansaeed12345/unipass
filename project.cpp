#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <cctype>
using namespace std;

// ---------- Limits and settings ----------
const int MAX_STUDENTS = 100;
const int MAX_GUESTS = 300;
const int MAX_BLOCKS = 1000;
const string GUARD_PIN = "1234";

// ---------- Structures ----------
struct Student {
    string cms;
    string name;
};

struct Guest {
    string cms;    // CMS of the student who invited this guest
    string cnic;
    string name;
};

struct Block {
    int index;
    string time;
    string action;     // GENESIS, ENTRY or EXIT
    string cnic;
    string name;
    string prevHash;   // hash of the previous block
    string hash;       // hash of this block
};

// ---------- Data stored in memory (arrays) ----------
Student students[MAX_STUDENTS];
int studentCount = 0;

Guest guests[MAX_GUESTS];
int guestCount = 0;

Block chain[MAX_BLOCKS];
int chainCount = 0;

// ---------- Function declarations ----------
string readLine();
string getTime();
string makeHash(string text);
string calculateHash(Block b);

void loadStudents();
void saveStudents();
void loadGuests();
void saveGuests();
void loadChain();
void saveChain();

int findStudent(string cms);
int findGuest(string cnic);
int countGuestsOf(string cms);
bool isValidCnic(string cnic);

void studentPortal();
void registerGuests(string cms);

void addBlock(string action, string cnic, string name);
bool isChainValid();
bool isInside(string cnic);
void gate(string action);
void showChain();
void showVisits();

// =====================================================
int main() {
    loadStudents();
    loadGuests();
    loadChain();

    // First run: create the very first block
    if (chainCount == 0) {
        addBlock("GENESIS", "-", "GENESIS");
        cout << "Genesis block created.\n";
    }

    if (!isChainValid()) {
        cout << "WARNING: blockchain.txt has been tampered with!\n";
    }

    string choice;
    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Student login / register guests\n";
        cout << "2. Guest entry\n";
        cout << "3. Guest exit\n";
        cout << "4. View visit times\n";
        cout << "5. View blockchain\n";
        cout << "6. Verify blockchain\n";
        cout << "0. Quit\n";
        cout << "Choice: ";
        choice = readLine();

        if (choice == "1") {
            studentPortal();
        }
        else if (choice == "2") {
            gate("ENTRY");
        }
        else if (choice == "3") {
            gate("EXIT");
        }
        else if (choice == "4") {
            showVisits();
        }
        else if (choice == "5") {
            showChain();
        }
        else if (choice == "6") {
            if (isChainValid()) cout << "Blockchain is valid.\n";
            else cout << "Blockchain has been tampered with!\n";
        }
        else if (choice != "0") {
            cout << "Invalid choice.\n";
        }
    } while (choice != "0");

    return 0;
}

// =====================================================
// Small helper functions
// =====================================================

// Reads a full line (spaces allowed)
string readLine() {
    string s;
    getline(cin, s);
    return s;
}

// Returns the current date and time as text
string getTime() {
    time_t now = time(0);
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buffer);
}

// A simple hash: turns any text into a number (as text)
string makeHash(string text) {
    long long h = 7;
    for (int i = 0; i < (int)text.length(); i++) {
        h = (h * 31 + text[i]) % 1000000007;
    }
    return to_string(h);
}

// Hash of a block = hash of all its important data joined together
string calculateHash(Block b) {
    string data = to_string(b.index) + b.time + b.action + b.cnic + b.name + b.prevHash;
    return makeHash(data);
}

// =====================================================
// File functions (each value is stored on its own line)
// =====================================================

void loadStudents() {
    ifstream in("students.txt");
    while (studentCount < MAX_STUDENTS &&
           getline(in, students[studentCount].cms) &&
           getline(in, students[studentCount].name)) {
        studentCount++;
    }
}

void saveStudents() {
    ofstream out("students.txt");
    for (int i = 0; i < studentCount; i++) {
        out << students[i].cms << "\n";
        out << students[i].name << "\n";
    }
}

void loadGuests() {
    ifstream in("guests.txt");
    while (guestCount < MAX_GUESTS &&
           getline(in, guests[guestCount].cms) &&
           getline(in, guests[guestCount].cnic) &&
           getline(in, guests[guestCount].name)) {
        guestCount++;
    }
}

void saveGuests() {
    ofstream out("guests.txt");
    for (int i = 0; i < guestCount; i++) {
        out << guests[i].cms << "\n";
        out << guests[i].cnic << "\n";
        out << guests[i].name << "\n";
    }
}

void loadChain() {
    ifstream in("blockchain.txt");
    string indexText;
    while (chainCount < MAX_BLOCKS && getline(in, indexText)) {
        Block b;
        b.index = stoi(indexText);
        getline(in, b.time);
        getline(in, b.action);
        getline(in, b.cnic);
        getline(in, b.name);
        getline(in, b.prevHash);
        getline(in, b.hash);
        chain[chainCount] = b;
        chainCount++;
    }
}

void saveChain() {
    ofstream out("blockchain.txt");
    for (int i = 0; i < chainCount; i++) {
        out << chain[i].index << "\n";
        out << chain[i].time << "\n";
        out << chain[i].action << "\n";
        out << chain[i].cnic << "\n";
        out << chain[i].name << "\n";
        out << chain[i].prevHash << "\n";
        out << chain[i].hash << "\n";
    }
}

// =====================================================
// Search / check functions
// =====================================================

// Returns position of the student, or -1 if not found
int findStudent(string cms) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].cms == cms) return i;
    }
    return -1;
}

// Returns position of the guest, or -1 if not found
int findGuest(string cnic) {
    for (int i = 0; i < guestCount; i++) {
        if (guests[i].cnic == cnic) return i;
    }
    return -1;
}

// How many guests does this student already have?
int countGuestsOf(string cms) {
    int count = 0;
    for (int i = 0; i < guestCount; i++) {
        if (guests[i].cms == cms) count++;
    }
    return count;
}

// CNIC must be exactly 13 digits
bool isValidCnic(string cnic) {
    if (cnic.length() != 13) return false;
    for (int i = 0; i < 13; i++) {
        if (!isdigit(cnic[i])) return false;
    }
    return true;
}

// =====================================================
// Option 1: Student login and guest registration
// =====================================================

void studentPortal() {
    cout << "\nEnter CMS: ";
    string cms = readLine();
    cout << "Enter name: ";
    string name = readLine();

    if (cms == "" || name == "") {
        cout << "CMS and name cannot be empty.\n";
        return;
    }

    int i = findStudent(cms);
    if (i != -1) {
        // CMS already exists, so the name must match
        if (students[i].name == name) {
            cout << "Welcome back, " << name << "!\n";
        }
        else {
            cout << "This CMS is registered under a different name.\n";
            return;
        }
    }
    else {
        // New student
        if (studentCount >= MAX_STUDENTS) {
            cout << "Student list is full.\n";
            return;
        }
        students[studentCount].cms = cms;
        students[studentCount].name = name;
        studentCount++;
        saveStudents();
        cout << "Registered successfully. Welcome, " << name << "!\n";
    }

    registerGuests(cms);
}

void registerGuests(string cms) {
    int have = countGuestsOf(cms);

    if (have >= 3) {
        cout << "You have already registered your 3 guests:\n";
        int number = 1;
        for (int i = 0; i < guestCount; i++) {
            if (guests[i].cms == cms) {
                cout << number << ". " << guests[i].name << " (" << guests[i].cnic << ")\n";
                number++;
            }
        }
        return;
    }

    cout << "You have " << have << " guest(s). Register " << 3 - have << " more.\n";
    cout << "Guests are permanent and cannot be changed later.\n";

    while (have < 3) {
        cout << "\nGuest " << have + 1 << " name: ";
        string name = readLine();
        if (name == "") {
            cout << "Name cannot be empty.\n";
            continue;
        }

        cout << "Guest " << have + 1 << " CNIC (13 digits): ";
        string cnic = readLine();
        if (!isValidCnic(cnic)) {
            cout << "CNIC must be exactly 13 digits.\n";
            continue;
        }
        if (findGuest(cnic) != -1) {
            cout << "This CNIC is already registered.\n";
            continue;
        }

        guests[guestCount].cms = cms;
        guests[guestCount].cnic = cnic;
        guests[guestCount].name = name;
        guestCount++;
        saveGuests();
        have++;
        cout << "Guest registered.\n";
    }
    cout << "All 3 guests registered.\n";
}

// =====================================================
// Blockchain functions
// =====================================================

// Creates a new block and adds it to the end of the chain
void addBlock(string action, string cnic, string name) {
    if (chainCount >= MAX_BLOCKS) {
        cout << "Blockchain is full.\n";
        return;
    }

    Block b;
    b.index = chainCount;
    b.time = getTime();
    b.action = action;
    b.cnic = cnic;
    b.name = name;

    if (chainCount == 0) {
        b.prevHash = "0";                       // first block has no parent
    }
    else {
        b.prevHash = chain[chainCount - 1].hash; // link to the previous block
    }
    b.hash = calculateHash(b);

    chain[chainCount] = b;
    chainCount++;
    saveChain();
}

// Checks every block. If anything was edited, this returns false.
bool isChainValid() {
    for (int i = 0; i < chainCount; i++) {
        // 1. The stored hash must match the block's data
        if (chain[i].hash != calculateHash(chain[i])) {
            return false;
        }
        // 2. Each block must point to the hash of the block before it
        if (i > 0 && chain[i].prevHash != chain[i - 1].hash) {
            return false;
        }
    }
    return true;
}

// Looks at the newest record of this guest.
// If it is ENTRY, the guest is inside.
bool isInside(string cnic) {
    for (int i = chainCount - 1; i >= 0; i--) {
        if (chain[i].cnic == cnic) {
            return chain[i].action == "ENTRY";
        }
    }
    return false;
}

// =====================================================
// Options 2 and 3: Guest entry / exit at the gate
// =====================================================

void gate(string action) {
    cout << "\n===== NUST GATE: GUEST " << action << " =====\n";
    cout << "Enter CNIC (13 digits): ";
    string cnic = readLine();

    if (!isValidCnic(cnic)) {
        cout << "CNIC must be exactly 13 digits.\n";
        return;
    }

    int i = findGuest(cnic);
    if (i == -1) {
        cout << "Guest is not registered. Entry not allowed.\n";
        return;
    }

    if (!isChainValid()) {
        cout << "Records have been tampered with. Contact security.\n";
        return;
    }

    bool inside = isInside(cnic);
    if (action == "ENTRY" && inside) {
        cout << "This guest is already inside.\n";
        return;
    }
    if (action == "EXIT" && !inside) {
        cout << "This guest has not entered yet.\n";
        return;
    }

    cout << "Guard PIN: ";
    string pin = readLine();
    if (pin != GUARD_PIN) {
        cout << "Wrong PIN. Not authorised.\n";
        return;
    }

    addBlock(action, guests[i].cnic, guests[i].name);
    cout << guests[i].name << " - " << action << " recorded at "
         << chain[chainCount - 1].time << "\n";
}

// =====================================================
// Options 4 and 5: Viewing records
// =====================================================

void showChain() {
    for (int i = 0; i < chainCount; i++) {
        cout << "\n--- Block " << chain[i].index << " ---\n";
        cout << "Action    : " << chain[i].action << "\n";
        cout << "Time      : " << chain[i].time << "\n";
        cout << "Guest     : " << chain[i].name << " (" << chain[i].cnic << ")\n";
        cout << "Prev hash : " << chain[i].prevHash << "\n";
        cout << "Hash      : " << chain[i].hash << "\n";
    }
}

void showVisits() {
    bool found = false;
    for (int i = 0; i < chainCount; i++) {
        if (chain[i].action != "ENTRY") continue;

        // Look for the next EXIT of the same guest
        string exitTime = "still inside";
        for (int j = i + 1; j < chainCount; j++) {
            if (chain[j].cnic == chain[i].cnic && chain[j].action == "EXIT") {
                exitTime = chain[j].time;
                break;
            }
        }
        cout << chain[i].name << " (" << chain[i].cnic << ") | In: "
             << chain[i].time << " | Out: " << exitTime << "\n";
        found = true;
    }
    if (!found) cout << "No visits yet.\n";
}

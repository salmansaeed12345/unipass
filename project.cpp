#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cctype>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Student {
    string cms;
    string name;
};

struct Guest {
    string cms;
    string cnic;
    string name;
};

struct Block {
    int index;
    string time;
    string action;
    string cnic;
    string cms;
    string name;
    string prevHash;
    string hash;
    string validator;
    string signature;
};

struct Validator {
    string id;
    string role;
    string pin;
};
const int VALIDATOR_COUNT = 3;
const Validator VALIDATORS[VALIDATOR_COUNT] = {
    {"GUARD", "Head Guard",     "1234"},
    {"ADMIN", "Administration", "5678"},
    {"IT",    "IT Department",  "9012"}
};

struct Wallet { string address, cms, pinHash; };
struct PendingTx { string id, address, cms, cnic, name, action, time, signature; };
struct Batch { int first, last; string prevHash, root, hash; };

vector<Student> students;
vector<Guest> guests;
vector<Block> chain;
vector<Wallet> wallets;
vector<PendingTx> mempool;
vector<Batch> batches;

const string FILE_NAME = "students.txt";
const string GUEST_FILE = "guests.txt";
const string CHAIN_FILE = "blockchain.txt";
const string WALLET_FILE = "wallets.txt";
const string MEMPOOL_FILE = "mempool.txt";
const string BATCH_FILE = "batches.txt";

string readLine();
string toLower(string s);
void loadStudents();
int findStudent(const string& cms);
void saveStudent(const Student& s);
int loginOrRegister(const Student& input);
void loadGuests();
void saveGuest(const Guest& g);
bool isValidCnic(const string& cnic);
int findGuest(const string& cnic);
int countGuestsOf(const string& cms);
void showGuestsOf(const string& cms);
void registerGuests(const string& studentCms);
string currentTime();
string hashText(const string& data);
string calculateHash(const Block& b);
int findValidator(const string& id);
string signBlock(const string& blockHash, const string& pin);
int authorise();
bool createGenesisBlock();
void loadChain();
void addBlock(const string& action, const Guest& g, int v);
bool isChainValid();
bool isInside(const string& cnic);
void gate(const string& action);
void showChain();
void showVisits();
void studentPortal();

vector<vector<string>> readRows(const string& file);
void loadExtension();
void saveWallets();
void saveMempool();
void saveBatches();
int findWalletByCms(const string& cms);
void createWallet();
string signTx(const PendingTx& t, const string& pinHash);
bool verifyTx(const PendingTx& t);
void submitRequest();
void showMempool();
string merkleRoot(int first, int last);
string batchHash(const Batch& b);
void mineMempool();
bool verifyBatches(string& why);
void showBatches();
void tamperDemo();
void extensionMenu();

int main() {
    loadStudents();
    loadGuests();
    loadChain();

    if (!isChainValid())
        cout << "WARNING: " << CHAIN_FILE << " has been tampered with!\n";

    if (chain.empty() && !createGenesisBlock()) return 0;

    while (true) {
        cout << "\n===== MENU =====\n"
            << "1. Student login / register guests\n"
            << "2. Guest entry\n"
            << "3. Guest exit\n"
            << "4. View visit times\n"
            << "5. View blockchain\n"
            << "6. Verify blockchain\n"
            << "7. Wallets / Mempool / Merkle / Tamper demo\n"
            << "0. Quit\n"
            << "Choice: ";
        string choice = readLine();

        if (choice == "1") studentPortal();
        else if (choice == "2") gate("ENTRY");
        else if (choice == "3") gate("EXIT");
        else if (choice == "4") showVisits();
        else if (choice == "5") showChain();
        else if (choice == "6")
            cout << (isChainValid() ? "Blockchain is valid.\n" : "Blockchain has been tampered with!\n");
        else if (choice == "7") extensionMenu();
        else if (choice == "0") break;
        else cout << "Invalid choice.\n";
    }
    return 0;
}

string readLine() {
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}

string toLower(string s) {
    for (char& ch : s) ch = tolower((unsigned char)ch);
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
    ofstream out(FILE_NAME, ios::app);
    out << s.cms << "," << s.name << "\n";
}

int loginOrRegister(const Student& input) {
    int i = findStudent(input.cms);

    if (i != -1) {
        if (toLower(students[i].name) == toLower(input.name)) {
            cout << "Welcome back, " << students[i].name << "!\n";
            return i;
        }
        cout << "This CMS is registered under a different name.\n";
        return -1;
    }

    students.push_back(input);
    saveStudent(input);
    cout << "Registered successfully. Welcome, " << input.name << "!\n";
    return (int)students.size() - 1;
}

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

void saveGuest(const Guest& g) {
    ofstream out(GUEST_FILE, ios::app);
    out << g.cms << "," << g.cnic << "," << g.name << "\n";
}

bool isValidCnic(const string& cnic) {
    if (cnic.length() != 13) return false;
    for (char ch : cnic) {
        if (!isdigit((unsigned char)ch)) return false;
    }
    return true;
}

int findGuest(const string& cnic) {
    for (size_t i = 0; i < guests.size(); i++) {
        if (guests[i].cnic == cnic) return (int)i;
    }
    return -1;
}

int countGuestsOf(const string& cms) {
    int count = 0;
    for (const Guest& g : guests) {
        if (g.cms == cms) count++;
    }
    return count;
}

void showGuestsOf(const string& cms) {
    int number = 1;
    for (const Guest& g : guests) {
        if (g.cms == cms) {
            cout << number++ << ". " << g.name << " (CNIC: " << g.cnic << ")\n";
        }
    }
}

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
        g.name = readLine();
        if (g.name.empty()) {
            cout << "Name cannot be empty.\n";
            continue;
        }

        cout << "Guest " << have + 1 << " CNIC (13 digits, no dashes): ";
        g.cnic = readLine();
        if (!isValidCnic(g.cnic)) {
            cout << "CNIC must be exactly 13 digits.\n";
            continue;
        }
        if (findGuest(g.cnic) != -1) {
            cout << "This CNIC is already registered.\n";
            continue;
        }

        guests.push_back(g);
        saveGuest(g);
        have++;
        cout << "Guest registered.\n";
    }

    cout << "\nAll 3 guests registered.\n";
}

string currentTime() {
    time_t now = time(nullptr);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return buffer;
}

string calculateHash(const Block& b) {
    return hashText(to_string(b.index) + "|" + b.time + "|" + b.action + "|" +
        b.cnic + "|" + b.cms + "|" + b.name + "|" + b.prevHash + "|" +
        b.validator);
}

string hashText(const string& data) {
    const unsigned long long KEY1 = 368;
    const unsigned long long KEY2 = 803;
    const unsigned long long KEY3 = 548;
    const unsigned long long MOD = 1000000007;

    unsigned long long h = KEY1;
    for (unsigned char ch : data) {
        h = (h * KEY2 + ch + KEY3) % MOD;
    }
    return to_string(h);
}

int findValidator(const string& id) {
    for (int i = 0; i < VALIDATOR_COUNT; i++) {
        if (VALIDATORS[i].id == id) return i;
    }
    return -1;
}

string signBlock(const string& blockHash, const string& pin) {
    return hashText(blockHash + "|" + pin);
}

int authorise() {
    cout << "Validator ID (GUARD / ADMIN / IT): ";
    string id = readLine();
    cout << "PIN: ";
    string pin = readLine();

    int v = findValidator(id);
    if (v == -1 || VALIDATORS[v].pin != pin) {
        cout << "Not authorised.\n";
        return -1;
    }
    return v;
}

bool createGenesisBlock() {
    cout << "\n===== CREATE GENESIS BLOCK (Administration only) =====\n";
    int v = authorise();
    if (v == -1) return false;
    if (VALIDATORS[v].id != "ADMIN") {
        cout << "Only the administration can create the genesis block.\n";
        return false;
    }
    Guest none = { "-", "-", "GENESIS" };
    addBlock("GENESIS", none, v);
    cout << "Genesis block created at " << chain[0].time << "\n";
    return true;
}

void loadChain() {
    ifstream in(CHAIN_FILE);
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        stringstream ss(line);
        Block b;
        string index;
        getline(ss, index, '|');
        getline(ss, b.time, '|');
        getline(ss, b.action, '|');
        getline(ss, b.cnic, '|');
        getline(ss, b.cms, '|');
        getline(ss, b.prevHash, '|');
        getline(ss, b.hash, '|');
        getline(ss, b.validator, '|');
        getline(ss, b.signature, '|');
        getline(ss, b.name);
        b.index = atoi(index.c_str());
        chain.push_back(b);
    }
}

void addBlock(const string& action, const Guest& g, int v) {
    Block b;
    b.index = (int)chain.size();
    b.time = currentTime();
    b.action = action;
    b.cnic = g.cnic;
    b.cms = g.cms;
    b.name = g.name;
    b.prevHash = chain.empty() ? "0" : chain.back().hash;
    b.validator = VALIDATORS[v].id;
    b.hash = calculateHash(b);
    b.signature = signBlock(b.hash, VALIDATORS[v].pin);

    chain.push_back(b);
    ofstream out(CHAIN_FILE, ios::app);
    out << b.index << "|" << b.time << "|" << b.action << "|" << b.cnic << "|"
        << b.cms << "|" << b.prevHash << "|" << b.hash << "|"
        << b.validator << "|" << b.signature << "|" << b.name << "\n";
}

bool isChainValid() {
    string previous = "0";
    for (size_t i = 0; i < chain.size(); i++) {
        const Block& b = chain[i];
        if (b.index != (int)i || b.prevHash != previous || b.hash != calculateHash(b))
            return false;

        int v = findValidator(b.validator);
        if (v == -1 || b.signature != signBlock(b.hash, VALIDATORS[v].pin))
            return false;
        if (i == 0 && (b.action != "GENESIS" || b.validator != "ADMIN"))
            return false;
        previous = b.hash;
    }
    return true;
}

bool isInside(const string& cnic) {
    for (size_t i = chain.size(); i > 0; i--) {
        if (chain[i - 1].cnic == cnic) return chain[i - 1].action == "ENTRY";
    }
    return false;
}

void gate(const string& action) {
    cout << "\n===== NUST GATE: GUEST " << action << " =====\n";
    cout << "Enter CNIC (13 digits): ";
    string cnic = readLine();

    if (!isValidCnic(cnic)) {
        cout << "CNIC must be exactly 13 digits.\n";
        return;
    }
    int i = findGuest(cnic);
    if (i == -1) {
        cout << "You are not registered. You can't enter NUST.\n";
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
        cout << "This guest has no open entry.\n";
        return;
    }

    int v = authorise();
    if (v == -1) return;
    addBlock(action, guests[i], v);
    cout << (action == "ENTRY" ? "Welcome, " : "Goodbye, ") << guests[i].name
        << ". " << action << " recorded at " << chain.back().time << "\n";
}

void showChain() {
    if (chain.empty()) {
        cout << "\nNo records yet.\n";
        return;
    }
    for (const Block& b : chain) {
        cout << "\n--- Block " << b.index << " ---\n"
            << "Action   : " << b.action << "\n"
            << "Time     : " << b.time << "\n"
            << "Guest    : " << b.name << " (" << b.cnic << ")\n"
            << "Host CMS : " << b.cms << "\n"
            << "Prev hash: " << b.prevHash << "\n"
            << "Hash     : " << b.hash << "\n"
            << "Validator: " << VALIDATORS[findValidator(b.validator) < 0 ? 0 : findValidator(b.validator)].role << "\n"
            << "Signature: " << b.signature << "\n";
    }
}

void showVisits() {
    if (chain.size() <= 1) {
        cout << "\nNo visits yet.\n";
        return;
    }
    for (size_t i = 0; i < chain.size(); i++) {
        if (chain[i].action != "ENTRY") continue;
        string exitTime = "still inside";
        for (size_t j = i + 1; j < chain.size(); j++) {
            if (chain[j].cnic == chain[i].cnic && chain[j].action == "EXIT") {
                exitTime = chain[j].time;
                break;
            }
        }
        cout << chain[i].name << " (" << chain[i].cnic << ") | In: "
            << chain[i].time << " | Out: " << exitTime << "\n";
    }
}

void studentPortal() {
    Student s;
    cout << "\nEnter CMS: ";
    s.cms = readLine();
    cout << "Enter name: ";
    s.name = readLine();

    if (s.cms.empty() || s.name.empty()) {
        cout << "CMS and name cannot be empty.\n";
        return;
    }
    int i = loginOrRegister(s);
    if (i != -1) registerGuests(students[i].cms);
}

vector<vector<string>> readRows(const string& file) {
    vector<vector<string>> rows;
    ifstream in(file);
    string line, field;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        vector<string> row;
        stringstream ss(line);
        while (getline(ss, field, '|')) row.push_back(field);
        rows.push_back(row);
    }
    return rows;
}

void loadExtension() {
    for (auto& p : readRows(WALLET_FILE))
        if (p.size() == 3) wallets.push_back({ p[0], p[1], p[2] });
    for (auto& p : readRows(MEMPOOL_FILE))
        if (p.size() == 8) mempool.push_back({ p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7] });
    for (auto& p : readRows(BATCH_FILE))
        if (p.size() == 5) batches.push_back({ atoi(p[0].c_str()), atoi(p[1].c_str()), p[2], p[3], p[4] });
}

void saveWallets() {
    ofstream out(WALLET_FILE);
    for (const Wallet& w : wallets) out << w.address << "|" << w.cms << "|" << w.pinHash << "\n";
}

void saveMempool() {
    ofstream out(MEMPOOL_FILE);
    for (const PendingTx& t : mempool)
        out << t.id << "|" << t.address << "|" << t.cms << "|" << t.cnic << "|" << t.name
        << "|" << t.action << "|" << t.time << "|" << t.signature << "\n";
}

void saveBatches() {
    ofstream out(BATCH_FILE);
    for (const Batch& b : batches)
        out << b.first << "|" << b.last << "|" << b.prevHash << "|" << b.root << "|" << b.hash << "\n";
}

int findWalletByCms(const string& cms) {
    for (size_t i = 0; i < wallets.size(); i++)
        if (wallets[i].cms == cms) return (int)i;
    return -1;
}

void createWallet() {
    cout << "\n===== CREATE WALLET =====\nStudent CMS: ";
    string cms = readLine();
    if (findStudent(cms) == -1) {
        cout << "This CMS is not registered. Use menu option 1 first.\n";
        return;
    }
    if (findWalletByCms(cms) != -1) {
        cout << "This student already has a wallet.\n";
        return;
    }
    cout << "Choose a wallet PIN: ";
    string pin = readLine();
    if (pin.empty()) {
        cout << "PIN cannot be empty.\n";
        return;
    }
    wallets.push_back({ hashText("WALLET|" + cms), cms, hashText(pin) });
    saveWallets();
    cout << "Wallet created. Address: " << wallets.back().address << "\n";
}

string signTx(const PendingTx& t, const string& pinHash) {
    return hashText(t.id + "|" + t.address + "|" + t.cms + "|" + t.cnic + "|" +
        t.action + "|" + t.time + "|" + pinHash);
}

bool verifyTx(const PendingTx& t) {
    int w = findWalletByCms(t.cms);
    return w != -1 && wallets[w].address == t.address &&
        t.signature == signTx(t, wallets[w].pinHash);
}

void submitRequest() {
    cout << "\n===== SUBMIT GUEST REQUEST =====\nStudent CMS: ";
    string cms = readLine();
    int w = findWalletByCms(cms);
    if (w == -1) {
        cout << "No wallet for this CMS. Create one first.\n";
        return;
    }
    cout << "Wallet PIN: ";
    if (wallets[w].pinHash != hashText(readLine())) {
        cout << "Wrong wallet PIN.\n";
        return;
    }
    if (countGuestsOf(cms) == 0) {
        cout << "You have no registered guests (menu option 1).\n";
        return;
    }
    showGuestsOf(cms);
    cout << "Guest CNIC: ";
    string cnic = readLine();
    int g = isValidCnic(cnic) ? findGuest(cnic) : -1;
    if (g == -1 || guests[g].cms != cms) {
        cout << "That guest is not registered under your CMS.\n";
        return;
    }
    cout << "1. ENTRY\n2. EXIT\nChoice: ";
    string c = readLine();
    if (c != "1" && c != "2") {
        cout << "Invalid choice.\n";
        return;
    }
    string action = (c == "1") ? "ENTRY" : "EXIT";

    for (const PendingTx& p : mempool) {
        if (p.cnic == cnic) {
            cout << "This guest already has a request in the mempool.\n";
            return;
        }
    }
    bool inside = isInside(cnic);
    if ((action == "ENTRY" && inside) || (action == "EXIT" && !inside)) {
        cout << "Guest is " << (inside ? "already inside." : "not inside.") << "\n";
        return;
    }

    PendingTx t;
    t.address = wallets[w].address;
    t.cms = cms;
    t.cnic = cnic;
    t.name = guests[g].name;
    t.action = action;
    t.time = currentTime();
    t.id = "TX" + hashText(t.address + t.cnic + t.action + t.time);
    t.signature = signTx(t, wallets[w].pinHash);
    mempool.push_back(t);
    saveMempool();
    cout << "Request " << t.id << " signed and added to the mempool.\n";
}

void showMempool() {
    if (mempool.empty()) {
        cout << "\nMempool is empty.\n";
        return;
    }
    for (const PendingTx& t : mempool)
        cout << t.id << " | " << t.action << " | " << t.name << " (" << t.cnic
        << ") | Signature: " << (verifyTx(t) ? "valid" : "INVALID") << "\n";
}

string merkleRoot(int first, int last) {
    vector<string> level;
    for (int i = first; i <= last; i++) level.push_back(hashText("LEAF|" + chain[i].hash));
    while (level.size() > 1) {
        if (level.size() % 2 == 1) level.push_back(level.back());
        vector<string> next;
        for (size_t i = 0; i < level.size(); i += 2)
            next.push_back(hashText(level[i] + level[i + 1]));
        level = next;
    }
    return level.empty() ? "0" : level[0];
}

string batchHash(const Batch& b) {
    return hashText(to_string(b.first) + "|" + to_string(b.last) + "|" + b.prevHash + "|" + b.root);
}

void mineMempool() {
    cout << "\n===== MINE MEMPOOL =====\n";
    if (mempool.empty()) {
        cout << "Mempool is empty.\n";
        return;
    }
    if (!isChainValid()) {
        cout << "Records have been tampered with. Contact security.\n";
        return;
    }
    int v = authorise();
    if (v == -1) return;

    int first = (int)chain.size();
    for (const PendingTx& t : mempool) {
        int g = findGuest(t.cnic);
        bool inside = isInside(t.cnic);
        if (!verifyTx(t) || g == -1 ||
            (t.action == "ENTRY" && inside) || (t.action == "EXIT" && !inside)) {
            cout << t.id << ": rejected\n";
            continue;
        }
        addBlock(t.action, guests[g], v);
        cout << t.id << ": accepted -> block " << chain.back().index << "\n";
    }
    mempool.clear();
    saveMempool();

    if ((int)chain.size() == first) return;

    Batch b;
    b.first = first;
    b.last = (int)chain.size() - 1;
    b.prevHash = batches.empty() ? "0" : batches.back().hash;
    b.root = merkleRoot(b.first, b.last);
    b.hash = batchHash(b);
    batches.push_back(b);
    saveBatches();
    cout << "Batch " << batches.size() - 1 << " created. Merkle root: " << b.root << "\n";
}

bool verifyBatches(string& why) {
    string previous = "0";
    for (size_t i = 0; i < batches.size(); i++) {
        const Batch& b = batches[i];
        string where = "Batch " + to_string(i) + ": ";
        if (b.first < 1 || b.last < b.first || b.last >= (int)chain.size()) {
            why = where + "its blocks are missing from the chain";
            return false;
        }
        if (b.prevHash != previous || b.hash != batchHash(b)) {
            why = where + "batch data was edited";
            return false;
        }
        if (merkleRoot(b.first, b.last) != b.root) {
            why = where + "Merkle root does not match the blocks";
            return false;
        }
        previous = b.hash;
    }
    return true;
}

void showBatches() {
    if (batches.empty()) cout << "\nNo batches yet.\n";
    for (size_t i = 0; i < batches.size(); i++)
        cout << "Batch " << i << " | Blocks " << batches[i].first << "-" << batches[i].last
        << " | Merkle root: " << batches[i].root << "\n";
    string why;
    cout << (verifyBatches(why) ? "All batches are valid.\n" : "TAMPERED: " + why + "\n");
}

void tamperDemo() {
    cout << "\n===== TAMPER DEMONSTRATION =====\n(changes are made in memory only and undone)\n";
    if (chain.size() < 2) {
        cout << "Need at least one ENTRY/EXIT block first.\n";
        return;
    }
    auto status = [](bool ok) { return ok ? "valid (NOT detected!)" : "TAMPERING DETECTED"; };
    string why;

    vector<Block> saved = chain;
    cout << "\n[1] Editing the guest name in the newest block...\n";
    chain.back().name = "TAMPERED";
    cout << "    Main chain: " << status(isChainValid()) << "\n";
    chain = saved;

    if (!batches.empty()) {
        int idx = batches.back().first;
        cout << "\n[2] Editing block " << idx << " and recalculating its hash to hide it...\n";
        chain[idx].name = "TAMPERED";
        chain[idx].hash = calculateHash(chain[idx]);
        cout << "    Main chain: " << status(isChainValid()) << "\n";
        cout << "    Batches   : " << status(verifyBatches(why)) << (why.empty() ? "" : " - " + why) << "\n";
        chain = saved;

        why.clear();
        vector<Batch> savedBatches = batches;
        cout << "\n[3] Editing the Merkle root stored in the newest batch...\n";
        batches.back().root = "123456789";
        cout << "    Batches   : " << status(verifyBatches(why)) << (why.empty() ? "" : " - " + why) << "\n";
        batches = savedBatches;
    }
    else {
        cout << "\n[2][3] Skipped: mine a batch first to see the Merkle root checks.\n";
    }

    if (!mempool.empty()) {
        vector<PendingTx> savedPool = mempool;
        cout << "\n[4] Changing ENTRY <-> EXIT in a pending request...\n";
        mempool[0].action = (mempool[0].action == "ENTRY") ? "EXIT" : "ENTRY";
        cout << "    Wallet signature: " << status(verifyTx(mempool[0])) << "\n";
        mempool = savedPool;
    }
    else {
        cout << "\n[4] Skipped: leave a request in the mempool to see the signature check.\n";
    }
    cout << "\nAll data restored.\n";
}

void extensionMenu() {
    static bool loaded = false;
    if (!loaded) { loadExtension(); loaded = true; }

    while (true) {
        cout << "\n===== WALLETS / MEMPOOL / MERKLE =====\n"
            << "1. Create wallet\n"
            << "2. Submit guest entry/exit request\n"
            << "3. View mempool\n"
            << "4. Mine mempool (validator)\n"
            << "5. View and verify batches\n"
            << "6. Tamper demonstration\n"
            << "0. Back\n"
            << "Choice: ";
        string choice = readLine();

        if (choice == "1") createWallet();
        else if (choice == "2") submitRequest();
        else if (choice == "3") showMempool();
        else if (choice == "4") mineMempool();
        else if (choice == "5") showBatches();
        else if (choice == "6") tamperDemo();
        else if (choice == "0") break;
        else cout << "Invalid choice.\n";
    }
}

#include<iostream>// it include input ouput library
#include<fstream>//it reads any text file
#include<string>//it includes string libaray
#include<iomanip>//it includes the outputformatting library
#include<cctype>//it includes the character library
using namespace std;//it avoids the repetition of "std::"

//================ RULE VALUES ================
const int MAX_BATCH = 500;//most batches we can hold
const int MAX_USERS = 50;
const int MAX_TRIES = 5;//failed logins in one run
const int MAX_FAILS = 3;//failed attempts before lock
const int PASS_MIN = 8, PASS_MAX = 14;
const int USER_MIN = 3, USER_MAX = 12;
const string SPECIALS = "@#$%";
const int SHIFT = 3;//password encoding shift
const int YEAR_MIN = 25, YEAR_MAX = 30;

const int CODE_LENGTH = 17;
const int CHECK_POS = 16;
const int VACCINES = 5;
const int OPV_INDEX = 1;
const string VACCINE_NAME[VACCINES] = {"BCG","OPV","Pentavalent","Measles","Tetanus Toxoid (TT)"};  // R2.7: vaccine table (with DOSES)
const int DOSES[VACCINES] = {20,20,10,10,10};
const string MONTH_NAME[12] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};

const int FRIDGES = 6;
const int SLOTS = 12;
const int SLOT_HOURS = 2;
const double FAILED_READING = -99;
const int SENSOR_LIMIT = 4;
const double SAFE_LOW = 2.0, SAFE_HIGH = 8.0, DANGER = 12.0;
const int ROW_LIMIT = 3;//unsafe readings in a row
const double ROUND_FIX = 0.000001;//so 3.425 prints as 3.43
const int NEAR_MONTHS = 2;

const int BHUS = 5;
const int PLACES = BHUS + 1;//depot + BHUs
const int RESERVE_PERCENT = 10;
const int DEFER_DIVISOR = 5;

const int BOX_TYPES = 3;
const int BOX_SIZE[BOX_TYPES] = {50,30,5};
const string BOX_NAME[BOX_TYPES] = {"Large","Medium","Small"};
const int CALC_LIMIT = 10000;

const int VAN_CAPACITY = 90;
const double VAN_SPEED = 50;
const double STOP_HOURS = 0.25;
const double MAX_HOURS = 8;

const int UNDO_SIZE = 5;
const int LOG_SHOW = 15;

//results of decode batch in the order of checks
const int OK=0, E_FORMAT=1, E_SUPPLIER=2, E_VACCINE=3, E_MONTH=4, E_FRIDGE=5, E_CHECK=6;
const string ERROR_NAME[7] = {"OK","FORMAT","SUPPLIER","VACCINE","MONTH","FRIDGE","CHECK"};
const int FR_OK=0, FR_WARNING=1, FR_COMPROMISED=2, FR_SENSOR=3;
const string FRIDGE_STATUS[4] = {"OK","WARNING","COMPROMISED","SENSOR-FAIL"};
const int U_ADD=1, U_EDIT=2, U_DELETE=3;

//================ PROTOTYPES ================
//common
string numberText(int value);
string readLine(string prompt);
int readInt(string prompt, int low, int high);
bool fileExists(string name);
void showFile(string name);
void sortDesc(const double *value, const double *tie, int *order, int n);
//module 1 login
string encode(string text);
bool validPassword(string pass, string user);
int loadUsers(string *name, string *pass, char *role, int *fails);
void saveUsers(const string *name, const string *pass, const char *role, const int *fails, int count);
int login(string *name, string *pass, char *role, int *fails, int count, int *tries, string *typed);
void changePassword(string *pass, const string *name, int u);
int askMonth();
void manageUsers(int choice, string *name, string *pass, char *role, int *fails, int *count, string admin);
//module 2 decoder
string cleanCode(string text);
char expectedCheckLetter(string code);
int decodeBatch(string code, string *supplier, int *vaccine, int *expiry, int *fridge, char *check);
void getParts(string code, int *vaccine, int *expiry, int *fridge);
//module 3 inventory
int findCode(const string *code, int n, string key);
void insertBatch(string *&code, int *&vials, int *&day, int *n, int pos, string c, int v, int d);
void removeBatch(string *&code, int *&vials, int *&day, int *n, int pos);
void loadStock(string *&code, int *&vials, int *&day, int *n);
void saveStock(const string *code, const int *vials, const int *day, int n);
void printHeader();
void printBatch(string code, int vials, int day);
void showStock(const string *code, const int *vials, const int *day, int n);
void changeStock(int choice, string *&code, int *&vials, int *&day, int *n, string user,
                 int *uType, string *uCode, int *uVials, int *uDay, int *uPos, int *uCount);
//module 4 search
bool containsText(string code, string part);
bool matchPattern(const char *pattern, const char *text);
void searchStock(const string *code, const int *vials, const int *day, int n, int yymm, const int *fstat);
//module 5 fridges
bool loadTemps(double temp[][SLOTS], bool bad[][SLOTS]);
void repairRow(double *row, const bool *bad);
int fridgeStatus(int fridge, const double temp[][SLOTS], const bool bad[][SLOTS]);
void showFridges(const double temp[][SLOTS], const bool bad[][SLOTS], const int *fstat);
//module 6 expiry
int monthsLeft(int expiry, int yymm);
string expiryClass(int left);
bool usable(string code, int vials, int yymm, const int *fstat);
void usableTotals(const string *code, const int *vials, int n, int yymm, const int *fstat, int *good, int *held);
void showHealth(const string *code, const int *vials, int n, int yymm, const int *fstat);
//module 7 BHUs
bool loadBhus(string *bhu, int *score, int *serve);
void loadRequests(int need[][VACCINES]);
void printDemand(const string *bhu, const int need[][VACCINES], bool inVials);
void showDemand(const string *bhu, const int *score, const int *serve, const int need[][VACCINES]);
//module 8 allocation
int pickBatch(const string *code, const int *left, const int *day, int n, int vaccine, int yymm, const int *fstat);
void serveRequest(ostream &out, int asked, int vaccine, const string *code, int *stock, const int *day,
                  int n, int yymm, const int *fstat, int *avail, int *given);
void allocate(const string *code, const int *vials, const int *day, int n, int yymm, const int *fstat,
              const string *bhu, const int *serve, const int need[][VACCINES], int given[][VACCINES],
              string *planCode, int *planTake, int *planCount, int *reserve, string user, int *planMonth);
//module 9 packing
void searchBoxes(int vials, int type, int left, int *now, int *best, int *bestCount, int *bestEmpty);
void printBoxes(ostream &out, int vials);
void printBoxPlan(ostream &out, const string *bhu, const int *serve, const int given[][VACCINES]);
//module 10 routes
bool loadDistances(int dist[][PLACES]);
void findRoute(const int dist[][PLACES], const int *stops, int k, bool *used, int *path,
               int depth, int last, int km, int *bestKm, int *bestPath);
int shortestRoute(const int dist[][PLACES], const int *stops, int k, int *bestPath);
int planTrips(ostream &out, const int dist[][PLACES], const string *bhu, const int *serve,
              const int given[][VACCINES]);
bool dispatch(string *code, int *vials, int *day, int n, const string *planCode, const int *planTake,
              int planCount, const string *bhu, const int *serve, const int given[][VACCINES],
              int yymm, int *totalKm, string user);
//module 11 audit and undo
int nextSerial();
void logAction(string user, string action, string details);
void rememberChange(int type, string code, int vials, int day, int pos,
                    int *uType, string *uCode, int *uVials, int *uDay, int *uPos, int *uCount);
void undoChange(string *&code, int *&vials, int *&day, int *n, string user,
                const int *uType, const string *uCode, const int *uVials, const int *uDay,
                const int *uPos, int *uCount);
void showLog();
//module 12 report
void reportStock(ostream &out, const string *code, const int *vials, int n, int yymm,
                 const int *fstat, const int *reserve, bool planned);
void reportFill(ostream &out, const string *bhu, const int *score, const int need[][VACCINES],
                const int given[][VACCINES]);
void reportBatches(ostream &out, const string *code, const int *vials, int n);
void makeReport(const string *code, const int *vials, int n, int yymm, const int *fstat,
                const string *bhu, const int *score, const int need[][VACCINES],
                const int given[][VACCINES], const int *reserve, bool planned, int totalKm, string user);
//main menu
bool allowed(char role, int choice);
void showMenu(char role);
void stockChoice(int choice, string *&code, int *&vials, int *&day, int *n, int yymm, const int *fstat,
                 const double temp[][SLOTS], const bool bad[][SLOTS], string user,
                 int *uType, string *uCode, int *uVials, int *uDay, int *uPos, int *uCount);
void planChoice(int choice, string *code, int *vials, int *day, int n, int yymm, const int *fstat,
                const string *bhu, const int *score, const int *serve, const int need[][VACCINES],
                int given[][VACCINES], string *planCode, int *planTake, int *planCount, int *reserve,
                int *planMonth, int *totalKm, int *undoCount, string user);
void loadFridges(double temp[][SLOTS], bool bad[][SLOTS], int *fstat);
void runDepot();

int main()
{
    runDepot();
    return 0;
}

/*==========================================================
  HELPER FUNCTIONS
  ----------------------------------------------------------*/
 
string numberText(int value)
{
    string text = "";
    do
    {
        text = char('0' + value % 10) + text;
        value = value / 10;
    } while (value > 0);
    return text;
}
// reads one full line after showing the prompt
string readLine(string prompt)
{
    string line = "";
    cout << prompt;
    getline(cin, line);
    return line;
}
// asks until a whole number from low to high is typed, returns it
int readInt(string prompt, int low, int high)
{
    while (true)
    {
        string s = readLine(prompt);
        if (cin.eof()) return low;
        bool good = s.length() > 0 && s.length() < 7;  // I.3
        int value = 0;
        for (int i = 0; good && i < (int)s.length(); i++)
        {
            if (!isdigit(s[i])) good = false;
            else value = value * 10 + (s[i] - '0');
        }
        if (good && value >= low && value <= high) return value;
        cout << "Enter a number from " << low << " to " << high << endl;
    }
}
// returns true if the file can be opened
bool fileExists(string name)
{
    ifstream file(name.c_str());
    return file.good();
}
// prints a whole text file on screen
void showFile(string name)
{
    ifstream file(name.c_str());
    string line;
    while (getline(file, line))
        cout << line << endl;
}
// fills order[] with indexes, biggest value first (then biggest tie); value[] is not moved
void sortDesc(const double *value, const double *tie, int *order, int n)
{
    for (int i = 0; i < n; i++) order[i] = i;
    for (int pass = 0; pass < n - 1; pass++)
    {
        for (int i = 0; i < n - 1 - pass; i++)
        {
            int a = order[i], b = order[i + 1];
            if (value[b] > value[a] || (value[b] == value[a] && tie[b] > tie[a]))
            {
                order[i] = b;
                order[i + 1] = a;
            }
        }
    }
}

/*==========================================================
  MODULE 1: USER LOGIN AND ACCESS CONTROL
  ----------------------------------------------------------
  R1.1 read users.txt (name, encoded password, role, failed attempts)
  R1.2 passwords are encoded by moving letters and digits 3 places
  R1.3 wrong password adds 1 and is saved, locked at 3, success resets to 0
  R1.4 program closes after 5 failed tries in one run
  R1.5 password policy
  R1.6 old weak password must be changed after login
  R1.7 roles; admin adds, unlocks and lists users
  R1.8 ask the current month as YYMM
==========================================================*/
// moves letters and digits 3 places forward, returns the encoded text
string encode(string text)
{
    for (int i = 0; i < (int)text.length(); i++)  // R1.2
    {
        char c = text[i];
        if (islower(c)) text[i] = 'a' + (c - 'a' + SHIFT) % 26;
        else if (isupper(c)) text[i] = 'A' + (c - 'A' + SHIFT) % 26;
        else if (isdigit(c)) text[i] = '0' + (c - '0' + SHIFT) % 10;
    }
    return text;
}
// returns true if the password follows the policy
bool validPassword(string pass, string user)
{
    int len = pass.length();  // R1.5
    if (len < PASS_MIN || len > PASS_MAX) return false;
    bool upper = false, lower = false, digit = false, special = false;
    for (int i = 0; i < len; i++)
    {
        if (pass[i] == ' ') return false;
        if (isupper(pass[i])) upper = true;
        if (islower(pass[i])) lower = true;
        if (isdigit(pass[i])) digit = true;
        for (int j = 0; j < (int)SPECIALS.length(); j++)
            if (pass[i] == SPECIALS[j]) special = true;
    }
    if (containsText(cleanCode(pass), cleanCode(user))) return false;
    return upper && lower && digit && special;
}
// reads users.txt into the arrays, returns number of users
int loadUsers(string *name, string *pass, char *role, int *fails)
{
    ifstream file("users.txt");  // R1.1
    if (!file)
    {
        cout << "Cannot open users.txt" << endl;
        return 0;
    }
    int count = 0;
    while (count < MAX_USERS && file >> name[count] >> pass[count] >> role[count] >> fails[count])
        count++;
    return count;
}
// writes all users back to users.txt
void saveUsers(const string *name, const string *pass, const char *role, const int *fails, int count)
{
    ofstream file("users.txt");
    for (int i = 0; i < count; i++)
        file << name[i] << " " << pass[i] << " " << role[i] << " " << fails[i] << endl;
}
// returns index of the logged in user (password sent back in typed), or -1 to close
int login(string *name, string *pass, char *role, int *fails, int count, int *tries, string *typed)
{
    while (*tries < MAX_TRIES)
    {
        cout << "\n=== LOGIN (empty username to exit) ===" << endl;
        string user = readLine("Username: ");
        if (user == "" || cin.eof()) return -1;
        *typed = readLine("Password: ");
        int u = findCode(name, count, user);
        if (u >= 0 && fails[u] >= MAX_FAILS)  // R1.3: locked account
        {
            cout << "Account locked." << endl;
            logAction(user, "LOGIN-FAIL", "account locked");
        }
        else if (u >= 0 && encode(*typed) == pass[u])
        {
            fails[u] = 0;  // R1.3: reset after success
            saveUsers(name, pass, role, fails, count);
            logAction(user, "LOGIN", "success");
            cout << "Welcome " << user << endl;
            return u;
        }
        else
        {
            cout << "Login failed." << endl;
            logAction(user, "LOGIN-FAIL", "wrong username or password");
            if (u >= 0)
            {
                fails[u]++;  // R1.3: count wrong password
                saveUsers(name, pass, role, fails, count);
                cout << "Attempts left: " << MAX_FAILS - fails[u] << endl;
                if (fails[u] >= MAX_FAILS) logAction(user, "LOCKED", "too many attempts");
            }
        }
        (*tries)++;  // R1.4
    }
    cout << "Too many failed tries. Program closing." << endl;
    return -1;
}
// forces the user u to set a new valid password
void changePassword(string *pass, const string *name, int u)
{
    cout << "Your password breaks the policy. Set a new one." << endl;
    while (!cin.eof())
    {
        string p = readLine("New password: ");
        if (validPassword(p, name[u]))
        {
            pass[u] = encode(p);
            logAction(name[u], "PASSWORD-CHANGE", "forced change");
            return;
        }
        cout << "Need " << PASS_MIN << "-" << PASS_MAX << " chars, capital, small, digit, one of "
             << SPECIALS << ", no spaces, no username." << endl;
    }
}
// asks the current month until valid, returns it as YYMM
int askMonth()
{
    while (!cin.eof())  // R1.8
    {
        string s = readLine("Current month (YYMM): ");
        if (s.length() == 4 && isdigit(s[0]) && isdigit(s[1]) && isdigit(s[2]) && isdigit(s[3]))
        {
            int year = (s[0] - '0') * 10 + (s[1] - '0');
            int month = (s[2] - '0') * 10 + (s[3] - '0');
            if (year >= YEAR_MIN && year <= YEAR_MAX && month >= 1 && month <= 12)
                return year * 100 + month;
        }
        cout << "Invalid month." << endl;
    }
    return YEAR_MIN * 100 + 1;
}
// admin options: 14 add user, 15 unlock, 16 list users
void manageUsers(int choice, string *name, string *pass, char *role, int *fails, int *count, string admin)
{
    if (choice == 16)  // R1.7: list users (15 = unlock, else add)
    {
        for (int i = 0; i < *count; i++)
            cout << left << setw(14) << name[i] << "role " << role[i] << "  attempts " << fails[i] << endl;
        return;
    }
    string user = readLine("Username: ");
    int u = findCode(name, *count, user);
    if (choice == 15)
    {
        if (u < 0) { cout << "No such user." << endl; return; }
        fails[u] = 0;
        logAction(admin, "UNLOCK", user);
    }
    else
    {
        bool space = false;
        for (int i = 0; i < (int)user.length(); i++)
            if (user[i] == ' ') space = true;
        int len = user.length();
        if (u >= 0 || space || len < USER_MIN || len > USER_MAX || *count >= MAX_USERS)
        {
            cout << "Username refused (3-12 characters, no spaces, unique)." << endl;
            return;
        }
        string p = readLine("Password: ");
        string r = cleanCode(readLine("Role (A/S/V): "));
        if (!validPassword(p, user) || (r != "A" && r != "S" && r != "V"))
        {
            cout << "Weak password or wrong role." << endl;
            return;
        }
        name[*count] = user;
        pass[*count] = encode(p);
        role[*count] = r[0];
        fails[*count] = 0;
        (*count)++;
        logAction(admin, "USER-ADD", user);
    }
    saveUsers(name, pass, role, fails, *count);
    cout << "Done." << endl;
}

/*==========================================================
  MODULE 2: BATCH CODE DECODER AND VALIDATOR
  ----------------------------------------------------------
  R2.1 code has 17 characters, hyphens at positions 3, 7, 12, 15
  R2.2 supplier, vaccine number, expiry YYMM, fridge, check letter
  R2.3 check letter = sum of digits % 26
  R2.4 ignore outer spaces and use capital letters
  R2.5 report only the first error, in fixed order
  R2.6 one function returns the error and sends 5 parts by pointers
  R2.7 vaccine table is in constant arrays
==========================================================*/
// removes spaces before and after and changes small letters to capital
string cleanCode(string text)
{
    int start = 0;  // R2.4
    int end = text.length() - 1;
    while (start <= end && isspace(text[start])) start++;
    while (end >= start && isspace(text[end])) end--;
    string result = "";
    for (int i = start; i <= end; i++)
        result = result + (char) toupper(text[i]);
    return result;
}
// adds all digits before the check letter and returns the letter for sum % 26
char expectedCheckLetter(string code)
{
    int sum = 0;  // R2.3
    for (int i = 0; i < CHECK_POS; i++)
        if (isdigit(code[i]))
            sum = sum + (code[i] - '0');
    return 'A' + sum % 26;
}
// returns OK or the first error; the parts are sent back through pointers
// for an E_CHECK error, *check holds the correct letter
int decodeBatch(string code, string *supplier, int *vaccine, int *expiry, int *fridge, char *check)
{
    if ((int)code.length() != CODE_LENGTH) return E_FORMAT;  // R2.1, R2.5: FORMAT first
    if (code[3] != '-' || code[7] != '-' || code[12] != '-' || code[15] != '-') return E_FORMAT;

    // SUPPLIER
    for (int i = 0; i < 3; i++)
        if (!isupper(code[i])) return E_SUPPLIER;
    // VACCINE
    if (code[4] != 'V' || !isdigit(code[5]) || !isdigit(code[6])) return E_VACCINE;
    int vaccineNo = (code[5] - '0') * 10 + (code[6] - '0');
    if (vaccineNo < 1 || vaccineNo > VACCINES) return E_VACCINE;
    // MONTH
    for (int i = 8; i <= 11; i++)
        if (!isdigit(code[i])) return E_MONTH;
    int month = (code[10] - '0') * 10 + (code[11] - '0');
    if (month < 1 || month > 12) return E_MONTH;
    // FRIDGE
    if (code[13] != 'F' || code[14] < '1' || code[14] > '0' + FRIDGES) return E_FRIDGE;
    // CHECK
    char expected = expectedCheckLetter(code);
    if (code[CHECK_POS] != expected)
    {
        *check = expected;
        return E_CHECK;
    }
    *supplier = code.substr(0, 3);  // R2.2, R2.6: send parts back
    *vaccine = vaccineNo;
    *expiry = (code[8] - '0') * 1000 + (code[9] - '0') * 100 + month;   // YYMM
    *fridge = code[14] - '0';
    *check = code[CHECK_POS];
    return OK;
}
// gives vaccine, expiry and fridge of an already valid code
void getParts(string code, int *vaccine, int *expiry, int *fridge)
{
    string supplier;
    char check;
    decodeBatch(code, &supplier, vaccine, expiry, fridge, &check);
}

/*==========================================================
  MODULE 3: INVENTORY REGISTRY
  ----------------------------------------------------------
  R3.1 inventory.txt: count, then code, vials, received day
  R3.2 arrays made with new and freed with delete[]
  R3.3 invalid lines go to rejected.txt
  R3.4 same code twice is one batch, keep the earlier day
  R3.5 aligned stock table, 0 vials shown as EMPTY
  R3.6 add, edit, delete; arrays grow when adding
  R3.7 inventory.txt is rewritten after every change
  R3.8 every change is passed to Module 11
==========================================================*/
// returns the index of key in the array, or -1
int findCode(const string *code, int n, string key)
{
    for (int i = 0; i < n; i++)
        if (code[i] == key) return i;
    return -1;
}
// makes the arrays one larger and puts the new batch at pos
void insertBatch(string *&code, int *&vials, int *&day, int *n, int pos, string c, int v, int d)
{
    if (pos > *n) pos = *n;
    string *nc = new string[*n + 1];  // R3.6: arrays grow
    int *nv = new int[*n + 1];
    int *nd = new int[*n + 1];
    for (int i = 0, j = 0; i <= *n; i++)
    {
        if (i == pos) { nc[i] = c; nv[i] = v; nd[i] = d; }
        else { nc[i] = code[j]; nv[i] = vials[j]; nd[i] = day[j]; j++; }
    }
    delete[] code; delete[] vials; delete[] day;
    code = nc; vials = nv; day = nd;
    (*n)++;
}
// makes the arrays one smaller by removing the batch at pos
void removeBatch(string *&code, int *&vials, int *&day, int *n, int pos)
{
    string *nc = new string[*n - 1];
    int *nv = new int[*n - 1];
    int *nd = new int[*n - 1];
    for (int i = 0, j = 0; i < *n; i++)
    {
        if (i == pos) continue;
        nc[j] = code[i]; nv[j] = vials[i]; nd[j] = day[i];
        j++;
    }
    delete[] code; delete[] vials; delete[] day;
    code = nc; vials = nv; day = nd;
    (*n)--;
}
// loads inventory.txt into new arrays, bad lines go to rejected.txt
void loadStock(string *&code, int *&vials, int *&day, int *n)
{
    delete[] code; delete[] vials; delete[] day;
    code = 0; vials = 0; day = 0;
    *n = 0;
    ifstream file("inventory.txt");  // R3.1
    int lines = 0;
    if (!(file >> lines) || lines < 0) { cout << "Cannot read inventory.txt" << endl; return; }
    if (lines > MAX_BATCH) lines = MAX_BATCH;
    code = new string[lines]; vials = new int[lines]; day = new int[lines];  // R3.2
    ofstream bad("rejected.txt");  // R3.3
    int rejected = 0, v, d;
    string text;
    for (int i = 0; i < lines && file >> text >> v >> d; i++)
    {
        text = cleanCode(text);
        string supplier;
        int vaccine, expiry, fridge;
        char check = ' ';
        int result = decodeBatch(text, &supplier, &vaccine, &expiry, &fridge, &check);
        if (result != OK || v < 0 || d < 1 || d > 31)
        {
            bad << text << " " << (result != OK ? ERROR_NAME[result] : "BAD VIALS OR DAY") << endl;
            rejected++;
            continue;
        }
        int same = findCode(code, *n, text);
        if (same >= 0)  // R3.4
        {
            vials[same] += v;
            if (d < day[same]) day[same] = d;
        }
        else { code[*n] = text; vials[*n] = v; day[*n] = d; (*n)++; }
    }
    cout << *n << " batches loaded, " << rejected << " line(s) rejected." << endl;
}
// rewrites the whole inventory.txt
void saveStock(const string *code, const int *vials, const int *day, int n)
{
    ofstream file("inventory.txt");  // R3.7
    file << n << endl;
    for (int i = 0; i < n; i++)
        file << code[i] << " " << vials[i] << " " << day[i] << endl;
}
// prints the heading of the stock table
void printHeader()
{
    cout << left << setw(20) << "Code" << setw(21) << "Vaccine" << setw(8) << "Vials"
         << setw(8) << "Doses" << setw(5) << "Day" << "Fridge" << endl;
}
// prints one row of the stock table
void printBatch(string code, int vials, int day)
{
    int vaccine, expiry, fridge;
    getParts(code, &vaccine, &expiry, &fridge);
    cout << left << setw(20) << code << setw(21) << VACCINE_NAME[vaccine - 1];
    if (vials == 0) cout << setw(8) << "EMPTY";  // R3.5
    else cout << setw(8) << vials;
    cout << setw(8) << vials * DOSES[vaccine - 1] << setw(5) << day << fridge << endl;
}
// shows the whole stock
void showStock(const string *code, const int *vials, const int *day, int n)
{
    printHeader();
    for (int i = 0; i < n; i++)
        printBatch(code[i], vials[i], day[i]);
}
// choice 2 add, 3 edit vials, 4 delete
void changeStock(int choice, string *&code, int *&vials, int *&day, int *n, string user,
                 int *uType, string *uCode, int *uVials, int *uDay, int *uPos, int *uCount)
{
    string c = cleanCode(readLine("Batch code: "));
    int i = findCode(code, *n, c);
    if (choice == 2)
    {
        string supplier;
        int vaccine, expiry, fridge;
        char check = ' ';
        int result = decodeBatch(c, &supplier, &vaccine, &expiry, &fridge, &check);
        if (result != OK)
        {
            cout << "Error: " << ERROR_NAME[result];
            if (result == E_CHECK) cout << " (correct check letter is " << check << ")";
            cout << endl;
            return;
        }
        if (i >= 0 || *n >= MAX_BATCH) { cout << "Already there (use edit) or full." << endl; return; }
        int v = readInt("Vials: ", 0, 100000);
        int d = readInt("Received day: ", 1, 31);
        rememberChange(U_ADD, c, v, d, *n, uType, uCode, uVials, uDay, uPos, uCount);  // R3.8
        insertBatch(code, vials, day, n, *n, c, v, d);
        logAction(user, "ADD", c);
    }
    else if (i < 0) { cout << "Batch not found." << endl; return; }
    else if (choice == 3)
    {
        int v = readInt("New vials: ", 0, 100000);
        rememberChange(U_EDIT, c, vials[i], day[i], i, uType, uCode, uVials, uDay, uPos, uCount);
        vials[i] = v;
        logAction(user, "EDIT", c);
    }
    else
    {
        rememberChange(U_DELETE, c, vials[i], day[i], i, uType, uCode, uVials, uDay, uPos, uCount);
        removeBatch(code, vials, day, n, i);
        logAction(user, "DELETE", c);
    }
    saveStock(code, vials, day, *n);
    cout << "Saved." << endl;
}

/*==========================================================
  MODULE 4: SMART SEARCH
  ----------------------------------------------------------
  R4.1 search part of a code without find()
  R4.2 pattern with ? and *
  R4.3 pattern match is recursive
  R4.4 search by vaccine name
  R4.5 search by status
  R4.6 show matches as a table with the count
==========================================================*/
// returns true if part appears anywhere inside code
bool containsText(string code, string part)
{
    int n = code.length(), m = part.length();  // R4.1
    for (int i = 0; i + m <= n; i++)
    {
        int j = 0;
        while (j < m && code[i + j] == part[j]) j++;
        if (j == m) return true;
    }
    return false;
}
// recursive match, ? is one character and * is any number of characters
bool matchPattern(const char *pattern, const char *text)
{
    if (*pattern == '\0') return *text == '\0';
    if (*pattern == '*')
        return matchPattern(pattern + 1, text) || (*text != '\0' && matchPattern(pattern, text + 1));  // R4.2, R4.3: recursive call
    if (*text != '\0' && (*pattern == '?' || *pattern == *text))
        return matchPattern(pattern + 1, text + 1);
    return false;
}
// search by part, pattern, vaccine name or status
void searchStock(const string *code, const int *vials, const int *day, int n, int yymm, const int *fstat)
{
    int type = readInt("1 Part  2 Pattern  3 Vaccine  4 Status: ", 1, 4);
    string key = cleanCode(readLine("Search for: "));
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        int vaccine, expiry, fridge;
        getParts(code[i], &vaccine, &expiry, &fridge);
        int f = fstat[fridge - 1];
        string age = expiryClass(monthsLeft(expiry, yymm));
        string name = cleanCode(VACCINE_NAME[vaccine - 1]);
        bool hit = false;
        if (type == 1) hit = key != "" && containsText(code[i], key);
        else if (type == 2) hit = matchPattern(key.c_str(), code[i].c_str());
        else if (type == 3) hit = key == name || (key == "TT" && vaccine == VACCINES);  // R4.4
        else if (key == "EXPIRED" || key == "NEAR-EXPIRY") hit = age == key;  // R4.5
        else if (key == "OK") hit = age == "OK" && f == FR_OK && vials[i] > 0;
        else if (key == "WARNING") hit = f == FR_WARNING;
        else if (key == "COMPROMISED") hit = f >= FR_COMPROMISED;
        else if (key == "EMPTY") hit = vials[i] == 0;
        if (hit)
        {
            if (found == 0) printHeader();
            printBatch(code[i], vials[i], day[i]);
            found++;
        }
    }
    if (found == 0) cout << "Nothing matches." << endl;  // R4.6
    else cout << found << " match(es)." << endl;
}

/*==========================================================
  MODULE 5: COLD ROOM TEMPERATURE MONITOR
  ----------------------------------------------------------
  R5.1 6 fridges x 12 readings in a 2D array
  R5.2 repair failed (-99) readings
  R5.3 4 or more failed readings = SENSOR-FAIL
  R5.4 status OK, WARNING or COMPROMISED
  R5.5 min, max, average, failed count and status
  R5.6 12 character day line
  R5.7 hottest time of day
  R5.8 function giving the status of one fridge
==========================================================*/
// reads temp_log.txt, marks failed readings and repairs them
bool loadTemps(double temp[][SLOTS], bool bad[][SLOTS])
{
    ifstream file("temp_log.txt");  // R5.1
    bool good = true;
    for (int f = 0; f < FRIDGES; f++)
    {
        for (int s = 0; s < SLOTS; s++)
        {
            if (!(file >> temp[f][s])) { temp[f][s] = FAILED_READING; good = false; }
            bad[f][s] = temp[f][s] == FAILED_READING;
        }
        repairRow(temp[f], bad[f]);
    }
    if (!good) cout << "Warning: temp_log.txt is missing or incomplete." << endl;
    return good;
}
// replaces each failed reading using the nearest real readings of the same row
void repairRow(double *row, const bool *bad)
{
    for (int s = 0; s < SLOTS; s++)
    {
        if (!bad[s]) continue;  // R5.2
        int before = s - 1, after = s + 1;
        while (before >= 0 && bad[before]) before--;
        while (after < SLOTS && bad[after]) after++;
        if (before >= 0 && after < SLOTS) row[s] = (row[before] + row[after]) / 2;
        else if (before >= 0) row[s] = row[before];
        else if (after < SLOTS) row[s] = row[after];
    }
}
// returns the status of fridge number 1 to 6
int fridgeStatus(int fridge, const double temp[][SLOTS], const bool bad[][SLOTS])
{
    int fails = 0, run = 0, longest = 0;  // R5.8
    bool danger = false;
    for (int s = 0; s < SLOTS; s++)
    {
        double t = temp[fridge - 1][s];
        if (bad[fridge - 1][s]) fails++;
        if (t > DANGER) danger = true;
        if (t < SAFE_LOW || t > SAFE_HIGH) run++;
        else run = 0;
        if (run > longest) longest = run;
    }
    if (fails >= SENSOR_LIMIT) return FR_SENSOR;  // R5.3
    if (danger || longest >= ROW_LIMIT) return FR_COMPROMISED;  // R5.4
    if (longest > 0) return FR_WARNING;
    return FR_OK;
}
// shows min, max, average, day line and the hottest time
void showFridges(const double temp[][SLOTS], const bool bad[][SLOTS], const int *fstat)
{
    cout << "Fridge  Min    Max    Avg    Failed  Status        Day line" << endl << fixed << setprecision(2);  // R5.5
    for (int f = 0; f < FRIDGES; f++)
    {
        double low = temp[f][0], high = temp[f][0], sum = 0;
        int fails = 0;
        string line = "";
        for (int s = 0; s < SLOTS; s++)
        {
            double t = temp[f][s];
            if (t < low) low = t;
            if (t > high) high = t;
            sum += t;
            if (bad[f][s]) { fails++; line += 'r'; }  // R5.6
            else if (t > DANGER) line += '!';
            else if (t > SAFE_HIGH) line += '+';
            else if (t < SAFE_LOW) line += '-';
            else line += '.';
        }
        cout << left << setw(8) << f + 1 << setw(7) << low << setw(7) << high << setw(7) << sum / SLOTS + ROUND_FIX
             << setw(8) << fails << setw(14) << FRIDGE_STATUS[fstat[f]] << line << endl;
    }
    double best = -1000;  // R5.7
    int hot = 0;
    for (int s = 0; s < SLOTS; s++)
    {
        double sum = 0;
        for (int f = 0; f < FRIDGES; f++) sum += temp[f][s];
        if (sum / FRIDGES > best) { best = sum / FRIDGES; hot = s; }
    }
    cout << "Hottest time: " << right << setfill('0') << setw(2) << hot * SLOT_HOURS << setfill(' ')
         << ":00, average " << best + ROUND_FIX << left << endl;
}

/*==========================================================
  MODULE 6: EXPIRY AND STOCK HEALTH
  ----------------------------------------------------------
  R6.1 months left
  R6.2 EXPIRED, NEAR-EXPIRY or OK
  R6.3 USABLE or QUARANTINED
  R6.4 health table with first quarantine reason
  R6.5 usable and quarantined totals per vaccine
==========================================================*/
// returns months from the current month to expiry
int monthsLeft(int expiry, int yymm)
{
    return (expiry / 100 * 12 + expiry % 100) - (yymm / 100 * 12 + yymm % 100);  // R6.1
}
// returns EXPIRED, NEAR-EXPIRY or OK
string expiryClass(int left)
{
    if (left <= 0) return "EXPIRED";  // R6.2
    if (left <= NEAR_MONTHS) return "NEAR-EXPIRY";
    return "OK";
}
// returns true if the batch can be given out
bool usable(string code, int vials, int yymm, const int *fstat)
{
    int vaccine, expiry, fridge;
    getParts(code, &vaccine, &expiry, &fridge);
    return monthsLeft(expiry, yymm) > 0 && fstat[fridge - 1] < FR_COMPROMISED && vials > 0;  // R6.3
}
// adds up usable and quarantined vials of each vaccine
void usableTotals(const string *code, const int *vials, int n, int yymm, const int *fstat, int *good, int *held)
{
    for (int v = 0; v < VACCINES; v++) good[v] = held[v] = 0;
    for (int i = 0; i < n; i++)
    {
        int vaccine, expiry, fridge;
        getParts(code[i], &vaccine, &expiry, &fridge);
        if (usable(code[i], vials[i], yymm, fstat)) good[vaccine - 1] += vials[i];
        else held[vaccine - 1] += vials[i];
    }
}
// shows the batch health table and the per vaccine summary
void showHealth(const string *code, const int *vials, int n, int yymm, const int *fstat)
{
    cout << left << setw(20) << "Code" << setw(8) << "Months" << setw(13) << "Expiry"
         << setw(13) << "Fridge" << "Result" << endl;
    for (int i = 0; i < n; i++)
    {
        int vaccine, expiry, fridge;
        getParts(code[i], &vaccine, &expiry, &fridge);
        int months = monthsLeft(expiry, yymm), f = fstat[fridge - 1];
        cout << left << setw(20) << code[i] << setw(8) << months << setw(13) << expiryClass(months)
             << setw(13) << FRIDGE_STATUS[f];
        if (usable(code[i], vials[i], yymm, fstat)) cout << "USABLE" << endl;
        else
        {
            cout << "QUARANTINED: ";  // R6.4
            if (months <= 0) cout << "EXPIRED" << endl;
            else if (f == FR_COMPROMISED) cout << "COMPROMISED FRIDGE" << endl;
            else if (f == FR_SENSOR) cout << "SENSOR-FAIL" << endl;
            else cout << "EMPTY" << endl;
        }
    }
    int good[VACCINES], held[VACCINES];
    usableTotals(code, vials, n, yymm, fstat, good, held);  // R6.5
    cout << "\nVaccine              Usable vials (doses)   Quarantined vials (doses)" << endl;
    for (int v = 0; v < VACCINES; v++)
        cout << setw(21) << VACCINE_NAME[v] << good[v] << " (" << good[v] * DOSES[v] << ")\t\t\t"
             << held[v] << " (" << held[v] * DOSES[v] << ")" << endl;
}

/*==========================================================
  MODULE 7: BHU REGISTRY AND DEMAND TABLE
  ----------------------------------------------------------
  R7.1 read bhus.txt
  R7.2 priority score and serving order
  R7.3 read requests.txt and add repeated requests
  R7.4 demand in a 2D array
  R7.5 vials needed, rounded up
  R7.6 serving order and two demand tables with totals
==========================================================*/
// reads bhus.txt, works out scores and the serving order
bool loadBhus(string *bhu, int *score, int *serve)
{
    for (int i = 0; i < BHUS; i++) { bhu[i] = "?"; score[i] = 0; }
    ifstream file("bhus.txt");  // R7.1
    int index, population, days, read = 0;
    string name;
    while (file >> index >> name >> population >> days)
    {
        if (index < 1 || index > BHUS) continue;
        bhu[index - 1] = name;
        score[index - 1] = population / 1000 + 2 * days;  // R7.2
        read++;
    }
    double value[BHUS], tie[BHUS];
    for (int i = 0; i < BHUS; i++) { value[i] = score[i]; tie[i] = -i; }
    sortDesc(value, tie, serve, BHUS);
    if (read < BHUS) cout << "Warning: bhus.txt is missing or incomplete." << endl;
    return read == BHUS;
}
// reads requests.txt and adds doses into the demand table
void loadRequests(int need[][VACCINES])
{
    for (int b = 0; b < BHUS; b++)
        for (int v = 0; v < VACCINES; v++)
            need[b][v] = 0;
    ifstream file("requests.txt");  // R7.3
    if (!file) cout << "Cannot open requests.txt" << endl;
    int b, v, doses;
    while (file >> b >> v >> doses)
        if (b >= 1 && b <= BHUS && v >= 1 && v <= VACCINES && doses > 0)
            need[b - 1][v - 1] += doses;  // R7.3, R7.4
}
// prints the demand table in doses or in vials with totals
void printDemand(const string *bhu, const int need[][VACCINES], bool inVials)
{
    cout << (inVials ? "\nDemand in VIALS" : "\nDemand in DOSES") << endl << left << setw(10) << "BHU";
    for (int v = 0; v < VACCINES; v++) cout << setw(8) << "V0" + numberText(v + 1);
    cout << "Total" << endl;
    int column[VACCINES] = {0}, all = 0;
    for (int b = 0; b < BHUS; b++)
    {
        int row = 0;
        cout << setw(10) << bhu[b];
        for (int v = 0; v < VACCINES; v++)
        {
            int x = need[b][v];
            if (inVials) x = (x + DOSES[v] - 1) / DOSES[v];  // R7.5
            cout << setw(8) << x;
            row += x;
            column[v] += x;
        }
        cout << row << endl;
        all += row;
    }
    cout << setw(10) << "Total";
    for (int v = 0; v < VACCINES; v++) cout << setw(8) << column[v];
    cout << all << endl;
}
// shows serving order and both demand tables
void showDemand(const string *bhu, const int *score, const int *serve, const int need[][VACCINES])
{
    cout << "Serving order: ";  // R7.6
    for (int i = 0; i < BHUS; i++)
        cout << bhu[serve[i]] << " (" << score[serve[i]] << ")  ";
    cout << endl;
    printDemand(bhu, need, false);
    printDemand(bhu, need, true);
}

/*==========================================================
  MODULE 8: ALLOCATION ENGINE
  ----------------------------------------------------------
  R8.1 only once a month
  R8.2 keep 10% of usable vials as reserve
  R8.3 serve by priority, then vaccine number
  R8.4 FULL, STOCK-OUT, DEFERRED or PARTIAL
  R8.5 batch order: WARNING fridge, expiry, received day
  R8.6 stock is not changed, plan is kept in arrays
  R8.7 show the plan and save allocation_YYMM.txt
==========================================================*/
// returns the batch that must give first, or -1
int pickBatch(const string *code, const int *left, const int *day, int n, int vaccine, int yymm, const int *fstat)
{
    int best = -1, bestGroup = 0, bestExpiry = 0;
    for (int i = 0; i < n; i++)
    {
        int v, expiry, fridge;
        getParts(code[i], &v, &expiry, &fridge);
        if (v - 1 != vaccine || !usable(code[i], left[i], yymm, fstat)) continue;
        int group = fstat[fridge - 1] == FR_WARNING ? 0 : 1;  // R8.5
        if (best < 0 || group < bestGroup || (group == bestGroup &&
            (expiry < bestExpiry || (expiry == bestExpiry && day[i] < day[best]))))
        {
            best = i;
            bestGroup = group;
            bestExpiry = expiry;
        }
    }
    return best;
}
// decides one request, takes vials from batches and writes one row
void serveRequest(ostream &out, int asked, int vaccine, const string *code, int *stock, const int *day,
                  int n, int yymm, const int *fstat, int *avail, int *given)
{
    int need = (asked + DOSES[vaccine] - 1) / DOSES[vaccine];
    string status = "PARTIAL";
    int give = *avail;
    if (*avail >= need) { status = "FULL"; give = need; }  // R8.4
    else if (*avail <= 0) { status = "STOCK-OUT"; give = 0; }
    else if (*avail < need / DEFER_DIVISOR) { status = "DEFERRED"; give = 0; }
    *given = give;
    *avail -= give;
    out << "  " << left << setw(21) << VACCINE_NAME[vaccine] << "doses " << setw(6) << asked
        << "need " << setw(5) << need << "given " << setw(5) << give << setw(10) << status;
    while (give > 0)
    {
        int i = pickBatch(code, stock, day, n, vaccine, yymm, fstat);
        if (i < 0) break;
        int take = stock[i] < give ? stock[i] : give;
        stock[i] -= take;
        give -= take;
        out << " " << code[i] << " x" << take;
    }
    out << endl;
}
// makes the allocation plan for the month and saves it, stock is not changed
void allocate(const string *code, const int *vials, const int *day, int n, int yymm, const int *fstat,
              const string *bhu, const int *serve, const int need[][VACCINES], int given[][VACCINES],
              string *planCode, int *planTake, int *planCount, int *reserve, string user, int *planMonth)
{
    string name = "allocation_" + numberText(yymm) + ".txt";
    if (fileExists(name))  // R8.1
    {
        cout << "Allocation already done this month:" << endl;
        showFile(name);
        return;
    }
    int avail[VACCINES], held[VACCINES];
    usableTotals(code, vials, n, yymm, fstat, avail, held);
    ofstream out(name.c_str());
    out << "ALLOCATION " << yymm << "\nReserve:";
    for (int v = 0; v < VACCINES; v++)
    {
        reserve[v] = avail[v] * RESERVE_PERCENT / 100;  // R8.2
        avail[v] -= reserve[v];
        out << "  " << VACCINE_NAME[v] << " " << reserve[v];
    }
    out << endl;
    int *left = new int[n];  // R8.6: work on a copy
    for (int i = 0; i < n; i++) left[i] = vials[i];
    for (int s = 0; s < BHUS; s++)
    {
        int b = serve[s];  // R8.3
        out << bhu[b] << endl;
        for (int v = 0; v < VACCINES; v++)
        {
            given[b][v] = 0;
            if (need[b][v] > 0)
                serveRequest(out, need[b][v], v, code, left, day, n, yymm, fstat, &avail[v], &given[b][v]);
        }
    }
    for (int i = 0; i < n; i++) { planCode[i] = code[i]; planTake[i] = vials[i] - left[i]; }
    *planCount = n;
    *planMonth = yymm;
    delete[] left;
    out.close();
    showFile(name);  // R8.7
    logAction(user, "ALLOCATE", name);
}

/*==========================================================
  MODULE 9: COLD BOX PACKING
  ----------------------------------------------------------
  R9.1 box sizes 50, 30, 5
  R9.2 each BHU separately, OPV in its own boxes
  R9.3 fewest boxes, then fewest empty places
  R9.4 recursive search
  R9.5 show boxes and empty places per BHU
  R9.6 box calculator
==========================================================*/
// recursive search for fewest boxes, then fewest empty places
void searchBoxes(int vials, int type, int left, int *now, int *best, int *bestCount, int *bestEmpty)
{
    int most = left > 0 ? (left + BOX_SIZE[type] - 1) / BOX_SIZE[type] : 0;  // R9.1, R9.4
    if (type == BOX_TYPES - 1)
    {
        now[type] = most;
        int count = 0, space = 0;
        for (int i = 0; i < BOX_TYPES; i++)
        {
            count += now[i];
            space += now[i] * BOX_SIZE[i];
        }
        if (count < *bestCount || (count == *bestCount && space - vials < *bestEmpty))  // R9.3
        {
            *bestCount = count;
            *bestEmpty = space - vials;
            for (int i = 0; i < BOX_TYPES; i++) best[i] = now[i];
        }
        return;
    }
    for (int k = 0; k <= most; k++)
    {
        now[type] = k;
        searchBoxes(vials, type + 1, left - k * BOX_SIZE[type], now, best, bestCount, bestEmpty);
    }
}
// prints the best boxes for a number of vials
void printBoxes(ostream &out, int vials)
{
    int now[BOX_TYPES] = {0}, best[BOX_TYPES] = {0};
    int bestCount = 1000000, bestEmpty = 1000000;
    searchBoxes(vials, 0, vials, now, best, &bestCount, &bestEmpty);
    for (int i = 0; i < BOX_TYPES; i++)
        if (best[i] > 0) out << best[i] << " " << BOX_NAME[i] << "  ";
    out << "(empty places " << bestEmpty << ")" << endl;
}
// prints boxes of every BHU, OPV separate from the rest
void printBoxPlan(ostream &out, const string *bhu, const int *serve, const int given[][VACCINES])
{
    for (int s = 0; s < BHUS; s++)
    {
        int b = serve[s], opv = given[b][OPV_INDEX], rest = -opv;  // R9.2
        for (int v = 0; v < VACCINES; v++) rest += given[b][v];
        if (opv + rest == 0) continue;
        out << bhu[b] << endl;
        if (opv > 0) { out << "  OPV " << opv << " vials: "; printBoxes(out, opv); }  // R9.5
        if (rest > 0) { out << "  Other " << rest << " vials: "; printBoxes(out, rest); }
    }
}

/*==========================================================
  MODULE 10: TRIP AND ROUTE PLANNER
  ----------------------------------------------------------
  R10.1 distances in a 6 x 6 2D array
  R10.2 van carries 90 vials, BHUs added in priority order
  R10.3 shortest route found by recursion
  R10.4 tie goes to the higher priority BHU first
  R10.5 8 hour limit and SPECIAL VAN
  R10.6 show each trip
  R10.7 confirm dispatch, update stock, save and log
==========================================================*/
// reads the distance table
bool loadDistances(int dist[][PLACES])
{
    ifstream file("distances.txt");  // R10.1
    bool good = true;
    for (int r = 0; r < PLACES; r++)
        for (int c = 0; c < PLACES; c++)
            if (!(file >> dist[r][c])) { dist[r][c] = 0; good = false; }
    if (!good) cout << "Warning: distances.txt is missing or incomplete." << endl;
    return good;
}
// recursive: tries every order of the stops and keeps the shortest
void findRoute(const int dist[][PLACES], const int *stops, int k, bool *used, int *path,
               int depth, int last, int km, int *bestKm, int *bestPath)
{
    if (depth == k)  // R10.3
    {
        int total = km + dist[last][0];
        if (total < *bestKm)//first one found wins a tie (higher priority first)  // R10.4
        {
            *bestKm = total;
            for (int i = 0; i < k; i++) bestPath[i] = path[i];
        }
        return;
    }
    for (int i = 0; i < k; i++)
    {
        if (used[i]) continue;
        used[i] = true;
        path[depth] = stops[i];
        int next = stops[i] + 1;
        findRoute(dist, stops, k, used, path, depth + 1, next, km + dist[last][next], bestKm, bestPath);
        used[i] = false;
    }
}
// returns km of the shortest round trip and fills bestPath
int shortestRoute(const int dist[][PLACES], const int *stops, int k, int *bestPath)
{
    bool used[BHUS] = {false};
    int path[BHUS];
    int bestKm = 1000000;
    findRoute(dist, stops, k, used, path, 0, 0, 0, &bestKm, bestPath);
    return bestKm;
}
// splits BHUs into trips, prints them and returns total km
int planTrips(ostream &out, const int dist[][PLACES], const string *bhu, const int *serve,
              const int given[][VACCINES])
{
    int waiting[BHUS], load[BHUS], count = 0;
    for (int s = 0; s < BHUS; s++)
    {
        int total = 0;
        for (int v = 0; v < VACCINES; v++) total += given[serve[s]][v];
        if (total > 0) { waiting[count] = serve[s]; load[count] = total; count++; }
    }
    int start = 0, trip = 1, totalKm = 0;
    while (start < count)
    {
        int k = 1, onBoard = load[start];
        while (start + k < count && onBoard + load[start + k] <= VAN_CAPACITY)  // R10.2
            onBoard += load[start + k++];
        int route[BHUS];
        int km = shortestRoute(dist, waiting + start, k, route);
        while (k > 1 && km / VAN_SPEED + STOP_HOURS * k > MAX_HOURS)  // R10.5
        {
            onBoard -= load[start + --k];
            km = shortestRoute(dist, waiting + start, k, route);
        }
        double hours = km / VAN_SPEED + STOP_HOURS * k;
        out << "Trip " << trip++ << ": Depot";  // R10.6
        for (int i = 0; i < k; i++) out << " -> " << bhu[route[i]];
        out << " -> Depot | vials " << onBoard << " | km " << km << " | hours "
            << fixed << setprecision(2) << hours;
        if (hours > MAX_HOURS) out << " | SPECIAL VAN";
        if (onBoard > VAN_CAPACITY) out << " | OVER CAPACITY";
        out << endl;
        totalKm += km;
        start += k;
    }
    return totalKm;
}
// after confirmation takes vials from stock and writes the dispatch file
bool dispatch(string *code, int *vials, int *day, int n, const string *planCode, const int *planTake,
              int planCount, const string *bhu, const int *serve, const int given[][VACCINES],
              int yymm, int *totalKm, string user)
{
    int dist[PLACES][PLACES];
    if (!loadDistances(dist)) return false;
    *totalKm = planTrips(cout, dist, bhu, serve, given);
    string name = "dispatch_" + numberText(yymm) + ".txt";
    if (fileExists(name)) { cout << "Already dispatched this month." << endl; return false; }
    if (cleanCode(readLine("Confirm dispatch (y/n): ")) != "Y") return false;  // R10.7
    for (int p = 0; p < planCount; p++)//first check that all planned vials are still there
    {
        int i = findCode(code, n, planCode[p]);
        if (planTake[p] > 0 && (i < 0 || vials[i] < planTake[p]))
        {
            cout << "Stock changed after allocation, cannot dispatch." << endl;
            return false;
        }
    }
    for (int p = 0; p < planCount; p++)
        if (planTake[p] > 0) vials[findCode(code, n, planCode[p])] -= planTake[p];
    saveStock(code, vials, day, n);
    ofstream out(name.c_str());
    out << "DISPATCH " << yymm << "\nBOXES" << endl;
    printBoxPlan(out, bhu, serve, given);
    out << "TRIPS" << endl;
    planTrips(out, dist, bhu, serve, given);
    logAction(user, "DISPATCH", name);
    cout << "Dispatched." << endl;
    return true;
}

/*==========================================================
  MODULE 11: AUDIT TRAIL AND UNDO
  ----------------------------------------------------------
  R11.1 one log line per action
  R11.2 serial continues after restart
  R11.3 action names
  R11.4 undo the last 5 stock changes
  R11.5 admin sees the last 15 lines
==========================================================*/
// returns the serial number after the last line of the log
int nextSerial()
{
    ifstream file("audit_log.txt");  // R11.2
    string line;
    int last = 0;
    while (getline(file, line))
    {
        if (line.length() < 2 || line[0] != 'T') continue;
        int value = 0;
        for (int i = 1; i < (int)line.length() && isdigit(line[i]); i++)
            value = value * 10 + (line[i] - '0');
        last = value;
    }
    return last + 1;
}
// adds one line to audit_log.txt
void logAction(string user, string action, string details)
{
    int serial = nextSerial();
    ofstream file("audit_log.txt", ios::app);
    file << "T" << setfill('0') << setw(4) << serial << "|" << user << "|" << action << "|" << details << endl;  // R11.1, R11.3: action name is passed in
}
// keeps the last 5 stock changes
void rememberChange(int type, string code, int vials, int day, int pos,
                    int *uType, string *uCode, int *uVials, int *uDay, int *uPos, int *uCount)
{
    if (*uCount == UNDO_SIZE)//forget the oldest  // R11.4
    {
        for (int i = 0; i < UNDO_SIZE - 1; i++)
        {
            uType[i] = uType[i + 1]; uCode[i] = uCode[i + 1]; uVials[i] = uVials[i + 1];
            uDay[i] = uDay[i + 1]; uPos[i] = uPos[i + 1];
        }
        (*uCount)--;
    }
    int k = (*uCount)++;
    uType[k] = type; uCode[k] = code; uVials[k] = vials; uDay[k] = day; uPos[k] = pos;
}
// reverses the newest stock change
void undoChange(string *&code, int *&vials, int *&day, int *n, string user,
                const int *uType, const string *uCode, const int *uVials, const int *uDay,
                const int *uPos, int *uCount)
{
    if (*uCount == 0) { cout << "Nothing to undo." << endl; return; }
    int k = --(*uCount);
    int i = findCode(code, *n, uCode[k]);
    if (uType[k] == U_DELETE) insertBatch(code, vials, day, n, uPos[k], uCode[k], uVials[k], uDay[k]);
    else if (i < 0) return;
    else if (uType[k] == U_ADD) removeBatch(code, vials, day, n, i);
    else vials[i] = uVials[k];
    saveStock(code, vials, day, *n);
    logAction(user, "UNDO", uCode[k]);
    cout << "Undone: " << uCode[k] << endl;
}
// shows the last 15 lines of the log, oldest first
void showLog()
{
    ifstream file("audit_log.txt");
    string last[LOG_SHOW], line;  // R11.5
    int count = 0;
    while (getline(file, line))
        last[count++ % LOG_SHOW] = line;
    int first = count > LOG_SHOW ? count - LOG_SHOW : 0;
    for (int i = first; i < count; i++)
        cout << last[i % LOG_SHOW] << endl;
}

/*==========================================================
  MODULE 12: REPORTS AND RANKINGS
  ----------------------------------------------------------
  R12.1 save report_YYMM.txt and show it
  R12.2 usable, reserved and quarantined per vaccine
  R12.3 fridge status
  R12.4 BHUs ranked by fill rate
  R12.5 total km driven
  R12.6 batches ranked by doses
  R12.7 rank indexes, original arrays do not move
==========================================================*/
// report parts 1 and 2: vaccine totals and fridge status
void reportStock(ostream &out, const string *code, const int *vials, int n, int yymm,
                 const int *fstat, const int *reserve, bool planned)
{
    int good[VACCINES], held[VACCINES];
    usableTotals(code, vials, n, yymm, fstat, good, held);
    out << "PART 1: vials (doses)" << endl;  // R12.2
    for (int v = 0; v < VACCINES; v++)
    {
        int r = planned ? reserve[v] : good[v] * RESERVE_PERCENT / 100;
        out << left << setw(21) << VACCINE_NAME[v]
            << "usable " << good[v] << " (" << good[v] * DOSES[v] << ")  reserved "
            << r << " (" << r * DOSES[v] << ")  quarantined "
            << held[v] << " (" << held[v] * DOSES[v] << ")" << endl;
    }
    out << "PART 2: fridges" << endl;  // R12.3
    for (int f = 0; f < FRIDGES; f++)
        out << "Fridge " << f + 1 << ": " << FRIDGE_STATUS[fstat[f]] << endl;
}
// report part 3: BHUs ranked by fill rate
void reportFill(ostream &out, const string *bhu, const int *score, const int need[][VACCINES],
                const int given[][VACCINES])
{
    double rate[BHUS], tie[BHUS];
    int order[BHUS];
    for (int b = 0; b < BHUS; b++)
    {
        int needed = 0, got = 0;
        for (int v = 0; v < VACCINES; v++)
        {
            needed += (need[b][v] + DOSES[v] - 1) / DOSES[v];
            got += given[b][v];
        }
        rate[b] = needed > 0 ? got * 100.0 / needed : 0;
        tie[b] = score[b];
    }
    sortDesc(rate, tie, order, BHUS);  // R12.4
    out << "PART 3: fill rate" << endl << fixed << setprecision(2);
    for (int i = 0; i < BHUS; i++)
        out << left << setw(10) << bhu[order[i]] << rate[order[i]] << "%" << endl;
}
// report part 5: batches ranked by doses held (arrays are not moved)
void reportBatches(ostream &out, const string *code, const int *vials, int n)
{
    double *doses = new double[n];
    double *tie = new double[n];
    int *order = new int[n];
    for (int i = 0; i < n; i++)
    {
        int vaccine, expiry, fridge;
        getParts(code[i], &vaccine, &expiry, &fridge);
        doses[i] = vials[i] * DOSES[vaccine - 1];
        tie[i] = 0;
    }
    sortDesc(doses, tie, order, n);  // R12.6, R12.7
    out << "PART 5: batches by doses" << endl;
    for (int i = 0; i < n; i++)
        out << code[order[i]] << "  " << (int)doses[order[i]] << endl;
    delete[] doses; delete[] tie; delete[] order;
}
// writes report_YYMM.txt and shows it
void makeReport(const string *code, const int *vials, int n, int yymm, const int *fstat,
                const string *bhu, const int *score, const int need[][VACCINES],
                const int given[][VACCINES], const int *reserve, bool planned, int totalKm, string user)
{
    string name = "report_" + numberText(yymm) + ".txt";
    ofstream out(name.c_str());  // R12.1
    out << "MONTHLY REPORT " << yymm << endl;
    if (!planned) out << "(no allocation made in this run)" << endl;
    reportStock(out, code, vials, n, yymm, fstat, reserve, planned);
    reportFill(out, bhu, score, need, given);
    out << "PART 4: total km driven " << totalKm << endl;  // R12.5
    reportBatches(out, code, vials, n);
    out.close();
    showFile(name);
    logAction(user, "REPORT", name);
}

/*==========================================================
  MAIN MENU AND INTEGRATION
  ----------------------------------------------------------
  I.1 show only the options of the role
  I.2 menu runs until logout, then login screen again
  I.3 letters or empty line do not crash the program
  I.4 data is passed by parameters, no global variables
  I.5 every module works from the menu
  I.6 a full month can be run in one sitting
==========================================================*/
// Viewer: search and report. Storekeeper: all except users. Admin: everything
bool allowed(char role, int choice)
{
    if (choice == 0) return true;  // I.1
    if (role == 'V') return choice == 5 || choice == 12;
    if (role == 'S') return choice <= 13;
    return true;
}
// prints only the options of this role
void showMenu(char role)
{
    const string ITEM[17] = {"Logout", "Show stock", "Add batch", "Edit vials", "Delete batch",
        "Search", "Fridge monitor", "Stock health", "BHU demand", "Allocate", "Box plan and calculator",
        "Trips and dispatch", "Monthly report", "Undo", "Add user", "Unlock user", "List users"};
    cout << "\n=== MENU ===" << endl;
    for (int i = 0; i < 17; i++)
        if (allowed(role, i)) cout << setw(3) << right << i << ". " << ITEM[i] << endl;
    if (role == 'A') cout << " 17. View log" << endl;
    cout << left;
}
// menu choices 1 to 7: stock, search, fridges and health
void stockChoice(int choice, string *&code, int *&vials, int *&day, int *n, int yymm, const int *fstat,
                 const double temp[][SLOTS], const bool bad[][SLOTS], string user,
                 int *uType, string *uCode, int *uVials, int *uDay, int *uPos, int *uCount)
{
    if (choice == 1) showStock(code, vials, day, *n);
    else if (choice >= 2 && choice <= 4)
        changeStock(choice, code, vials, day, n, user, uType, uCode, uVials, uDay, uPos, uCount);
    else if (choice == 5) searchStock(code, vials, day, *n, yymm, fstat);
    else if (choice == 6) showFridges(temp, bad, fstat);
    else if (choice == 7) showHealth(code, vials, *n, yymm, fstat);
}
// menu choices 8 to 12: demand, allocation, packing, trips and report
void planChoice(int choice, string *code, int *vials, int *day, int n, int yymm, const int *fstat,
                const string *bhu, const int *score, const int *serve, const int need[][VACCINES],
                int given[][VACCINES], string *planCode, int *planTake, int *planCount, int *reserve,
                int *planMonth, int *totalKm, int *undoCount, string user)
{
    bool planned = *planMonth == yymm;
    if (choice == 8) showDemand(bhu, score, serve, need);
    else if (choice == 9)
        allocate(code, vials, day, n, yymm, fstat, bhu, serve, need, given,
                 planCode, planTake, planCount, reserve, user, planMonth);
    else if (choice == 10)
    {
        if (planned) printBoxPlan(cout, bhu, serve, given);
        else cout << "Run allocation first for the box plan." << endl;
        printBoxes(cout, readInt("Calculator, vials: ", 1, CALC_LIMIT));  // R9.6
    }
    else if (choice == 11 && !planned) cout << "Run allocation first." << endl;
    else if (choice == 11)
    {
        int km = 0;
        if (dispatch(code, vials, day, n, planCode, planTake, *planCount, bhu, serve, given,
                     yymm, &km, user)) { *totalKm = km; *undoCount = 0; }
    }
    else if (choice == 12)
        makeReport(code, vials, n, yymm, fstat, bhu, score, need, given, reserve,
                   planned, *totalKm, user);
}
// loads fridge readings and gives the status of every fridge
void loadFridges(double temp[][SLOTS], bool bad[][SLOTS], int *fstat)
{
    bool good = loadTemps(temp, bad);
    for (int f = 0; f < FRIDGES; f++)//no readings means the fridge is not safe
        fstat[f] = good ? fridgeStatus(f + 1, temp, bad) : FR_SENSOR;
}
// holds all data, runs the login and menu loop
void runDepot()
{
    string uname[MAX_USERS], pass[MAX_USERS], bhu[BHUS], planCode[MAX_BATCH], uCode[UNDO_SIZE], typed;  // I.4: all data is local
    char role[MAX_USERS];
    int fails[MAX_USERS], score[BHUS], serve[BHUS], need[BHUS][VACCINES], given[BHUS][VACCINES] = {0};
    int planTake[MAX_BATCH], reserve[VACCINES] = {0}, fstat[FRIDGES];
    int uType[UNDO_SIZE], uVials[UNDO_SIZE], uDay[UNDO_SIZE], uPos[UNDO_SIZE];
    double temp[FRIDGES][SLOTS];
    bool bad[FRIDGES][SLOTS];
    string *code = 0;
    int *vials = 0, *day = 0;
    int n = 0, tries = 0, planCount = 0, planMonth = 0, totalKm = 0;

    int users = loadUsers(uname, pass, role, fails);
    while (users > 0 && !cin.eof())  // I.2, I.6
    {
        int u = login(uname, pass, role, fails, users, &tries, &typed);
        if (u < 0) break;
        if (!validPassword(typed, uname[u]))//old weak password must be changed  // R1.6
        {
            changePassword(pass, uname, u);
            saveUsers(uname, pass, role, fails, users);
        }
        int yymm = askMonth();
        loadStock(code, vials, day, &n);
        loadFridges(temp, bad, fstat);
        loadBhus(bhu, score, serve);
        loadRequests(need);
        if (planMonth != yymm)//forget the plan of another month
        {
            totalKm = 0;
            for (int b = 0; b < BHUS; b++)
                for (int v = 0; v < VACCINES; v++) given[b][v] = 0;
        }
        int undoCount = 0, choice = -1;
        while (choice != 0 && !cin.eof())
        {
            showMenu(role[u]);
            choice = readInt("Choice: ", 0, 17);
            if (!allowed(role[u], choice)) cout << "Not allowed." << endl;
            else if (choice >= 1 && choice <= 7)
                stockChoice(choice, code, vials, day, &n, yymm, fstat, temp, bad, uname[u],  // I.5
                            uType, uCode, uVials, uDay, uPos, &undoCount);
            else if (choice >= 8 && choice <= 12)
                planChoice(choice, code, vials, day, n, yymm, fstat, bhu, score, serve, need, given,
                           planCode, planTake, &planCount, reserve, &planMonth, &totalKm, &undoCount, uname[u]);
            else if (choice == 13)
                undoChange(code, vials, day, &n, uname[u], uType, uCode, uVials, uDay, uPos, &undoCount);
            else if (choice >= 14 && choice <= 16)
                manageUsers(choice, uname, pass, role, fails, &users, uname[u]);
            else if (choice == 17) showLog();
        }
    }
    delete[] code; delete[] vials; delete[] day;
}

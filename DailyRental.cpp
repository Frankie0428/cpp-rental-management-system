// dailyRentalTotals.cpp -- Compute & report daily rental totals using functions
// CSIS 111-B01
// Jay F. Caraballo
// Sources: none (original work)

// Include statements
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
using namespace std;

// --------------------------- Data types ---------------------------
struct RentalRow {
    string name;         // customer name
    int    room = 0;     // room number
    double rate = 0.0;   // rate per day
    int    days = 0;     // number of days
    bool   paid = false; // Y/N
    string method;       // CASH, CC, PAYPAL, CHECK

    // computed per-customer values
    double subtotal = 0.0;  // rate * days
    double tax = 0.0;       // subtotal * taxRate
    double ccFee = 0.0;     // ccUseCharge if method == CC
    double total = 0.0;     // subtotal + tax + ccFee
};

struct Totals {
    int    countCustomers = 0;
    int    countPaid = 0;
    int    countUnpaid = 0;
    double dayTotal = 0.0;
    double totalTax = 0.0;
    double viaCash = 0.0;
    double viaCC = 0.0;
    double viaPaypal = 0.0;
    double viaCheck = 0.0;
};

// --------------------------- Function prototypes ---------------------------
string  promptForFilename();
bool    loadFile(const string& filename, double& taxPercent, double& ccUseCharge, vector<RentalRow>& rows);
void    calculateAll(vector<RentalRow>& rows, double taxPercent, double ccUseCharge, Totals& totals);
void    displayAndSave(const vector<RentalRow>& rows, const Totals& totals, const string& outfile = "dailyTotals.txt");

// Helpers (keep main clean; ok to have >3 functions)
static inline string trim(const string& s);
bool    parseCustomerCSV(const string& line, RentalRow& out);

// --------------------------- main ---------------------------
int main() {
    cout << "Jay F. Caraballo -- Lab 5 (User-Defined Functions)" << endl << endl;

    // Variables
    double taxPercent = 0.0;    // e.g., 6.0 means 6%
    double ccUseCharge = 0.0;   // flat $ added when method == CC
    vector<RentalRow> rows;
    Totals totals;

    // Program logic
    string filename = promptForFilename();
    if (!loadFile(filename, taxPercent, ccUseCharge, rows)) {
        cerr << "Error: Could not read data. Program will exit." << endl;
        return 1;
    }

    calculateAll(rows, taxPercent, ccUseCharge, totals);
    displayAndSave(rows, totals);

    // Closing program statements
    system("pause");
    return 0;
}

// --------------------------- Function definitions ---------------------------

// Ask the user for the rental data filename (value-returning function)
string promptForFilename() {
    string fname;
    cout << "Enter rental data filename: ";
    getline(cin, fname);
    fname = trim(fname);
    return fname;
}

// Read variables + all rows from a single file
bool loadFile(const string& filename, double& taxPercent, double& ccUseCharge, vector<RentalRow>& rows) {
    ifstream in(filename);
    if (!in) {
        cerr << "Could not open file: " << filename << endl;
        return false;
    }

    // Read first non-empty, non-comment line for tax and cc fee
    string line;
    while (getline(in, line)) {
        string t = trim(line);
        if (t.empty() || t[0] == '#') continue;
        istringstream vars(t);
        if (!(vars >> taxPercent >> ccUseCharge)) {
            cerr << "Invalid variables line. Expect: <taxPercent> <ccUseCharge>" << endl;
            return false;
        }
        break;
    }

    // Read remaining CSV rows
    while (getline(in, line)) {
        string t = trim(line);
        if (t.empty() || t[0] == '#') continue;
        RentalRow r;
        if (!parseCustomerCSV(t, r)) {
            cerr << "Skipping malformed row: " << t << endl;
            continue; // robust: keep going
        }
        rows.push_back(r);
    }

    if (rows.empty()) {
        cerr << "No customer rows found." << endl;
        return false;
    }
    return true;
}

// Compute per-customer fields and roll up totals
void calculateAll(vector<RentalRow>& rows, double taxPercent, double ccUseCharge, Totals& totals) {
    totals = Totals{}; // reset
    const double taxRate = taxPercent / 100.0;

    for (auto& r : rows) {
        r.subtotal = r.rate * r.days;
        r.tax = r.subtotal * taxRate;
        r.ccFee = (r.method == "CC") ? ccUseCharge : 0.0;
        r.total = r.subtotal + r.tax + r.ccFee;

        totals.countCustomers++;
        if (r.paid) totals.countPaid++; else totals.countUnpaid++;
        totals.totalTax += r.tax;
        // Only include in "dayTotal" the grand totals regardless of paid status,
        // but you can change this if your instructor wants only paid counted.
        totals.dayTotal += r.total;

        if (r.method == "CASH") totals.viaCash += r.total;
        else if (r.method == "CC") totals.viaCC += r.total;
        else if (r.method == "PAYPAL") totals.viaPaypal += r.total;
        else if (r.method == "CHECK") totals.viaCheck += r.total;
    }
}

// Print a nice table and also save to dailyTotals.txt
void displayAndSave(const vector<RentalRow>& rows, const Totals& totals, const string& outfile) {
    ofstream out(outfile);
    if (!out) cerr << "Warning: could not open " << outfile << " for writing.\n";

    auto printHeader = [&](ostream& os) {
        os << left
            << setw(18) << "customer"
            << setw(8) << "room#"
            << right
            << setw(10) << "rate"
            << setw(6) << "days"
            << setw(12) << "subtotal"
            << setw(10) << "tax"
            << setw(8) << "ccFee"
            << setw(12) << "total"
            << "   " << left << setw(5) << "paid"
            << setw(8) << "method"
            << "\n";
        os << string(18 + 8 + 10 + 6 + 12 + 10 + 8 + 12 + 3 + 5 + 8, '-') << "\n";
        };

    cout.setf(ios::fixed); cout << setprecision(2);
    if (out) { out.setf(ios::fixed); out << setprecision(2); }

    // header
    printHeader(cout);
    if (out) printHeader(out);

    // rows
    for (const auto& r : rows) {
        auto printRow = [&](ostream& os) {
            os << left << setw(18) << r.name.substr(0, 18)
                << setw(8) << r.room
                << right << setw(10) << r.rate
                << setw(6) << r.days
                << setw(12) << r.subtotal
                << setw(10) << r.tax
                << setw(8) << r.ccFee
                << setw(12) << r.total
                << "   " << left << setw(5) << (r.paid ? "Y" : "N")
                << setw(8) << r.method
                << "\n";
            };
        printRow(cout);
        if (out) printRow(out);
    }

    // totals
    auto printTotals = [&](ostream& os) {
        os << "\nTotals\n";
        os << "---------------------------------------------\n";
        os << "Customers: " << totals.countCustomers
            << " (Paid: " << totals.countPaid
            << ", Not Paid: " << totals.countUnpaid << ")\n";
        os << "Total Tax Received: $" << totals.totalTax << "\n";
        os << "Day Total: $" << totals.dayTotal << "\n";
        os << "  via Cash:   $" << totals.viaCash << "\n";
        os << "  via CC:     $" << totals.viaCC << "\n";
        os << "  via PayPal: $" << totals.viaPaypal << "\n";
        os << "  via Check:  $" << totals.viaCheck << "\n";
        };

    printTotals(cout);
    if (out) { printTotals(out); out.close(); cout << "\nSaved report to " << outfile << "\n"; }
}

// --------------------------- Helpers ---------------------------

// trim whitespace on both sides
static inline string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Parse CSV line: name,room,rate,days,paid(Y/N),method
bool parseCustomerCSV(const string& line, RentalRow& out) {
    vector<string> parts;
    parts.reserve(6);
    string token;
    bool inQuotes = false;

    // simple CSV (supports quotes around name if needed)
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '\"') {
            inQuotes = !inQuotes;
        }
        else if (c == ',' && !inQuotes) {
            parts.push_back(trim(token));
            token.clear();
        }
        else {
            token.push_back(c);
        }
    }
    parts.push_back(trim(token));

    if (parts.size() != 6) return false;

    out.name = parts[0];
    try {
        out.room = stoi(parts[1]);
        out.rate = stod(parts[2]);
        out.days = stoi(parts[3]);
    }
    catch (...) { return false; }

    if (parts[4].empty()) return false;
    char yn = static_cast<char>(toupper(parts[4][0]));
    if (yn != 'Y' && yn != 'N') return false;
    out.paid = (yn == 'Y');

    string m = parts[5];
    for (auto& ch : m) ch = toupper(ch);
    if (m != "CASH" && m != "CC" && m != "PAYPAL" && m != "CHECK") return false;
    out.method = m;

    return true;
}

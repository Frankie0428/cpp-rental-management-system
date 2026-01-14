# C++ Rental Management System

A comprehensive rental property management application demonstrating user-defined functions and modular programming.

## Overview

This program processes daily rental transactions, calculating totals with tax and credit card fees, while demonstrating proper function decomposition and data structure usage. It reads rental data from CSV files and generates detailed reports.

## Features

- **Modular Function Design:** Multiple specialized functions for each task
- **Custom Data Structures:** `RentalRow` and `Totals` structs
- **CSV File Parsing:** Handles quoted fields and multiple delimiters
- **Multiple Payment Methods:** CASH, CC, PAYPAL, CHECK
- **Credit Card Fee Processing:** Automatic CC surcharge calculation
- **Dual Output:** Console display and file report generation

## Technical Skills Demonstrated

- **Language:** C++
- **Data Structures:**
  - `struct RentalRow` - Customer rental details
  - `struct Totals` - Aggregated statistics
  - `vector<RentalRow>` - Dynamic array of records
- **Functions:** Value-returning, void, and reference parameters
- **File I/O:** CSV parsing with robust error handling
- **Algorithms:** Data aggregation and categorization

## Function Architecture

```cpp
// Function prototypes demonstrating modular design
string  promptForFilename();                    // User input
bool    loadFile(const string& filename, ...); // File parsing
void    calculateAll(vector<RentalRow>& rows, ...); // Business logic
void    displayAndSave(...);                   // Output formatting

// Helper functions
string trim(const string& s);
bool parseCustomerCSV(const string& line, RentalRow& out);
```

## Data Structures

```cpp
struct RentalRow {
    string name;         // Customer name
    int    room;         // Room number
    double rate;         // Rate per day
    int    days;         // Number of days
    bool   paid;         // Payment status
    string method;       // Payment method
    double subtotal, tax, ccFee, total;  // Calculated fields
};

struct Totals {
    int countCustomers, countPaid, countUnpaid;
    double dayTotal, totalTax;
    double viaCash, viaCC, viaPaypal, viaCheck;
};
```

## Sample Output

```
customer          room#     rate  days    subtotal       tax   ccFee       total   paid  method
------------------------------------------------------------------------------------------
John Smith        101    $150.00     3      $450.00    $27.00   $0.00     $477.00   Y     CASH
Jane Doe          102    $200.00     2      $400.00    $24.00   $5.00     $429.00   N     CC

Totals
---------------------------------------------
Customers: 2 (Paid: 1, Not Paid: 1)
Total Tax Received: $51.00
Day Total: $906.00
  via Cash:   $477.00
  via CC:     $429.00
```

## How to Compile and Run

```bash
g++ -o rental DailyRental.cpp
./rental
```

## Files Included

- `DailyRental.cpp` - Main program source code
- `rentalData.txt` - Sample rental transaction data

## Output Files Generated

- `dailyTotals.txt` - Complete daily report

## Author

**Jay F. Caraballo**

## Course

CSIS 111 - Introduction to Programming (C++)

#include "banking.h"

// Returns "Savings" or "Current" string for account type integer
string accountTypeName(int type)
{
    return (type == SAVINGS) ? "Savings" : "Current";  // Map enum to readable string
}

// Generates a unique 6-digit account number using current time + rand
int generateAccNumber()
{
    srand((unsigned int)time(0));       // Seed random with current time
    return 100000 + (rand() % 900000);  // Range: 100000 to 999999
}

// Prints a formatted display of all fields in an Account struct
void displayAccountDetails(Account &acc)
{
    cout << "\n  ----------------------------------------\n";
    cout << "  Account Number : " << acc.accNumber                    << "\n";  // Unique ID
    cout << "  Holder Name    : " << acc.holderName                   << "\n";  // Owner name
    cout << "  Phone          : " << acc.phone                        << "\n";  // Contact
    cout << "  Account Type   : " << accountTypeName(acc.accountType) << "\n";  // Type label
    cout << "  Balance        : Rs. " << fixed << setprecision(2)
         << acc.balance                                                << "\n";  // Formatted balance
    cout << "  Created On     : " << acc.createdDate                  << "\n";  // Creation date
    cout << "  ----------------------------------------\n";
}

// Reads a single account record matching accNo from the binary data file
bool readAccount(int accNo, Account &acc)
{
    ifstream fin(DATA_FILE, ios::binary);  // Open file in binary read mode
    if (!fin)
        return false;                      // File doesn't exist yet

    while (fin.read((char*)&acc, sizeof(Account)))  // Read one record at a time
    {
        if (acc.accNumber == accNo)        // Match found by account number
        {
            fin.close();
            return true;                   // Return success with acc populated
        }
    }
    fin.close();
    return false;                          // Account not found in file
}

// Writes or updates an account record in the binary data file
bool writeAccount(Account &acc)
{
    fstream file(DATA_FILE, ios::binary | ios::in | ios::out);  // Open for read+write

    if (!file)  // File doesn't exist — create it fresh
    {
        ofstream fout(DATA_FILE, ios::binary);  // Create new binary file
        fout.write((char*)&acc, sizeof(Account));  // Write first record
        fout.close();
        return true;
    }

    Account temp;                          // Temp holder for reading existing records
    bool    updated = false;              // Flag to track if record was updated

    while (file.read((char*)&temp, sizeof(Account)))  // Scan existing records
    {
        if (temp.accNumber == acc.accNumber)  // Found existing record to update
        {
            file.seekp(-(int)sizeof(Account), ios::cur);      // Move back one record
            file.write((char*)&acc, sizeof(Account));         // Overwrite with new data
            updated = true;
            break;
        }
    }

    if (!updated)  // Account is new — append it at end of file
    {
        file.clear();                                  // Clear any EOF flags
        file.seekp(0, ios::end);                       // Seek to end of file
        file.write((char*)&acc, sizeof(Account));      // Append new record
    }

    file.close();
    return true;
}

// Creates a new bank account by collecting user input and saving to file
void createAccount()
{
    Account acc;                              // New account object
    acc.accNumber = generateAccNumber();      // Auto-generate unique account number

    cout << "\n  Enter Holder Name  : ";
    cin.ignore();                             // Clear leftover newline from input buffer
    cin.getline(acc.holderName, MAX_NAME);    // Read full name with spaces

    cout << "  Enter Phone Number : ";
    cin.getline(acc.phone, MAX_PHONE);        // Read phone number

    cout << "  Account Type (1=Savings / 2=Current) : ";
    cin >> acc.accountType;                   // Read account type selection

    cout << "  Initial Deposit (Rs.) : ";
    cin >> acc.balance;                       // Read opening balance

    // Get and store current date as creation date
    time_t now = time(0);                     // Get current time
    tm    *ltm = localtime(&now);             // Convert to local time struct
    // Format date as DD/MM/YYYY into fixed 20-byte buffer safely
    string dateStr = to_string(ltm->tm_mday) + "/" +
                     to_string(ltm->tm_mon + 1) + "/" +
                     to_string(ltm->tm_year + 1900);
    strncpy(acc.createdDate, dateStr.c_str(), sizeof(acc.createdDate) - 1);
    acc.createdDate[sizeof(acc.createdDate) - 1] = '\0';  // Ensure null termination

    writeAccount(acc);  // Save new account to file

    cout << "\n  [SUCCESS] Account Created!\n";
    cout << "  Your Account Number : " << acc.accNumber << "\n";  // Show generated acc number
}

// Deposits a specified amount into an existing account
void depositAmount()
{
    int    accNo;    // Account number to deposit into
    double amount;   // Amount to deposit

    cout << "\n  Enter Account Number : ";
    cin  >> accNo;

    Account acc;
    if (!readAccount(accNo, acc))  // Fetch account from file
    {
        cout << "  [ERROR] Account not found.\n";
        return;
    }

    cout << "  Enter Amount to Deposit (Rs.) : ";
    cin  >> amount;

    if (amount <= 0)  // Validate deposit amount is positive
    {
        cout << "  [ERROR] Invalid amount.\n";
        return;
    }

    acc.balance += amount;    // Add deposit to existing balance
    writeAccount(acc);        // Save updated balance back to file

    cout << "  [SUCCESS] Rs." << fixed << setprecision(2)
         << amount << " deposited.\n";
    cout << "  New Balance : Rs." << acc.balance << "\n";  // Show updated balance
}

// Withdraws a specified amount from an existing account
void withdrawAmount()
{
    int    accNo;    // Account number to withdraw from
    double amount;   // Amount to withdraw

    cout << "\n  Enter Account Number : ";
    cin  >> accNo;

    Account acc;
    if (!readAccount(accNo, acc))  // Fetch account from file
    {
        cout << "  [ERROR] Account not found.\n";
        return;
    }

    cout << "  Enter Amount to Withdraw (Rs.) : ";
    cin  >> amount;

    if (amount <= 0)  // Validate withdrawal amount is positive
    {
        cout << "  [ERROR] Invalid amount.\n";
        return;
    }

    if (amount > acc.balance)  // Check sufficient balance before withdrawing
    {
        cout << "  [ERROR] Insufficient balance. Available: Rs."
             << fixed << setprecision(2) << acc.balance << "\n";
        return;
    }

    acc.balance -= amount;    // Deduct withdrawn amount from balance
    writeAccount(acc);        // Save updated balance back to file

    cout << "  [SUCCESS] Rs." << fixed << setprecision(2)
         << amount << " withdrawn.\n";
    cout << "  Remaining Balance : Rs." << acc.balance << "\n";  // Show remaining balance
}

// Transfers amount from one account to another atomically
void transferAmount()
{
    int    fromAcc, toAcc;   // Source and destination account numbers
    double amount;            // Amount to transfer

    cout << "\n  Enter Source Account Number      : ";
    cin  >> fromAcc;
    cout << "  Enter Destination Account Number : ";
    cin  >> toAcc;

    Account src, dst;

    if (!readAccount(fromAcc, src))  // Validate source account exists
    {
        cout << "  [ERROR] Source account not found.\n";
        return;
    }
    if (!readAccount(toAcc, dst))    // Validate destination account exists
    {
        cout << "  [ERROR] Destination account not found.\n";
        return;
    }

    cout << "  Enter Amount to Transfer (Rs.) : ";
    cin  >> amount;

    if (amount <= 0)  // Validate transfer amount is positive
    {
        cout << "  [ERROR] Invalid amount.\n";
        return;
    }

    if (amount > src.balance)  // Check source has enough funds
    {
        cout << "  [ERROR] Insufficient balance in source account.\n";
        return;
    }

    src.balance -= amount;    // Deduct from source account
    dst.balance += amount;    // Credit to destination account

    writeAccount(src);        // Save updated source balance
    writeAccount(dst);        // Save updated destination balance

    cout << "  [SUCCESS] Rs." << fixed << setprecision(2)
         << amount << " transferred from Acc#"
         << fromAcc << " to Acc#" << toAcc << "\n";  // Confirm transfer details
}

// Searches for an account by number and displays its full details
void searchAccount()
{
    int accNo;  // Account number to search for

    cout << "\n  Enter Account Number to Search : ";
    cin  >> accNo;

    Account acc;
    if (!readAccount(accNo, acc))  // Look up account in file
    {
        cout << "  [ERROR] Account not found.\n";
        return;
    }

    displayAccountDetails(acc);  // Print all fields of found account
}

// Displays all accounts stored in the data file in a formatted table
void displayAllAccounts()
{
    ifstream fin(DATA_FILE, ios::binary);  // Open file for reading all records
    if (!fin)
    {
        cout << "  [INFO] No accounts found.\n";  // File doesn't exist — no accounts yet
        return;
    }

    Account acc;
    int     count = 0;  // Counter for total accounts displayed

    cout << "\n  ========== ALL ACCOUNTS ==========\n";

    while (fin.read((char*)&acc, sizeof(Account)))  // Read and display each record
    {
        displayAccountDetails(acc);  // Print this account's details
        count++;                     // Increment account counter
    }

    fin.close();

    if (count == 0)
        cout << "  [INFO] No accounts found.\n";  // No records in file
    else
        cout << "\n  Total Accounts : " << count << "\n";  // Show total count
}

// Permanently deletes an account by rewriting the file without that record
void deleteAccount()
{
    int accNo;  // Account number to delete

    cout << "\n  Enter Account Number to Delete : ";
    cin  >> accNo;

    ifstream fin(DATA_FILE, ios::binary);   // Open original file for reading
    if (!fin)
    {
        cout << "  [ERROR] No accounts found.\n";
        return;
    }

    ofstream fout("temp.dat", ios::binary);  // Temp file to hold remaining records

    Account acc;
    bool    found = false;  // Flag to track if target account was found

    while (fin.read((char*)&acc, sizeof(Account)))  // Read each record
    {
        if (acc.accNumber == accNo)   // Skip the account to be deleted
        {
            found = true;             // Mark as found but don't write to temp
            continue;
        }
        fout.write((char*)&acc, sizeof(Account));  // Write all other records to temp
    }

    fin.close();
    fout.close();

    if (!found)  // Account number wasn't in the file
    {
        remove("temp.dat");  // Clean up temp file
        cout << "  [ERROR] Account not found.\n";
        return;
    }

    remove(DATA_FILE);           // Delete original data file
    rename("temp.dat", DATA_FILE);  // Replace with updated temp file

    cout << "  [SUCCESS] Account #" << accNo << " deleted successfully.\n";
}

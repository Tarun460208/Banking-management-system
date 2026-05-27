
#ifndef BANKING_H
#define BANKING_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

// Maximum length constants for string fields
#define MAX_NAME   50
#define MAX_PHONE  15
#define DATA_FILE  "accounts.dat"   // Binary file for persistent storage

// Account type enumeration
enum AccountType
{
    SAVINGS  = 1,   // Savings account type
    CURRENT  = 2    // Current account type
};

// Core data structure representing a bank account
struct Account
{
    int    accNumber;           // Unique account number (auto-generated)
    char   holderName[MAX_NAME]; // Full name of account holder
    char   phone[MAX_PHONE];    // Contact phone number
    int    accountType;         // 1 = Savings, 2 = Current
    double balance;             // Current account balance
    char   createdDate[20];     // Date account was created
};

// ---- Function Prototypes ----

void   createAccount();                          // Opens a new bank account
void   depositAmount();                          // Deposits money into an account
void   withdrawAmount();                         // Withdraws money from an account
void   transferAmount();                         // Transfers money between two accounts
void   searchAccount();                          // Searches and displays a single account
void   displayAllAccounts();                     // Lists all existing accounts
void   deleteAccount();                          // Permanently removes an account
void   displayAccountDetails(Account &acc);      // Prints formatted account details
bool   readAccount(int accNo, Account &acc);     // Reads one account record from file
bool   writeAccount(Account &acc);               // Writes/updates one account in file
int    generateAccNumber();                      // Generates a unique account number
string accountTypeName(int type);               // Returns account type as string

#endif // BANKING_H

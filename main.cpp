/*
 * ============================================================
 *  Project     : Banking Management System
 *  File        : main.cpp
 *  Author      : Tarun Gaurav
 *  Date        : 17/05/2026
 * ------------------------------------------------------------
 *  Description :
 *  Entry point of the Banking Management System.
 *  Presents an interactive menu-driven interface that allows
 *  the user to perform all banking operations:
 *
 *  Menu Options:
 *   1. Create Account   — Open a new bank account
 *   2. Deposit          — Add funds to an account
 *   3. Withdraw         — Deduct funds from an account
 *   4. Transfer         — Move funds between two accounts
 *   5. Search Account   — View details of one account
 *   6. Display All      — List all accounts in the system
 *   7. Delete Account   — Remove an account permanently
 *   8. Exit             — Quit the application
 *
 *  Data is persisted across sessions via a binary file
 *  (accounts.dat) using fixed-size struct record storage.
 * ============================================================
 */

#include "banking.h"

// Entry point — launches the Banking Management System menu loop
int main()
{
    int choice;  // Stores the user's menu selection each iteration

    while (1)  // Infinite loop — runs until user selects Exit
    {
        // Display main menu header and all options
        cout << "\n  ============================================\n";
        cout << "        BANKING MANAGEMENT SYSTEM\n";
        cout << "  ============================================\n";
        cout << "  1. Create Account\n";
        cout << "  2. Deposit Amount\n";
        cout << "  3. Withdraw Amount\n";
        cout << "  4. Transfer Amount\n";
        cout << "  5. Search Account\n";
        cout << "  6. Display All Accounts\n";
        cout << "  7. Delete Account\n";
        cout << "  8. Exit\n";
        cout << "  --------------------------------------------\n";
        cout << "  Enter Choice : ";
        cin  >> choice;  // Read user's menu selection

        switch (choice)
        {
            case 1:
                createAccount();      // Open a new bank account
                break;

            case 2:
                depositAmount();      // Deposit money into an account
                break;

            case 3:
                withdrawAmount();     // Withdraw money from an account
                break;

            case 4:
                transferAmount();     // Transfer money between accounts
                break;

            case 5:
                searchAccount();      // Search and display a single account
                break;

            case 6:
                displayAllAccounts(); // Display every account in the system
                break;

            case 7:
                deleteAccount();      // Permanently delete an account
                break;

            case 8:
                cout << "\n  Exiting... Thank you for using Banking System.\n\n";
                exit(0);              // Terminate program cleanly

            default:
                cout << "  [ERROR] Invalid choice. Please enter 1-8.\n";  // Bad input guard
        }
    }

    return 0;  // Never reached due to exit(0), included for compiler compliance
}

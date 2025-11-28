#include <iostream>
#include <vector>
#include <string>
#include <limits> // For input validation

using namespace std;

// --- User Class ---
// Represents a single bank customer
class User {
private:
    string name;
    int id;
    double balance;
    int pinCode;

public:
    // Constructor
    User(string n, int idVal, int pin, double bal)
        : name(n), id(idVal), pinCode(pin), balance(bal) {
    }

    // Getters
    string getName() const { return name; }

    // Validate PIN
    bool checkPin(int inputPin) const {
        return inputPin == pinCode;
    }

    // Operations
    void checkBalance() const {
        cout << "\n-----------------------------------" << endl;
        cout << "?? Your current balance is: $" << balance << endl;
        cout << "-----------------------------------" << endl;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\n? Deposit successful!" << endl;
            checkBalance();
        }
        else {
            cout << "\n? Invalid amount!" << endl;
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "\n? Invalid amount!" << endl;
            return;
        }
        if (amount > balance) {
            cout << "\n? Insufficient funds!" << endl;
        }
        else {
            balance -= amount;
            cout << "\n? Withdrawal successful!" << endl;
            checkBalance();
        }
    }
};

// --- ATM System ---
// Handles the user interface and flow
void showMenu() {
    cout << "\n========== ATM MENU ==========" << endl;
    cout << "1. Check Balance" << endl;
    cout << "2. Deposit Cash" << endl;
    cout << "3. Withdraw Cash" << endl;
    cout << "4. Logout / Exit" << endl;
    cout << "==============================" << endl;
    cout << "Enter your choice: ";
}

void userSession(User& user) {
    int choice = 0;
    do {
        showMenu();
        if (!(cin >> choice)) { // Input validation
            cout << "? Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            user.checkBalance();
            break;
        case 2: {
            double amount;
            cout << "Enter amount to deposit: $";
            cin >> amount;
            user.deposit(amount);
            break;
        }
        case 3: {
            double amount;
            cout << "Enter amount to withdraw: $";
            cin >> amount;
            user.withdraw(amount);
            break;
        }
        case 4:
            cout << "\n?? Logging out... Thank you, " << user.getName() << "!" << endl;
            break;
        default:
            cout << "\n? Invalid choice. Please try again." << endl;
        }
    } while (choice != 4);
}

// --- Main Application ---
int main() {
    // Initialize dummy data (Database simulation)
    vector<User> customers;
    customers.emplace_back("Ahmed Q.", 101, 5555, 1500.0);
    customers.emplace_back("Sara Ali", 102, 4444, 2500.50);
    customers.emplace_back("Guest User", 103, 1234, 500.0);

    cout << "=======================================" << endl;
    cout << "      WELCOME TO AQ SYSTEMS ATM        " << endl;
    cout << "=======================================" << endl;

    int inputPin;
    bool isAuthenticated = false;
    char tryAgain = 'y';

    do {
        cout << "\n?? Please enter your 4-digit PIN: ";
        if (!(cin >> inputPin)) {
            cout << "? Invalid input!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        isAuthenticated = false;
        for (auto& user : customers) {
            if (user.checkPin(inputPin)) {
                cout << "\n?? Access Granted! Welcome, " << user.getName() << endl;
                userSession(user);
                isAuthenticated = true;
                break;
            }
        }

        if (!isAuthenticated) {
            cout << "\n? Wrong PIN. Access Denied." << endl;
            cout << "Try again? (y/n): ";
            cin >> tryAgain;
        }
        else {
            // Reset for next user or exit
            cout << "\nNew session? (y/n): ";
            cin >> tryAgain;
        }

    } while (tryAgain == 'y' || tryAgain == 'Y');

    cout << "\nSystem shutting down... Goodbye!" << endl;
    return 0;
}
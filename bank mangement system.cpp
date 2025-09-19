#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
using namespace std;


string getCurrentDateTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buf[50];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", ltm);
    return string(buf);
}

// Transaction structure
struct Transaction {
    string type;
    double amount;
    string date;

    Transaction(string t, double a) {
        type = t;
        amount = a;
        date = getCurrentDateTime();
    }
};

// Account Class
class Account {
private:
    string accountNumber;
    string name;
    double balance;
    vector<Transaction> history;

public:
    Account() {}
    Account(string accNo, string nm, double bal = 0.0) {
        accountNumber = accNo;
        name = nm;
        balance = bal;
    }

    string getAccNo() { return accountNumber; }
    string getName() { return name; }
    double getBalance() { return balance; }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            history.push_back(Transaction("Deposit", amount));
            cout << "Deposited " << amount << " successfully.\n";
        } else {
            cout << "Invalid deposit amount!\n";
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            history.push_back(Transaction("Withdrawal", amount));
            cout << "Withdrawn " << amount << " successfully.\n";
        } else {
            cout << "Insufficient balance or invalid amount!\n";
        }
    }

    void showHistory() {
        cout << "\nTransaction History for Account " << accountNumber << ":\n";
        cout << left << setw(15) << "Type" << setw(15) << "Amount" << "Date\n";
        cout << "-------------------------------------------------------\n";
        for (auto &t : history) {
            cout << left << setw(15) << t.type << setw(15) << t.amount << t.date << "\n";
        }
        cout << "-------------------------------------------------------\n";
    }

    void saveToFile(ofstream &out) {
        out << accountNumber << "," << name << "," << balance << "\n";
    }

    static Account loadFromLine(const string &line) {
        string accNo, nm;
        double bal;
        size_t p1 = line.find(",");
        size_t p2 = line.find(",", p1 + 1);

        accNo = line.substr(0, p1);
        nm = line.substr(p1 + 1, p2 - p1 - 1);
        bal = stod(line.substr(p2 + 1));

        return Account(accNo, nm, bal);
    }
};

// Bank Management System
class Bank {
private:
    vector<Account> accounts;
    const string filename = "accounts.txt";

    void loadAccounts() {
        ifstream in(filename);
        if (!in.is_open()) return;
        string line;
        while (getline(in, line)) {
            accounts.push_back(Account::loadFromLine(line));
        }
        in.close();
    }

    void saveAccounts() {
        ofstream out(filename);
        for (auto &acc : accounts) {
            acc.saveToFile(out);
        }
        out.close();
    }

    Account* findAccount(const string &accNo) {
        for (auto &acc : accounts) {
            if (acc.getAccNo() == accNo) return &acc;
        }
        return nullptr;
    }

public:
    Bank() { loadAccounts(); }
    ~Bank() { saveAccounts(); }

    void createAccount() {
        string accNo, name;
        double initialDeposit;

        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Initial Deposit: ";
        cin >> initialDeposit;

        accounts.push_back(Account(accNo, name, initialDeposit));
        cout << "Account created successfully!\n";
    }

    void deposit() {
        string accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        Account *acc = findAccount(accNo);
        if (acc) {
            cout << "Enter Deposit Amount: ";
            cin >> amount;
            acc->deposit(amount);
        } else {
            cout << "Account not found!\n";
        }
    }

    void withdraw() {
        string accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        Account *acc = findAccount(accNo);
        if (acc) {
            cout << "Enter Withdrawal Amount: ";
            cin >> amount;
            acc->withdraw(amount);
        } else {
            cout << "Account not found!\n";
        }
    }

    void balanceInquiry() {
        string accNo;
        cout << "Enter Account Number: ";
        cin >> accNo;
        Account *acc = findAccount(accNo);
        if (acc) {
            cout << "Account Holder: " << acc->getName() << "\n";
            cout << "Balance: " << acc->getBalance() << "\n";
        } else {
            cout << "Account not found!\n";
        }
    }

    void transactionHistory() {
        string accNo;
        cout << "Enter Account Number: ";
        cin >> accNo;
        Account *acc = findAccount(accNo);
        if (acc) {
            acc->showHistory();
        } else {
            cout << "Account not found!\n";
        }
    }

    void menu() {
        int choice;
        do {
            cout << "\n====== Bank Management System ======\n";
            cout << "1. Create Account\n";
            cout << "2. Deposit\n";
            cout << "3. Withdraw\n";
            cout << "4. Balance Inquiry\n";
            cout << "5. Transaction History\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: createAccount(); break;
                case 2: deposit(); break;
                case 3: withdraw(); break;
                case 4: balanceInquiry(); break;
                case 5: transactionHistory(); break;
                case 0: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while (choice != 0);
    }
};

// Main function
int main() {
    Bank bank;
    bank.menu();
    return 0;
}

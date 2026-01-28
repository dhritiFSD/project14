#include <iostream>
using namespace std;

// Base Class
class BankAccount {
protected:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    BankAccount(int accNo, string name, double bal) {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    virtual void deposit(double amt) {
        balance += amt;
    }

    virtual void withdraw(double amt) {
        if (amt <= balance)
            balance -= amt;
        else
            cout << "Insufficient balance\n";
    }

    double getBalance() {
        return balance;
    }

    virtual void displayAccountInfo() {
        cout << "Account No: " << accountNumber
             << "\nName: " << accountHolderName
             << "\nBalance: " << balance << endl;
    }
};

// Savings Account
class SavingsAccount : public BankAccount {
    double interestRate;

public:
    SavingsAccount(int a, string n, double b, double r)
        : BankAccount(a, n, b), interestRate(r) {}

    double calculateInterest() {
        return balance * interestRate;
    }
};

// Checking Account
class CheckingAccount : public BankAccount {
    double overdraftLimit;

public:
    CheckingAccount(int a, string n, double b, double l)
        : BankAccount(a, n, b), overdraftLimit(l) {}

    void withdraw(double amt) override {
        if (amt <= balance + overdraftLimit)
            balance -= amt;
        else
            cout << "Overdraft limit exceeded\n";
    }
};

// Fixed Deposit Account
class FixedDepositAccount : public BankAccount {
    int term; // months

public:
    FixedDepositAccount(int a, string n, double b, int t)
        : BankAccount(a, n, b), term(t) {}

    double calculateInterest() {
        return balance * 0.06 * term / 12;
    }
};

// Main
int main() {
    SavingsAccount s(101, "Dhriti", 5000, 0.04);
    CheckingAccount c(102, "Aarav", 3000, 2000);
    FixedDepositAccount f(103, "Kiran", 10000, 12);

    s.displayAccountInfo();
    cout << "Savings Interest: " << s.calculateInterest() << endl;

    c.withdraw(4500);
    c.displayAccountInfo();

    cout << "FD Interest: " << f.calculateInterest() << endl;

    return 0;
}









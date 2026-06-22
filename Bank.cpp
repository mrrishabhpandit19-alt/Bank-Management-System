#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount
{
private:
    int accountNo;
    char name[50];
    float balance;

public:
    void createAccount();
    void showAccount() const;
    void modifyAccount();
    int getAccountNo() const;
    float getBalance() const;
    void deposit(float);
    void withdraw(float);
};

void BankAccount::createAccount()
{
    cout << "\nEnter Account Number: ";
    cin >> accountNo;

    cin.ignore();
    cout << "Enter Account Holder Name: ";
    cin.getline(name, 50);

    cout << "Enter Initial Deposit Amount: ";
    cin >> balance;

    cout << "\nAccount Created Successfully!\n";
}

void BankAccount::showAccount() const
{
    cout << "\nAccount Number : " << accountNo;
    cout << "\nAccount Holder : " << name;
    cout << "\nCurrent Balance: " << balance << endl;
}

void BankAccount::modifyAccount()
{
    cin.ignore();
    cout << "\nModify Account Holder Name: ";
    cin.getline(name, 50);

    cout << "Modify Balance: ";
    cin >> balance;
}

int BankAccount::getAccountNo() const
{
    return accountNo;
}

float BankAccount::getBalance() const
{
    return balance;
}

void BankAccount::deposit(float amount)
{
    balance += amount;
}

void BankAccount::withdraw(float amount)
{
    balance -= amount;
}

// Function Prototypes
void writeAccount();
void displayAccount(int);
void depositWithdraw(int, int);
void displayAll();

// Create New Account
void writeAccount()
{
    BankAccount acc;

    ofstream outFile("bank.dat", ios::binary | ios::app);

    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(acc));

    outFile.close();
}

// Display Specific Account
void displayAccount(int n)
{
    BankAccount acc;
    bool found = false;

    ifstream inFile("bank.dat", ios::binary);

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc)))
    {
        if (acc.getAccountNo() == n)
        {
            acc.showAccount();
            found = true;
        }
    }

    inFile.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Deposit / Withdraw
void depositWithdraw(int n, int option)
{
    BankAccount acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    bool found = false;
    float amount;

    while (file.read(reinterpret_cast<char*>(&acc), sizeof(acc)) && !found)
    {
        if (acc.getAccountNo() == n)
        {
            acc.showAccount();

            if (option == 1)
            {
                cout << "\nEnter Deposit Amount: ";
                cin >> amount;
                acc.deposit(amount);
            }
            else
            {
                cout << "\nEnter Withdraw Amount: ";
                cin >> amount;

                if (amount <= acc.getBalance())
                    acc.withdraw(amount);
                else
                {
                    cout << "\nInsufficient Balance!\n";
                    return;
                }
            }

            int pos = (-1) * static_cast<int>(sizeof(acc));
            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&acc), sizeof(acc));

            cout << "\nTransaction Successful!\n";
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Display All Accounts
void displayAll()
{
    BankAccount acc;

    ifstream inFile("bank.dat", ios::binary);

    cout << "\n\n===== ACCOUNT LIST =====\n";

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc)))
    {
        acc.showAccount();
        cout << "\n-------------------------\n";
    }

    inFile.close();
}

// Main Function
int main()
{
    int choice;
    int accNo;

    do
    {
        cout << "\n================================";
        cout << "\n      BANK MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Balance Inquiry";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";
        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            writeAccount();
            break;

        case 2:
            cout << "\nEnter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 1);
            break;

        case 3:
            cout << "\nEnter Account Number: ";
            cin >> accNo;
            depositWithdraw(accNo, 2);
            break;

        case 4:
            cout << "\nEnter Account Number: ";
            cin >> accNo;
            displayAccount(accNo);
            break;

        case 5:
            displayAll();
            break;

        case 6:
            cout << "\nThank You for Using Bank Management System!\n";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 6);

    return 0;
}
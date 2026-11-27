#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

struct Account {
    int accountNumber;
    string name;
    double balance;
};

vector<Account> accounts;

void saveAccounts() {
    ofstream file("accounts.txt");

    for (const auto &a : accounts) {
        file << a.accountNumber << "|"
             << a.name << "|"
             << a.balance << endl;
    }

    file.close();
}

void loadAccounts() {
    ifstream file("accounts.txt");
    string line;

    while (getline(file, line)) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);

        if (p1 == string::npos || p2 == string::npos)
            continue;

        Account a;
        a.accountNumber = stoi(line.substr(0, p1));
        a.name = line.substr(p1 + 1, p2 - p1 - 1);
        a.balance = stod(line.substr(p2 + 1));

        accounts.push_back(a);
    }

    file.close();
}

int findAccount(int number) {
    for (int i = 0; i < (int)accounts.size(); i++) {
        if (accounts[i].accountNumber == number)
            return i;
    }
    return -1;
}

void addTransaction(int number, string message) {
    ofstream file("transactions.txt", ios::app);
    file << number << "|" << message << endl;
    file.close();
}

void createAccount() {
    Account a;

    cout << "Enter Account Number: ";
    cin >> a.accountNumber;

    if (findAccount(a.accountNumber) != -1) {
        cout << "Account already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Account Holder Name: ";
    getline(cin, a.name);

    cout << "Enter Initial Balance: ";
    cin >> a.balance;

    if (a.balance < 0) {
        cout << "Invalid balance!\n";
        return;
    }

    accounts.push_back(a);
    saveAccounts();

    addTransaction(a.accountNumber, "Account Created");

    cout << "Account Created Successfully!\n";
}

void depositMoney() {
    int number;
    double amount;

    cout << "Enter Account Number: ";
    cin >> number;

    int index = findAccount(number);

    if (index == -1) {
        cout << "Account Not Found!\n";
        return;
    }

    cout << "Enter Deposit Amount: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid Amount!\n";
        return;
    }

    accounts[index].balance += amount;
    saveAccounts();

    addTransaction(number, "Deposited: " + to_string(amount));

    cout << "Money Deposited Successfully!\n";
    cout << "Current Balance: " << accounts[index].balance << endl;
}

void withdrawMoney() {
    int number;
    double amount;

    cout << "Enter Account Number: ";
    cin >> number;

    int index = findAccount(number);

    if (index == -1) {
        cout << "Account Not Found!\n";
        return;
    }

    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid Amount!\n";
        return;
    }

    if (amount > accounts[index].balance) {
        cout << "Insufficient Balance!\n";
        return;
    }

    accounts[index].balance -= amount;
    saveAccounts();

    addTransaction(number, "Withdrawn: " + to_string(amount));

    cout << "Money Withdrawn Successfully!\n";
    cout << "Remaining Balance: " << accounts[index].balance << endl;
}

void checkBalance() {
    int number;

    cout << "Enter Account Number: ";
    cin >> number;

    int index = findAccount(number);

    if (index == -1) {
        cout << "Account Not Found!\n";
        return;
    }

    cout << "Account Holder: " << accounts[index].name << endl;
    cout << "Account Number: " << accounts[index].accountNumber << endl;
    cout << "Available Balance: "
         << fixed << setprecision(2)
         << accounts[index].balance << endl;
}

void displayAccounts() {
    if (accounts.empty()) {
        cout << "No Accounts Available!\n";
        return;
    }

    cout << "\n------ ALL ACCOUNTS ------\n";

    for (const auto &a : accounts) {
        cout << "Account Number: " << a.accountNumber << endl;
        cout << "Name: " << a.name << endl;
        cout << "Balance: " << fixed << setprecision(2)
             << a.balance << endl;
        cout << "-------------------------\n";
    }
}

void transactionHistory() {
    int number;

    cout << "Enter Account Number: ";
    cin >> number;

    if (findAccount(number) == -1) {
        cout << "Account Not Found!\n";
        return;
    }

    ifstream file("transactions.txt");
    string line;
    bool found = false;

    cout << "\n------ TRANSACTION HISTORY ------\n";

    while (getline(file, line)) {
        size_t pos = line.find('|');

        if (pos == string::npos)
            continue;

        int accountNo = stoi(line.substr(0, pos));

        if (accountNo == number) {
            cout << line.substr(pos + 1) << endl;
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "No Transactions Found!\n";
}

int main() {
    loadAccounts();

    int choice;

    do {
        cout << "\n================================\n";
        cout << "     BANK ACCOUNT MANAGEMENT\n";
        cout << "================================\n";

        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Transaction History\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                transactionHistory();
                break;

            case 7:
                cout << "Thank You for Using Our Bank!\n";
                break;

            default:
                cout << "Invalid Choice! Try Again.\n";
        }

    } while (choice != 7);

    return 0;
}
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

class Transaction {
private:
    string type;
    double amount;

public:
    Transaction(string t, double a) : type(t), amount(a) {}

    void display() {
        cout << "Transaction Type: " << type
             << " | Amount: " << fixed << setprecision(2) << amount << endl;
    }

    void saveToFile(const string& sender, const string& recipient) {
        ofstream file("history.txt", ios::app);
        file << sender << " -> " << recipient << " | " << type << " | "
             << fixed << setprecision(2) << amount << endl;
        file.close();
    }
};

class Account {
private:
    string ownerName;
    double balance;
    vector<Transaction> history;

public:
    Account(string name) : ownerName(name), balance(0) {}

    string getOwnerName() { return ownerName; }

    void deposit(double amount) {
        balance += amount;
        Transaction t("Deposit", amount);
        history.push_back(t);
        t.saveToFile(ownerName, ownerName);
        cout << "Deposit Successful!" << endl;
        showBalance();
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient Balance!" << endl;
        } else {
            balance -= amount;
            Transaction t("Withdraw", amount);
            history.push_back(t);
            t.saveToFile(ownerName, ownerName);
            cout << "Withdrawal Successful!" << endl;
        }
        showBalance();
    }

    bool transfer(const string& recipientName, double amount) {
        // Read data.txt to check if recipient exists
        ifstream infile("data.txt");
        string line;
        bool found = false;
        while (getline(infile, line)) {
            // Case-insensitive comparison
            string lowerLine = line;
            string lowerRecipient = recipientName;
            transform(lowerLine.begin(), lowerLine.end(), lowerLine.begin(), ::tolower);
            transform(lowerRecipient.begin(), lowerRecipient.end(), lowerRecipient.begin(), ::tolower);
            if (lowerLine == lowerRecipient) {
                found = true;
                break;
            }
        }
        infile.close();

        if (!found) {
            cout << "Recipient not found in data.txt! Transaction Failed." << endl;
            return false;
        }

        if (amount > balance) {
            cout << "Insufficient Balance! Transaction Failed." << endl;
            return false;
        }

        balance -= amount;
        Transaction t("Transfer", amount);
        history.push_back(t);
        t.saveToFile(ownerName, recipientName);
        cout << "Transfer Successful to " << recipientName << "!" << endl;
        showBalance();
        return true;
    }

    void showBalance() {
        cout << "Current Balance: " << fixed << setprecision(2) << balance << endl;
    }

    void showTransactions() {
        cout << "Transaction History:" << endl;
        for (auto &t : history) t.display();
    }
};

int main() {
    string currentUser;
    cout << "Enter your name: ";
    getline(cin, currentUser);

    Account myAccount(currentUser);

    int choice;
    double amount;

    do {
        cout << "\n===== BANKING SYSTEM =====" << endl;
        cout << "1. Deposit" << endl;
        cout << "2. Withdraw" << endl;
        cout << "3. Transfer" << endl;
        cout << "4. Show Balance" << endl;
        cout << "5. Show Transactions" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter Choice: ";
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                cin.ignore();
                myAccount.deposit(amount);
                break;

            case 2:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                cin.ignore();
                myAccount.withdraw(amount);
                break;

            case 3: {
                string recipient;
                cout << "Enter recipient name: ";
                getline(cin, recipient);
                cout << "Enter amount to transfer: ";
                cin >> amount;
                cin.ignore();
                myAccount.transfer(recipient, amount);
                break;
            }

            case 4:
                myAccount.showBalance();
                break;

            case 5:
                myAccount.showTransactions();
                break;

            default:
                if (choice != 0) cout << "Invalid choice!" << endl;
        }

    } while(choice != 0);

    cout << "Thank you for using the Banking System!" << endl;
    return 0;
}
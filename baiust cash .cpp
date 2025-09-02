#include <iostream>
using namespace std;

class User {
protected:
    string phoneNumber;
    double balance;
    string pin;
public:
    void setPhoneNumber(string number)
    { phoneNumber = number; }
    string getPhoneNumber()
    { return phoneNumber; }
    void setBalance(double amount)
    { balance = amount; }
    double getBalance()
    { return balance; }
    void setPin(string userPin)
    { pin = userPin; }
    string getPin()
    { return pin; }
    virtual void sendMoney(User &receiver, double amount) = 0;
    virtual void checkBalance() = 0;
    virtual void depositMoney(double amount) = 0;
};

class BaiustCashUser : public User {
public:
    void sendMoney(User &receiver, double amount) override {
        string enteredPin;
        cout << "Enter your PIN to proceed: ";
        cin >> enteredPin;

        if (enteredPin != pin) {
            cout << "Incorrect PIN! Transaction failed." << endl;
            return;
        }

        if (amount > balance) {
            cout << "Insufficient balance!" << endl;
        } else {
            balance -= amount;
            receiver.setBalance(receiver.getBalance() + amount);
            cout << "Successfully sent " << amount << " BDT to " << receiver.getPhoneNumber() << endl;
        }
    }
    void checkBalance() override {
        cout << "Your balance is: " << balance << " BDT" << endl;
    }
    void depositMoney(double amount) override {
        balance += amount;
        cout << "Successfully deposited " << amount << " BDT. Your new balance is: " << balance << " BDT" << endl;
    }
};

class BaiustCashMenu : public BaiustCashUser {
public:
    void displayMenu(BaiustCashUser &user1, BaiustCashUser &user2) {
        int choice;
        double amount;

        while (true) {
            cout << "\nBaiustCash Menu:" << endl;
            cout << "1. Send Money" << endl;
            cout << "2. Check Balance" << endl;
            cout << "3. Deposit Money" << endl;
            cout << "4. Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    cout << "Enter amount to send: ";
                    cin >> amount;
                    user1.sendMoney(user2, amount);
                    break;
                case 2:
                    user1.checkBalance();
                    break;
                case 3:
                    cout << "Enter amount to deposit: ";
                    cin >> amount;
                    user1.depositMoney(amount);
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid choice! Try again." << endl;
            }
        }
    }
};

int main() {
    BaiustCashUser user1, user2;
    BaiustCashMenu menu;
    string phone, pin, accessChoice;

    cout << "Dial *123# to access BaiustCash: ";
    cin >> accessChoice;
    if (accessChoice != "*123#") {
        cout << "Invalid USSD code!" << endl;
        return 0;
    }

    cout << "Enter first user phone number: ";
    cin >> phone;
    user1.setPhoneNumber(phone);
    user1.setBalance(1000); // Initial balance
    cout << "Set PIN for first user: ";
    cin >> pin;
    user1.setPin(pin);

    cout << "Enter second user phone number: ";
    cin >> phone;
    user2.setPhoneNumber(phone);
    user2.setBalance(500); // Initial balance
    cout << "Set PIN for second user: ";
    cin >> pin;
    user2.setPin(pin);

    menu.displayMenu(user1, user2);

    return 0;
}

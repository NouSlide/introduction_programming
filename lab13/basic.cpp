#include <iostream>
#include <windows.h>
using namespace std;

class BankAccount {
private:
    string owner;
    double balance = 0;
public:
    BankAccount(string owner, double balance) {
        this->owner = owner;
        this->balance = balance;
    }
    void deposit() {
        double sum;
        cout << "Введите сумму, которую хотите внести: ";
        cin >> sum;
        balance += sum;
    }
    void withdraw() {
        double sum;
        cout << "Введите сумму, которую хотите cнять: ";
        cin >> sum;
        balance -= sum;
    }
    void print() {
        cout << owner << ", ваш текущий баланс: " << balance;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    string name;
    double balance;

    cout << "Введите ваше имя и текущий баланс в одну строку через пробел: ";
    cin >> name;
    cin >> balance;

    BankAccount acc(name, balance);
    acc.deposit();
    acc.withdraw();
    acc.print();

    return 0;
}

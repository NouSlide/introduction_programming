#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

class BankAccount {
private:
    string owner;
    double balance = 0;

public:
    BankAccount() : owner("Неизвестно"), balance(0) {
        cout << "Вызван конструктор по умолчанию" << endl;
    }

    BankAccount(string owner, double balance)
        : owner(owner), balance(balance) {
        cout << "Вызван параметризованный конструктор" << endl;
    }

    ~BankAccount() {
        cout << "Деструктор: счет владельца "
            << owner << " закрыт" << endl;
    }

    void deposit() {
        double sum;
        cout << "Введите сумму, которую хотите внести: ";
        cin >> sum;

        if (sum > 0) 
            balance += sum;
        else 
            cout << "Некорректная сумма!" << endl;
    }

    void withdraw() {
        double sum;
        cout << "Введите сумму, которую хотите снять: ";
        cin >> sum;

        if (sum > 0 && sum <= balance) 
            balance -= sum;
        else 
            cout << "Недостаточно средств или некорректная сумма!" << endl;
    }

    void print() {
        cout << owner << ", ваш текущий баланс: "
            << balance << endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    string name;
    double balance;

    cout << "Введите ваше имя и текущий баланс через пробел: ";
    cin >> name >> balance;

    BankAccount acc(name, balance);

    acc.deposit();
    acc.withdraw();
    acc.print();

    return 0;
}

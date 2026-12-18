#include <iostream>
#include <windows.h>
#include <numeric>
#include <cstdlib>
#include <string>
#include <format>
#include <limits>

using namespace std;

class Fraction {
private:
    int numerator, denominator;

    void reduce() {
        int g = gcd(abs(numerator), abs(denominator));

        numerator /= g;
        denominator /= g;

        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }

public:
    Fraction() : numerator(0), denominator(1) {
        cout << "Вызван конструктор по умолчанию" << endl;
    }

    Fraction(int n, int d) : numerator(n), denominator(d) {
        if (denominator == 0) {
            throw invalid_argument("Знаменатель не может быть равен нулю!");
        }

        reduce();

        cout << "Вызван параметризованный конструктор" << endl;
    }

    Fraction(const Fraction& other)
        : numerator(other.numerator),
        denominator(other.denominator) {

        cout << "Вызван конструктор копирования" << endl;
    }

    ~Fraction() {
        cout << "Вызван деструктор: ";
        print();
    }

    void print() const {
        cout << numerator << "/" << denominator << endl;
    }

    Fraction multiply(const Fraction& other) const {
        return Fraction(
            numerator * other.numerator,
            denominator * other.denominator
        );
    }

    Fraction add(const Fraction& other) const {
        return Fraction(
            numerator * other.denominator +
            denominator * other.numerator,
            denominator * other.denominator
        );
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int numerator, denominator;

    cout << "Введите числитель и знаменатель через пробел: ";

    while (!(cin >> numerator >> denominator) || denominator == 0) {
        cout << "Некорректные данные! Повторите ввод: ";
        cin.clear();
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

    }

    cout << "\n=== Создание дроби ===" << endl;

    Fraction fract(numerator, denominator);

    cout << "Исходная дробь: ";
    fract.print();

    cout << "\n=== Конструктор копирования ===" << endl;

    Fraction copy = fract;

    cout << "Скопированная дробь: ";
    copy.print();

    cout << "\n=== Умножение дробей ===" << endl;

    Fraction second(2, 3);
    Fraction resultMultiply = fract.multiply(second);

    cout << "Результат умножения: ";
    resultMultiply.print();

    cout << "\n=== Сложение дробей ===" << endl;

    Fraction resultAdd = fract.add(second);

    cout << "Результат сложения: ";
    resultAdd.print();

    cout << "\n=== Завершение программы ===" << endl;

    return 0;
}

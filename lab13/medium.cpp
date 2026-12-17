#include <iostream>
#include <windows.h>
#include <numeric> // std::gcd
#include <cstdlib> // std::abs
#include <string>
#include <format>
using namespace std;

class Fraction {
private:
    int numerator, denominator;
public:
    void set(int n, int d) {
        numerator = n;
        denominator = d;
    }

    void simplify() {
        long long g = std::gcd(std::abs(numerator), std::abs(denominator));
        numerator /= g;
        denominator /= g;
        print();
    }

    string simplify(int num, int den) {
        long long g = std::gcd(std::abs(num), std::abs(den));
        num /= g;
        den /= g;
        return format("{}/{}.", num ,den);

    }

    void print() {
        cout << "Дробь: " << numerator << "/" << denominator << endl;
    }

    string multiply(int num2, int den2) {
        return format("{}/{}.", numerator * num2, denominator * den2);
    }

    string add(int num3, int den3) {
        return simplify(numerator * den3 + denominator * num3, denominator * den3);
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int numerator, denominator;

    cout << "Введите числитель и знаменатель в одну строку через пробел: ";

    while (!(cin >> numerator >> denominator) || denominator == 0) {
        cout << "Некорректные данные или знаменатель равен 0: ";
        cin.clear();
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    Fraction fract;
    fract.set(numerator, denominator);
    fract.simplify();
    cout << "Умножение: " << fract.multiply(2, 3) << endl; // пример дроби
    cout << "Сложение: " << fract.add(2, 3) << endl; // пример дроби

    return 0;
}

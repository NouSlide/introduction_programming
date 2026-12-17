#include <iostream>
#include <windows.h>
#include <random>
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(-100, 100);

    int size;

    cout << "Введите размер массива: ";
    while (!(cin >> size) || size <= 0) {
        cout << "Введите корректное число: ";
        cin.clear();
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    int *numbers = new int[size];
    for (int i = 0; i < size; i++) {
        numbers[i] = dist(gen);
    }

    int res = 0;
    for (int i = 0; i < size; i++) {
        if (numbers[i] < 0) {
            res += 1;
        };
    }

    delete[] numbers;

    cout << "Кол-во отрицательных элементов: " << res;

    return 0;
}

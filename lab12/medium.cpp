#include <iostream>
#include <windows.h>
#include <random>
#include <vector>
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 15);

    int size;

    cout << "Введите размер массива: ";
    while (!(cin >> size) || size <= 0) {
        cout << "Введите корректное число: ";
        cin.clear();
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    int* numbers = new int[size];

    for (int i = 0; i < size; i++) {
        numbers[i] = dist(gen);
    }

    for (int i = 0; i < size; i++)
        cout << numbers[i] << endl;

    int index = 1; // индекс, куда нужно поставить элемент(для примера)
    int* next = new int[size+1];
    for (int i = 0; i < size+1; i++) {
        if (i < index)
            next[i] = numbers[i];
        if (i == index)
            next[i] = 1111; // элемент, который мы добавляем(для прмиера 1111)
        if (i > index)
            next[i] = numbers[i - 1];

    }

    cout << endl;

    delete[] numbers;
    numbers = next;
    size++;

    for (int i = 0; i < size; i++)
        cout << numbers[i] << endl;

    return 0;
}

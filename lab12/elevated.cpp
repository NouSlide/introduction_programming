
#include <iostream>
#include <windows.h>
#include <chrono>
using namespace std;

const int SIZE = 1000000;
const int ITERATIONS = 10000000;

int staticNumbers[SIZE];

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Создаём динамический массив
    int* dynamicNumbers = new int[SIZE];

    // Заполняем оба массива
    for (int i = 0; i < SIZE; i++) {
        staticNumbers[i] = i;
        dynamicNumbers[i] = i;
    }

    // volatile не позволяет компилятору убрать чтение элементов
    volatile int* staticArray = staticNumbers;
    volatile int* dynamicArray = dynamicNumbers;

    long long sumStatic = 0;
    long long sumDynamic = 0;

    // Проверяем время доступа к статическому массиву
    auto startStatic = chrono::steady_clock::now();

    for (int i = 0; i < ITERATIONS; i++) {
        sumStatic += staticArray[i % SIZE];
    }

    auto endStatic = chrono::steady_clock::now();

    // Проверяем время доступа к динамическому массиву
    auto startDynamic = chrono::steady_clock::now();

    for (int i = 0; i < ITERATIONS; i++) {
        sumDynamic += dynamicArray[i % SIZE];
    }

    auto endDynamic = chrono::steady_clock::now();

    // Вычисляем время выполнения
    auto timeStatic = chrono::duration_cast<chrono::microseconds>(
        endStatic - startStatic
    ).count();

    auto timeDynamic = chrono::duration_cast<chrono::microseconds>(
        endDynamic - startDynamic
    ).count();

    cout << "Размер массивов: " << SIZE << endl;
    cout << "Количество обращений: " << ITERATIONS << endl;

    cout << "\nВремя доступа к статическому массиву: "
         << timeStatic << " мкс" << endl;

    cout << "Время доступа к динамическому массиву: "
         << timeDynamic << " мкс" << endl;

    // Выводим суммы, чтобы результаты вычислений использовались
    cout << "\nКонтрольные суммы: "
         << sumStatic << " и " << sumDynamic << endl;

    // Освобождаем память динамического массива
    delete[] dynamicNumbers;

    return 0;
}

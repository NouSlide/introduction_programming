#include <iostream>
#include <windows.h>
using namespace std;


int countEven(int* arr, int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (*(arr + i) % 2 == 0)
            count++;
    }
    return count;
}


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int arr[] = {1, 2, 3, 4, 5}; // Пример входных данных
    int size = sizeof(arr) / sizeof(arr[0]);
    cout << "Кол-во четных элементов: " << countEven(arr, size); // Вывод: 2

    return 0;
}

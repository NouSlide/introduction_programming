#include <iostream>
#include <windows.h>
using namespace std;


void printValueAndAddress(int x) {
    int* ptr = &x;
    cout << "Адрес переменной: " << ptr << ". " << "Значение переменной: " << *ptr;

}


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int x = 10;

    printValueAndAddress(x);

    return 0;
}

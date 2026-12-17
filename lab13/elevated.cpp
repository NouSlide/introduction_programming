
#include <iostream>
#include <vector>
#include <windows.h>
using namespace std;

class SparseMatrix {
private:
    // Структура для хранения одного ненулевого элемента
    struct Element {
        int row;
        int col;
        int value;
    };

    int rows, cols;
    vector<Element> elements;

public:
    // Конструктор
    SparseMatrix(int r, int c) {
        rows = r;
        cols = c;
    }

    // Добавление элемента
    void addElement(int r, int c, int value) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            cout << "Ошибка: неверные координаты!" << endl;
            return;
        }

        // Если элемент равен нулю, не сохраняем его
        if (value == 0) {
            return;
        }

        // Проверяем, есть ли уже элемент в этой позиции
        for (int i = 0; i < elements.size(); i++) {
            if (elements[i].row == r && elements[i].col == c) {
                elements[i].value = value;
                return;
            }
        }

        Element el;
        el.row = r;
        el.col = c;
        el.value = value;

        elements.push_back(el);
    }

    // Вывод матрицы
    void print() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int value = 0;

                for (int k = 0; k < elements.size(); k++) {
                    if (elements[k].row == i && elements[k].col == j) {
                        value = elements[k].value;
                        break;
                    }
                }

                cout << value << "\t";
            }
            cout << endl;
        }
    }

    // Сложение двух матриц
    SparseMatrix add(const SparseMatrix& other) {
        if (rows != other.rows || cols != other.cols) {
            cout << "Ошибка: размеры матриц не совпадают!" << endl;
            return SparseMatrix(0, 0);
        }

        SparseMatrix result(rows, cols);

        for (int i = 0; i < elements.size(); i++) {
            result.addElement(
                elements[i].row,
                elements[i].col,
                elements[i].value
            );
        }

        for (int i = 0; i < other.elements.size(); i++) {
            int r = other.elements[i].row;
            int c = other.elements[i].col;
            int value = other.elements[i].value;

            bool found = false;

            for (int j = 0; j < result.elements.size(); j++) {
                if (result.elements[j].row == r &&
                    result.elements[j].col == c) {

                    result.elements[j].value += value;

                    // Если сумма стала нулём, удаляем элемент
                    if (result.elements[j].value == 0) {
                        result.elements.erase(result.elements.begin() + j);
                    }

                    found = true;
                    break;
                }
            }

            if (!found) {
                result.addElement(r, c, value);
            }
        }

        return result;
    }

    // Умножение матрицы на вектор
    vector<int> multiplyVector(const vector<int>& vec) {
        if (vec.size() != cols) {
            cout << "Ошибка: размер вектора не совпадает!" << endl;
            return vector<int>();
        }

        vector<int> result(rows, 0);

        for (int i = 0; i < elements.size(); i++) {
            int r = elements[i].row;
            int c = elements[i].col;
            int value = elements[i].value;

            result[r] += value * vec[c];
        }

        return result;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    SparseMatrix a(3, 3);
    SparseMatrix b(3, 3);

    // Заполнение первой матрицы
    a.addElement(0, 0, 2);
    a.addElement(0, 2, 5);
    a.addElement(1, 1, 3);
    a.addElement(2, 0, 4);

    // Заполнение второй матрицы
    b.addElement(0, 0, 1);
    b.addElement(0, 1, 6);
    b.addElement(1, 1, 2);
    b.addElement(2, 2, 7);

    cout << "Первая матрица:" << endl;
    a.print();

    cout << "\nВторая матрица:" << endl;
    b.print();

    // Сложение матриц
    SparseMatrix sum = a.add(b);

    cout << "\nСумма матриц:" << endl;
    sum.print();

    // Умножение первой матрицы на вектор
    vector<int> vec = { 1, 2, 3 };

    vector<int> result = a.multiplyVector(vec);

    cout << "\nРезультат умножения первой матрицы на вектор:" << endl;

    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << " ";
    }

    cout << endl;

    return 0;
}

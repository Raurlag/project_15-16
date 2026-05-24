#include <vector>
#include <algorithm>
#include <numeric>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <cctype>
#include <chrono>
#include <locale>
#include <Eigen/Dense>

using namespace std;
using namespace Eigen;

//ЗАДАНИЕ 1. STL

// 1.1 Простые задачи
vector<int> sortVector(vector<int> v) {
    sort(v.begin(), v.end());
    return v;
}

vector<int> reverseVector(vector<int> v) {
    reverse(v.begin(), v.end());
    return v;
}

int sum(vector<int> arr, int n) {
    return accumulate(arr.begin(), arr.begin() + n, 0);
}

int findFrequency(vector<int> arr, int x) {
    return count(arr.begin(), arr.end(), x);
}

// 1.2 Преобразование десятичных чисел в римские
string toRoman(int num) {
    vector<pair<int, string>> roman = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
        {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
        {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
    };

    string result;
    for (const auto& [value, symbol] : roman) {
        while (num >= value) {
            result += symbol;
            num -= value;
        }
    }
    return result;
}

// 1.3 Проверка ISBN-10
bool validate_isbn_10(string_view isbn) {
    string clean;
    for (char c : isbn) {
        if (isdigit(c))
            clean += c;
        else if (c != '-')
            return false;
    }

    if (clean.size() != 10)
        return false;

    int w = 10;
    int total = accumulate(clean.begin(), clean.end(), 0,
        [&w](int total, char c) {
            return total + w-- * static_cast<int>(c - '0');
        });

    return total % 11 == 0;
}

// 2.2 Решение матричного уравнения Ax = B (только пример 3×3)
void solveLinearSystem() {
    cout << "2.2 Решение матричного уравнения Ax = B\n";

    // Пример: Матрица 3×3
    cout << "\n--- Пример: Система 3x3 ---\n";

    MatrixXd A(3, 3);
    VectorXd B(3);

    // Система уравнений:
    // x + 2y + 3z = 14
    // 4x + 5y + 6z = 32
    // 7x + 8y + 10z = 50
    // Решение: x=1, y=2, z=3

    A << 1, 2, 3,
        4, 5, 6,
        7, 8, 10;

    B << 14, 32, 50;

    cout << "Матрица A:\n" << A << endl;
    cout << "\nВектор B:\n" << B << endl;

    // Решаем систему методом QR-разложения
    VectorXd x = A.colPivHouseholderQr().solve(B);

    cout << "\nРешение x:\n" << x << endl;

    // Проверка решения
    VectorXd check = A * x;
    cout << "\nПроверка A * x:\n" << check << endl;

    // Проверка правильности решения
    cout << "\nРешение верно: " << ((check.isApprox(B)) ? "ДА" : "НЕТ") << endl;
}

// 2.5 Транспонирование матрицы (только пример 3×4)
void transposeMatrix() {
    cout << "2.5 Транспонирование матрицы\n";

    // Пример: Матрица 3×4
    cout << "\n--- Пример: Матрица 3x4 ---\n";

    MatrixXd A(3, 4);

    // Заполняем матрицу числами
    A << 1, 2, 3, 4,
        5, 6, 7, 8,
        9, 10, 11, 12;

    cout << "Исходная матрица A (3x4):\n" << A << endl;

    MatrixXd A_T = A.transpose();

    cout << "\nТранспонированная матрица A^T (4x3):\n" << A_T << endl;

}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ЗАДАНИЕ 1: Работа с STL\n";

    // Демонстрация STL функций
    vector<int> arr = { 5, 2, 8, 2, 9, 2, 1, 5 };

    // 1.1 Простые задачи
    cout << "--- 1.1 Простые задачи ---\n";
    cout << "Исходный вектор: ";
    for (int x : arr) cout << x << " ";
    cout << endl;

    cout << "Сумма первых 5 элементов: " << sum(arr, 5) << endl;

    vector<int> sorted = sortVector(arr);
    cout << "Отсортированный: ";
    for (int x : sorted) cout << x << " ";
    cout << endl;

    vector<int> reversed = reverseVector(arr);
    cout << "Обратный порядок: ";
    for (int x : reversed) cout << x << " ";
    cout << endl;

    cout << "Частота числа 2: " << findFrequency(arr, 2) << endl;

    // 1.2 Римские числа
    cout << "\n--- 1.2 Римские числа ---\n";
    cout << "42 в римской системе: " << toRoman(42) << endl;
    cout << "1994 в римской системе: " << toRoman(1994) << endl;
    cout << "2024 в римской системе: " << toRoman(2024) << endl;
    cout << "58 в римской системе: " << toRoman(58) << endl;
    cout << "2025 в римской системе: " << toRoman(2025) << endl;

    // 1.3 ISBN
    cout << "\n--- 1.3 Проверка ISBN-10 ---\n";
    cout << "ISBN 0201633612: " << (validate_isbn_10("0201633612") ? "верный" : "неверный") << endl;
    cout << "ISBN 3-16-148410-0: " << (validate_isbn_10("3-16-148410-0") ? "верный" : "неверный") << endl;
    cout << "ISBN 0-201-63361-2: " << (validate_isbn_10("0-201-63361-2") ? "верный" : "неверный") << endl;
    cout << "ISBN 1234567890: " << (validate_isbn_10("1234567890") ? "верный" : "неверный") << endl;
    cout << "ISBN 5-02-013425-6: " << (validate_isbn_10("5-02-013425-6") ? "верный" : "неверный") << endl;

    // ==================== ЗАДАНИЕ 2 ====================
    cout << "\n\n";
    cout << "ЗАДАНИЕ 2: Работа с библиотекой Eigen\n";

    // 2.2 Решение матричного уравнения Ax = B
    solveLinearSystem();

    // 2.5 Транспонирование матрицы
    transposeMatrix();

    return 0;
}
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <clocale>

using namespace std;

bool isEven(int x) {
    return x % 2 == 0;
}

int main() {
    setlocale(LC_ALL, "Russian");

    ifstream file("input.txt");
    if (!file) {
        cout << "Файл input.txt не найден!\n";
        return 1;
    }
    vector<int> v;
    int temp;
    while (file >> temp) {
        v.push_back(temp);
    }
    file.close();

    // 1. Поиск числа n
    int n;
    cout << "Введите n: ";
    cin >> n;
    cout << "Количество n: " << count(v.begin(), v.end(), n) << "\nПозиции n: ";

    auto it = find(v.begin(), v.end(), n);
    while (it != v.end()) {
        cout << it - v.begin() << " ";
        it = find(it + 1, v.end(), n);
    }

    // 2. Чётные элементы и сумма
    int evenCount = count_if(v.begin(), v.end(), isEven);
    int oddCount = v.size() - evenCount;
    cout << "\nЧётных: " << evenCount << "\nПозиции чётных: ";

    it = find_if(v.begin(), v.end(), isEven);
    while (it != v.end()) {
        cout << it - v.begin() << " ";
        it = find_if(it + 1, v.end(), isEven);
    }

    int sum = 0;
    for (int x : v) {
        if (evenCount > oddCount) {
            if (isEven(x)) sum += x;
        }
        else {
            sum += x;
        }
    }
    cout << "\nСумма: " << sum << "\n";

    // 3. Сортировка и вывод
    cout << "Исходный: ";
    for (int x : v) cout << x << " ";

    sort(v.begin(), v.end());
    cout << "\nОтсортированный: ";
    for (int x : v) cout << x << " ";

    // 4. Перестановка первого и последнего
    if (v.size() >= 2) {
        swap(v.front(), v.back());
    }
    cout << "\nПосле swap: ";
    for (int x : v) cout << x << " ";

    return 0;
}
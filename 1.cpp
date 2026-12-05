#include <iostream>
#include <list>
#include <cmath>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

void printList(const string& title, const list<double>& l) {
    cout << title;
    if (l.empty()) cout << "(список порожній)";
    for (double x : l) cout << x << " ";
    cout << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int n;
    cout << "Введіть кількість елементів N (N > 0): ";
    while (!(cin >> n) || n <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка! N має бути додатним цілим числом. Повторіть: ";
    }

    list<double> numbers;
    cout << "Введіть " << n << " дійсних чисел: ";
    for (int i = 0; i < n; ++i) {
        double x;
        while (!(cin >> x)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Введіть дійсне число: ";
        }
        numbers.push_back(x);
    }

    printList("\nПочатковий список: ", numbers);

    // Вилучення елементів, дробова частина модуля яких > 0.5
    int removed = 0;
    auto it = numbers.begin();
    while (it != numbers.end()) {
        double absVal = fabs(*it);
        double fracPart = absVal - floor(absVal);

        if (fracPart > 0.5) {
            it = numbers.erase(it);
            ++removed;
        }
        else {
            ++it;
        }
    }

    printList("Після вилучення:   ", numbers);
    cout << "  (вилучено елементів: " << removed << ")\n";
    cout << "\nРезультуючий список: ";
    if (numbers.empty()) cout << "(список порожній)";
    for (double x : numbers) cout << x << " ";
    cout << endl;

    return 0;
}

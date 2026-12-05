# lz11

# Завдання 1
<img width="912" height="72" alt="image" src="https://github.com/user-attachments/assets/d2b345b0-d5cc-4aea-8cc7-0a8e783d2844" />

## Хід роботи
Налаштувати кодування консолі (UTF-8) і зчитати кількість елементів 
𝑁
N з перевіркою, щоб значення було додатним цілим числом.

Заповнити двозв'язний список std::list<double> дійсними числами, введеними з клавіатури, та вивести початковий список.

Пройти список за допомогою ітератора і для кожного елемента обчислити дробову частину його модуля (fabs(x) - floor(fabs(x))).

Видалити елементи, у яких ця дробова частина більша за 0.5, за допомогою erase(it) та підрахувати кількість вилучених елементів.

Вивести проміжний результат після вилучення та підсумковий список.

## Код
```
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
```

<img width="1917" height="930" alt="image" src="https://github.com/user-attachments/assets/fa288c08-fa20-493d-b94d-e1c8d62c1eea" />

# Завдання 2
<img width="917" height="106" alt="image" src="https://github.com/user-attachments/assets/de48be8a-6bf6-406f-b494-cf4517f463bc" />

## Хід роботи
Описати структуру Material із полями коду, назви, одиниці вимірювання та залишку, а також допоміжні функції для форматованого виведення таблиці з урахуванням UTF-8Створити двозв'язний список std::list<Material>, заповнити його початковими записами (не менше 5) та вивести списокДодати один запис на початок списку через push_front і один у кінець через push_back та вивести оновлений списокВідібрати й вивести записи, у яких залишок більший за 100Видалити зі списку матеріали з нульовим залишком через remove_if та показати результатВідсортувати список за полем назви методом sort і вивести підсумковий список   

## Код
```
#include <iostream>
#include <list>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Material {
    string code;
    string name;
    string unit;
    double stock;
};

// кількість символів у UTF-8 рядку (для рівного вирівнювання кирилиці)
size_t utf8Len(const string& s) {
    size_t n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) ++n;
    return n;
}

string pad(const string& s, size_t w) {
    size_t l = utf8Len(s);
    return l >= w ? s : s + string(w - l, ' ');
}

void printMaterials(const list<Material>& materials) {
    cout << pad("Код", 12) << pad("Назва", 24) << pad("Одиниця", 12) << "Залишок\n";
    cout << string(60, '-') << "\n";
    if (materials.empty()) {
        cout << "(список порожній)\n";
        return;
    }
    for (const Material& m : materials) {
        cout << pad(m.code, 12) << pad(m.name, 24)
             << pad(m.unit, 12) << m.stock << "\n";
    }
}

bool isZeroStock(const Material& m) {
    return m.stock == 0.0;
}

bool compareByName(const Material& a, const Material& b) {
    return a.name < b.name;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    list<Material> materials = {
        {"M-101", "Цемент М400",     "мішок",  150.0},
        {"M-102", "Пісок річковий",   "т",       45.5},
        {"M-103", "Арматура 12 мм",   "м",      240.0},
        {"M-104", "Фарба біла",       "л",        0.0},
        {"M-105", "Плитка керамічна", "м2",     120.0},
        {"M-106", "Гіпсокартон",      "лист",     0.0}
    };

    cout << "1) Початковий список матеріалів:\n";
    printMaterials(materials);

    materials.push_front({"M-100", "Щебінь", "т", 310.0});
    materials.push_back({"M-107", "Саморізи", "кг", 18.0});
    cout << "\n2) Після додавання запису на початок і в кінець:\n";
    printMaterials(materials);

    cout << "\n3) Матеріали із залишком > 100:\n";
    list<Material> filtered;
    for (const Material& m : materials) {
        if (m.stock > 100.0) {
            filtered.push_back(m);
        }
    }
    printMaterials(filtered);

    materials.remove_if(isZeroStock);
    cout << "\n4) Після видалення матеріалів з нульовим залишком:\n";
    printMaterials(materials);

    materials.sort(compareByName);
    cout << "\n5) Після сортування за назвою:\n";
    printMaterials(materials);

    return 0;
}
```
<img width="1915" height="927" alt="image" src="https://github.com/user-attachments/assets/70e7e4bd-475e-4b2a-9714-2ed484b79dc4" />

# Висновок 
Під час виконання лабораторної роботи № 11 для 15-го варіанта реалізовано обробку двозв'язного списку std::list<double> за допомогою ітераторів (вилучення елементів, дробова частина модуля яких перевищує 0.5), а також опрацювання списку структур Material (push_front, push_back, фільтрація за залишком > 100, видалення записів із нульовим залишком через remove_if та сортування за назвою методом sort) із наочним виведенням результатів кожного етапу.



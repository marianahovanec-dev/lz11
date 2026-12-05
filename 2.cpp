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

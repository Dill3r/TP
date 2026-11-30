#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include "CyclicList.h"

using namespace std;

// ---------------------------------------------------------------
// Ввод с проверкой
// ---------------------------------------------------------------

static bool readInt(const char* prompt, int& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) return true;
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка ввода, введите целое число.\n";
    }
}

static bool readDouble(const char* prompt, double& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) return true;
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка ввода, введите число.\n";
    }
}

static const char* yesNo(bool x) { return x ? "да" : "нет"; }

static void printAll(const CyclicList& a, const CyclicList& b, const CyclicList& c) {
    cout << "a = " << a << "\nb = " << b << "\nc = " << c << '\n';
}

// Возврат объекта по ССЫЛКЕ: выбранный пользователем список возвращается без копирования.
static CyclicList& chooseList(CyclicList& a, CyclicList& b, CyclicList& c, const char* prompt) {
    int n;
    while (true) {
        if (!readInt(prompt, n)) return a;   // конец ввода
        if (n == 1) return a;
        if (n == 2) return b;
        if (n == 3) return c;
        cout << "Нужно число от 1 до 3 (1 - a, 2 - b, 3 - c)\n";
    }
}

// ---------------------------------------------------------------
// Передача и возврат объектов: по значению, по указателю, по ссылке
// ---------------------------------------------------------------

static void modifyByValue(CyclicList l, double v) {          // получает КОПИЮ
    l.addToEnd(v);
    cout << "   Внутри функции (работа с копией): " << l << '\n';
}

static void modifyByReference(CyclicList& l, double v) {     // получает сам объект
    l.addToEnd(v);
}

static void modifyByPointer(CyclicList* l, double v) {       // получает адрес объекта
    if (l != nullptr)
        l->addToEnd(v);
}

static CyclicList copyByValue(const CyclicList& src) {       // возврат по значению
    return src;
}

static CyclicList* copyByPointer(const CyclicList& src) {    // возврат по указателю (память в куче)
    return new CyclicList(src);
}

static CyclicList& longerOf(CyclicList& x, CyclicList& y, CyclicList& z) {   // возврат по ссылке
    CyclicList* best = &x;
    if (y.getSize() > best->getSize()) best = &y;
    if (z.getSize() > best->getSize()) best = &z;
    return *best;
}

static void doPassDemo(CyclicList& a, CyclicList& b, CyclicList& c) {
    CyclicList& l = chooseList(a, b, c, "Выберите список для демонстрации (1 - a, 2 - b, 3 - c): ");
    double v;
    if (!readDouble("Введите число, которое будут добавлять функции: ", v)) return;

    cout << "\nИсходный список: " << l << '\n';

    cout << "\n1) Передача по значению (функция меняет копию):\n";
    modifyByValue(l, v);
    cout << "   После вызова исходный список: " << l << "  (не изменился)\n";

    cout << "\n2) Передача по ссылке (меняется оригинал):\n";
    modifyByReference(l, v);
    cout << "   После вызова: " << l << '\n';

    cout << "\n3) Передача по указателю (меняется оригинал):\n";
    modifyByPointer(&l, v);
    cout << "   После вызова: " << l << '\n';

    cout << "\n4) Возврат по значению (создаётся копия):\n";
    CyclicList byValue = copyByValue(l);
    cout << "   " << byValue << '\n';

    cout << "\n5) Возврат по указателю (объект создан в куче и потом удаляется):\n";
    CyclicList* byPointer = copyByPointer(l);
    cout << "   " << *byPointer << '\n';
    delete byPointer;

    cout << "\n6) Возврат по ссылке (самый длинный из a, b, c):\n";
    CyclicList& longest = longerOf(a, b, c);
    cout << "   " << longest << '\n';
}

// ---------------------------------------------------------------
// Подменю
// ---------------------------------------------------------------

static void doCompare(CyclicList& a, CyclicList& b, CyclicList& c) {
    CyclicList& x = chooseList(a, b, c, "Первый список x (1 - a, 2 - b, 3 - c): ");
    CyclicList& y = chooseList(a, b, c, "Второй список y (1 - a, 2 - b, 3 - c): ");
    cout << "x = " << x << "\ny = " << y << '\n';
    cout << "(сравнение как в словаре: по элементам слева направо, при совпадении общей части\n"
            " больше тот список, в котором элементов больше)\n";
    cout << "x == y : " << yesNo(x == y) << '\n';
    cout << "x != y : " << yesNo(x != y) << '\n';
    cout << "x >  y : " << yesNo(x > y) << '\n';
    cout << "x <  y : " << yesNo(x < y) << '\n';
    cout << "x >= y : " << yesNo(x >= y) << '\n';
    cout << "x <= y : " << yesNo(x <= y) << '\n';
}

static void doArithmetic(CyclicList& a, CyclicList& b, CyclicList& c) {
    cout << "1 - a = b + c\n2 - a = b - c\n3 - a = b * c\n4 - a = b / c\n";
    int k;
    if (!readInt("Ваш выбор: ", k)) return;
    switch (k) {
    case 1: a = b + c; break;
    case 2: a = b - c; break;
    case 3: a = b * c; break;
    case 4: a = b / c; break;
    default:
        cout << "Нет такого пункта\n";
        return;
    }
    cout << "(операция выполняется поэлементно, длина результата равна длине более короткого списка)\n";
    printAll(a, b, c);
}

static void doUnary(CyclicList& a, CyclicList& b) {
    cout << "1 - a = ++b  (добавить число в конец b)\n"
            "2 - a = b++  (добавить число в начало b)\n"
            "3 - a = --b  (удалить последний элемент b)\n"
            "4 - a = b--  (удалить первый элемент b)\n";
    int k;
    if (!readInt("Ваш выбор: ", k)) return;
    if (k < 1 || k > 4) {
        cout << "Нет такого пункта\n";
        return;
    }
    cout << "До:\n  a = " << a << "\n  b = " << b << '\n';
    switch (k) {
    case 1: a = ++b; break;
    case 2: a = b++; break;
    case 3: a = --b; break;
    case 4: a = b--; break;
    }
    cout << "После:\n  a = " << a << "\n  b = " << b << '\n';
}

// ---------------------------------------------------------------
// main
// ---------------------------------------------------------------

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    CyclicList a, b, c;
    int choice;

    while (true) {
        cout << "\n===== Однонаправленный циклический список =====\n"
                " 1 - Создать случайный список\n"
                " 2 - Ввести список с клавиатуры            (оператор >>)\n"
                " 3 - Показать списки a, b, c                (оператор <<)\n"
                " 4 - Добавить число в конец                 (++l)\n"
                " 5 - Добавить число в начало                (l++)\n"
                " 6 - Удалить первый элемент                 (l--)\n"
                " 7 - Удалить последний элемент              (--l)\n"
                " 8 - Получить элемент по номеру             (l[i])\n"
                " 9 - Изменить элемент по номеру             (l[i] = x)\n"
                "10 - Получить подсписок                     (l())\n"
                "11 - Очистить (обнулить) список\n"
                "12 - Присвоить один список другому          (x = y)\n"
                "13 - Сравнить два списка                    (==, !=, >, <, >=, <=)\n"
                "14 - Арифметика: a = b + c, - , *, /\n"
                "15 - Унарные операции: a = ++b, b++, --b, b--\n"
                "16 - Передача и возврат объектов (по значению, указателю, ссылке)\n"
                " 0 - Выход\n";
        if (!readInt("Ваш выбор: ", choice)) return 0;

        switch (choice) {
        case 1: {
            CyclicList& l = chooseList(a, b, c, "Какой список создать (1 - a, 2 - b, 3 - c): ");
            int maxCount, lo, hi;
            if (!readInt("Максимально возможное число элементов: ", maxCount)) return 0;
            if (!readInt("Минимальное значение элемента: ", lo)) return 0;
            if (!readInt("Максимальное значение элемента: ", hi)) return 0;
            l = CyclicList(maxCount, lo, hi);   // возврат по значению + присваивание
            cout << "Создан список: " << l << '\n';
            break;
        }
        case 2: {
            CyclicList& l = chooseList(a, b, c, "Какой список ввести (1 - a, 2 - b, 3 - c): ");
            cout << "Введите количество элементов, а затем сами элементы (через пробел или Enter):\n";
            if (cin >> l) {
                cout << "Список введён: " << l << '\n';
            } else {
                if (cin.eof()) return 0;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода, список не изменён\n";
            }
            break;
        }
        case 3:
            printAll(a, b, c);
            break;
        case 4: {
            CyclicList& l = chooseList(a, b, c, "Какой список (1 - a, 2 - b, 3 - c): ");
            ++l;
            cout << "Список: " << l << '\n';
            break;
        }
        case 5: {
            CyclicList& l = chooseList(a, b, c, "Какой список (1 - a, 2 - b, 3 - c): ");
            l++;
            cout << "Список: " << l << '\n';
            break;
        }
        case 6: {
            CyclicList& l = chooseList(a, b, c, "Какой список (1 - a, 2 - b, 3 - c): ");
            if (l.isEmpty()) {
                cout << "Список пуст\n";
            } else {
                l--;
                cout << "Список: " << l << '\n';
            }
            break;
        }
        case 7: {
            CyclicList& l = chooseList(a, b, c, "Какой список (1 - a, 2 - b, 3 - c): ");
            if (l.isEmpty()) {
                cout << "Список пуст\n";
            } else {
                --l;
                cout << "Список: " << l << '\n';
            }
            break;
        }
        case 8: {
            CyclicList& l = chooseList(a, b, c, "Какой список (1 - a, 2 - b, 3 - c): ");
            if (l.isEmpty()) {
                cout << "Список пуст\n";
                break;
            }
            cout << "Список: " << l << '\n';
            int n;
            if (!readInt("Номер элемента (с 1): ", n)) return 0;
            if (n < 1 || n > l.getSize())
                cout << "Нет элемента с таким номером (в списке " << l.getSize() << " эл.)\n";
            else
                cout << "Элемент №" << n << " = " << l[n - 1] << '\n';
            break;
        }
        case 9: {
            CyclicList& l = chooseList(a, b, c, "Какой список (1 - a, 2 - b, 3 - c): ");
            if (l.isEmpty()) {
                cout << "Список пуст\n";
                break;
            }
            cout << "Список: " << l << '\n';
            int n;
            double x;
            if (!readInt("Номер элемента (с 1): ", n)) return 0;
            if (n < 1 || n > l.getSize()) {
                cout << "Нет элемента с таким номером (в списке " << l.getSize() << " эл.)\n";
                break;
            }
            if (!readDouble("Новое значение: ", x)) return 0;
            l[n - 1] = x;
            cout << "Список: " << l << '\n';
            break;
        }
        case 10: {
            CyclicList& l = chooseList(a, b, c, "Какой список (1 - a, 2 - b, 3 - c): ");
            cout << "1 - по умолчанию (с 1 по 5 элемент)\n2 - указать свои границы\n";
            int k;
            if (!readInt("Ваш выбор: ", k)) return 0;
            CyclicList sub;
            if (k == 2) {
                int from, to;
                if (!readInt("С какого номера: ", from)) return 0;
                if (!readInt("По какой номер: ", to)) return 0;
                sub = l(from, to);
            } else {
                sub = l();
            }
            cout << "Список:   " << l << "\nПодсписок: " << sub << '\n';
            break;
        }
        case 11: {
            CyclicList& l = chooseList(a, b, c, "Какой список очистить (1 - a, 2 - b, 3 - c): ");
            l.clear();
            cout << "Список очищен: " << l << '\n';
            break;
        }
        case 12: {
            CyclicList& dst = chooseList(a, b, c, "Куда присвоить (1 - a, 2 - b, 3 - c): ");
            CyclicList& src = chooseList(a, b, c, "Что присвоить (1 - a, 2 - b, 3 - c): ");
            dst = src;
            printAll(a, b, c);
            break;
        }
        case 13:
            doCompare(a, b, c);
            break;
        case 14:
            doArithmetic(a, b, c);
            break;
        case 15:
            doUnary(a, b);
            break;
        case 16:
            doPassDemo(a, b, c);
            break;
        case 0:
            return 0;
        default:
            cout << "Нет такого пункта меню\n";
        }
    }
}

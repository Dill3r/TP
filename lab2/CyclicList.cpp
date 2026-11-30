#include "CyclicList.h"
#include <cstdlib>
#include <limits>

// ---------------------------------------------------------------
// Приватные вспомогательные методы
// ---------------------------------------------------------------

void CyclicList::removeFirst() {
    if (last == nullptr)
        return;
    ListNode* first = last->getNext();
    if (first == last)
        last = nullptr;                      // был единственный элемент
    else
        last->setNext(first->getNext());     // замыкаем кольцо в обход первого
    delete first;
    --size;
}

void CyclicList::removeLast() {
    if (last == nullptr)
        return;
    if (last->getNext() == last) {           // единственный элемент
        delete last;
        last = nullptr;
    } else {
        // список односвязный, поэтому предыдущий элемент ищем обходом
        ListNode* prev = last->getNext();
        while (prev->getNext() != last)
            prev = prev->getNext();
        prev->setNext(last->getNext());      // замыкаем кольцо в обход последнего
        delete last;
        last = prev;
    }
    --size;
}

ListNode* CyclicList::nodeAt(int index) const {
    if (last == nullptr)
        return nullptr;
    int i = ((index % size) + size) % size;  // индекс по кругу, в том числе отрицательный
    ListNode* cur = last->getNext();         // первый элемент
    while (i-- > 0)
        cur = cur->getNext();
    return cur;
}

void CyclicList::copyFrom(const CyclicList& other) {
    clear();
    if (other.last == nullptr)
        return;
    ListNode* cur = other.last->getNext();
    for (int i = 0; i < other.size; ++i) {
        addToEnd(cur->getData());            // копии значений, свои узлы
        cur = cur->getNext();
    }
}

// Сравнение как в словаре: сначала по элементам слева направо,
// если общая часть совпала - больше тот список, где элементов больше.
int CyclicList::compare(const CyclicList& x, const CyclicList& y) {
    int n = x.size < y.size ? x.size : y.size;
    ListNode* p = x.last ? x.last->getNext() : nullptr;
    ListNode* q = y.last ? y.last->getNext() : nullptr;
    for (int i = 0; i < n; ++i) {
        if (p->getData() < q->getData()) return -1;
        if (p->getData() > q->getData()) return 1;
        p = p->getNext();
        q = q->getNext();
    }
    if (x.size < y.size) return -1;
    if (x.size > y.size) return 1;
    return 0;
}

// Поэлементная операция над двумя списками. Длина результата равна длине более короткого списка.
CyclicList CyclicList::combine(const CyclicList& x, const CyclicList& y, char op) {
    CyclicList result;
    int n = x.size < y.size ? x.size : y.size;
    if (n == 0)
        return result;

    ListNode* p = x.last->getNext();
    ListNode* q = y.last->getNext();
    for (int i = 0; i < n; ++i) {
        double u = p->getData();
        double v = q->getData();
        double r = 0;
        switch (op) {
        case '+': r = u + v; break;
        case '-': r = u - v; break;
        case '*': r = u * v; break;
        case '/':
            if (v == 0) {
                std::cout << "Предупреждение: деление на ноль в позиции " << (i + 1)
                          << ", результат принят равным 0\n";
                r = 0;
            } else {
                r = u / v;
            }
            break;
        }
        result.addToEnd(r);
        p = p->getNext();
        q = q->getNext();
    }
    return result;
}

// ---------------------------------------------------------------
// Конструкторы и деструктор
// ---------------------------------------------------------------

CyclicList::CyclicList() : last(nullptr), size(0) {}

// Размер: случайный от 1 до maxCount. Значения: случайные целые от minValue до maxValue.
CyclicList::CyclicList(int maxCount, int minValue, int maxValue) : last(nullptr), size(0) {
    if (maxCount < 1)
        maxCount = 1;
    if (minValue > maxValue) {
        int t = minValue;
        minValue = maxValue;
        maxValue = t;
    }
    long long range = static_cast<long long>(maxValue) - minValue + 1;
    int count = std::rand() % maxCount + 1;
    for (int i = 0; i < count; ++i)
        addToEnd(static_cast<double>(minValue + std::rand() % range));
}

CyclicList::CyclicList(const CyclicList& other) : last(nullptr), size(0) {
    copyFrom(other);
}

CyclicList::~CyclicList() {
    clear();
}

// ---------------------------------------------------------------
// get / set и вспомогательные методы
// ---------------------------------------------------------------

int CyclicList::getSize() const { return size; }
bool CyclicList::isEmpty() const { return last == nullptr; }

double CyclicList::get(int index) const {
    ListNode* n = nodeAt(index);
    return n ? n->getData() : 0.0;
}

void CyclicList::set(int index, double value) {
    ListNode* n = nodeAt(index);
    if (n)
        n->setData(value);
}

void CyclicList::addToEnd(double value) {
    ListNode* n = new ListNode(value);
    if (last == nullptr) {
        n->setNext(n);                       // единственный элемент ссылается сам на себя
    } else {
        n->setNext(last->getNext());         // новый элемент указывает на первый
        last->setNext(n);
    }
    last = n;                                // новый элемент стал последним
    ++size;
}

void CyclicList::addToBegin(double value) {
    ListNode* n = new ListNode(value);
    if (last == nullptr) {
        n->setNext(n);
        last = n;
    } else {
        n->setNext(last->getNext());         // новый элемент указывает на бывший первый
        last->setNext(n);                    // последний теперь указывает на новый первый
    }
    ++size;
}

void CyclicList::clear() {
    while (last != nullptr)
        removeFirst();
}

// ---------------------------------------------------------------
// Унарные операторы
// ---------------------------------------------------------------

// Чтение числа с клавиатуры (общая для ++ функция, не входящая в интерфейс класса)
static bool askNumber(const char* prompt, double& value) {
    std::cout << prompt;
    while (!(std::cin >> value)) {
        if (std::cin.eof())
            return false;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода, введите число: ";
    }
    return true;
}

CyclicList& CyclicList::operator++() {
    double v;
    if (askNumber("Введите число для добавления в конец списка: ", v))
        addToEnd(v);
    return *this;                            // префиксная форма возвращает уже изменённый объект
}

CyclicList CyclicList::operator++(int) {
    CyclicList old(*this);                   // запоминаем состояние до изменения
    double v;
    if (askNumber("Введите число для добавления в начало списка: ", v))
        addToBegin(v);
    return old;                              // постфиксная форма возвращает старое значение
}

CyclicList& CyclicList::operator--() {
    removeLast();
    return *this;
}

CyclicList operator--(CyclicList& list, int) {
    CyclicList old(list);
    list.removeFirst();                      // дружественная функция имеет доступ к private
    return old;
}

// ---------------------------------------------------------------
// Присваивание
// ---------------------------------------------------------------

CyclicList& CyclicList::operator=(const CyclicList& other) {
    if (this != &other)                      // защита от самоприсваивания a = a
        copyFrom(other);
    return *this;
}

// ---------------------------------------------------------------
// Сравнение
// ---------------------------------------------------------------

bool operator==(const CyclicList& x, const CyclicList& y) { return CyclicList::compare(x, y) == 0; }
bool operator!=(const CyclicList& x, const CyclicList& y) { return CyclicList::compare(x, y) != 0; }
bool operator>(const CyclicList& x, const CyclicList& y)  { return CyclicList::compare(x, y) > 0; }
bool operator<(const CyclicList& x, const CyclicList& y)  { return CyclicList::compare(x, y) < 0; }
bool operator>=(const CyclicList& x, const CyclicList& y) { return CyclicList::compare(x, y) >= 0; }
bool operator<=(const CyclicList& x, const CyclicList& y) { return CyclicList::compare(x, y) <= 0; }

// ---------------------------------------------------------------
// Доступ к элементам и подсписок
// ---------------------------------------------------------------

// Индекс берётся по кругу, поэтому выход за границы невозможен.
// Для пустого списка возвращается ссылка на служебное значение 0.
double& CyclicList::operator[](int index) {
    ListNode* n = nodeAt(index);
    if (n)
        return n->getDataRef();
    static double dummy;
    dummy = 0;
    return dummy;
}

const double& CyclicList::operator[](int index) const {
    ListNode* n = nodeAt(index);
    if (n)
        return n->getDataRef();
    static const double zero = 0;
    return zero;
}

// Подсписок с from-го по to-й элемент (номера с 1). Границы подгоняются под размер списка.
CyclicList CyclicList::operator()(int from, int to) const {
    CyclicList result;
    if (from < 1)
        from = 1;
    if (to > size)
        to = size;
    if (from > to)
        return result;

    ListNode* cur = last->getNext();
    for (int i = 1; i < from; ++i)
        cur = cur->getNext();
    for (int i = from; i <= to; ++i) {
        result.addToEnd(cur->getData());
        cur = cur->getNext();
    }
    return result;
}

// ---------------------------------------------------------------
// Арифметика
// ---------------------------------------------------------------

CyclicList CyclicList::operator+(const CyclicList& other) const { return combine(*this, other, '+'); }
CyclicList CyclicList::operator-(const CyclicList& other) const { return combine(*this, other, '-'); }
CyclicList CyclicList::operator*(const CyclicList& other) const { return combine(*this, other, '*'); }
CyclicList CyclicList::operator/(const CyclicList& other) const { return combine(*this, other, '/'); }

// ---------------------------------------------------------------
// Ввод и вывод в поток
// ---------------------------------------------------------------

std::ostream& operator<<(std::ostream& out, const CyclicList& list) {
    if (list.last == nullptr) {
        out << "[пусто]";
        return out;
    }
    out << '[';
    ListNode* cur = list.last->getNext();
    for (int i = 0; i < list.size; ++i) {
        out << cur->getData() << " -> ";
        cur = cur->getNext();
    }
    out << "(к началу)]";
    return out;
}

// Формат ввода: сначала количество элементов, затем сами элементы.
// Читаем во временный список: при ошибке ввода исходный список не меняется.
std::istream& operator>>(std::istream& in, CyclicList& list) {
    int n;
    if (!(in >> n))
        return in;
    if (n < 0) {
        in.setstate(std::ios::failbit);
        return in;
    }
    CyclicList tmp;
    for (int i = 0; i < n; ++i) {
        double v;
        if (!(in >> v))
            return in;
        tmp.addToEnd(v);
    }
    list = tmp;
    return in;
}

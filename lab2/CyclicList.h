#ifndef CYCLICLIST_H
#define CYCLICLIST_H

#include <iostream>
#include "ListNode.h"

// Однонаправленный циклический список.
// Хранится указатель на ПОСЛЕДНИЙ элемент, а last->next - это первый элемент.
// Так добавление в начало и в конец выполняется без обхода списка.
class CyclicList {
private:
    ListNode* last;   // последний элемент (nullptr, если список пуст)
    int       size;   // количество элементов

    void      removeFirst();                  // удалить первый элемент
    void      removeLast();                   // удалить последний элемент
    ListNode* nodeAt(int index) const;        // элемент по индексу (индекс берётся по кругу)
    void      copyFrom(const CyclicList& other);
    static int         compare(const CyclicList& x, const CyclicList& y);   // -1, 0, 1
    static CyclicList  combine(const CyclicList& x, const CyclicList& y, char op);

public:
    // --- конструкторы и деструктор ---
    CyclicList();                                                       // пустой список
    explicit CyclicList(int maxCount, int minValue, int maxValue);      // случайные размер и значения
    CyclicList(const CyclicList& other);                                // копирования
    ~CyclicList();

    // --- get / set и вспомогательные методы ---
    int    getSize() const;
    bool   isEmpty() const;
    double get(int index) const;
    void   set(int index, double value);
    void   addToEnd(double value);
    void   addToBegin(double value);
    void   clear();

    // --- унарные операторы ---
    CyclicList& operator++();        // префиксный ++: добавить число (ввод с клавиатуры) в конец
    CyclicList  operator++(int);     // постфиксный ++: добавить число (ввод с клавиатуры) в начало
    CyclicList& operator--();        // префиксный --: удалить последний элемент
    friend CyclicList operator--(CyclicList& list, int);   // постфиксный --: удалить первый элемент

    // --- присваивание ---
    CyclicList& operator=(const CyclicList& other);

    // --- сравнение (дружественные функции) ---
    friend bool operator==(const CyclicList& x, const CyclicList& y);
    friend bool operator!=(const CyclicList& x, const CyclicList& y);
    friend bool operator>(const CyclicList& x, const CyclicList& y);
    friend bool operator<(const CyclicList& x, const CyclicList& y);
    friend bool operator>=(const CyclicList& x, const CyclicList& y);
    friend bool operator<=(const CyclicList& x, const CyclicList& y);

    // --- доступ к элементам и подсписок ---
    double&       operator[](int index);
    const double& operator[](int index) const;
    CyclicList    operator()(int from = 1, int to = 5) const;   // подсписок (по умолчанию с 1 по 5 элемент)

    // --- арифметика с другим списком (поэлементно) ---
    CyclicList operator+(const CyclicList& other) const;
    CyclicList operator-(const CyclicList& other) const;
    CyclicList operator*(const CyclicList& other) const;
    CyclicList operator/(const CyclicList& other) const;

    // --- ввод и вывод в поток ---
    friend std::ostream& operator<<(std::ostream& out, const CyclicList& list);
    friend std::istream& operator>>(std::istream& in, CyclicList& list);
};

#endif

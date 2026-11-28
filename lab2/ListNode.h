#ifndef LISTNODE_H
#define LISTNODE_H

// Элемент однонаправленного списка: значение и ссылка на следующий элемент.
class ListNode {
private:
    double    data;
    ListNode* next;

public:
    ListNode();                                                    // без параметров
    explicit ListNode(double value, ListNode* nextNode = nullptr); // с параметрами (аргумент по умолчанию)
    ListNode(const ListNode& other);                               // копирования
    ~ListNode();

    double    getData() const;
    void      setData(double value);
    double&   getDataRef();            // ссылка на значение (нужна для оператора [])
    ListNode* getNext() const;
    void      setNext(ListNode* nextNode);
};

#endif

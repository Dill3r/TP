#include "ListNode.h"

ListNode::ListNode() : data(0), next(nullptr) {}

ListNode::ListNode(double value, ListNode* nextNode) : data(value), next(nextNode) {}

// Копия элемента получает только значение. Ссылка next обнуляется:
// копия не должна "прицепляться" к чужой цепочке элементов.
ListNode::ListNode(const ListNode& other) : data(other.data), next(nullptr) {}

// Элемент не владеет следующим элементом, поэтому next здесь не удаляется:
// за освобождение памяти отвечает список.
ListNode::~ListNode() {}

double ListNode::getData() const { return data; }
void ListNode::setData(double value) { data = value; }
double& ListNode::getDataRef() { return data; }
ListNode* ListNode::getNext() const { return next; }
void ListNode::setNext(ListNode* nextNode) { next = nextNode; }

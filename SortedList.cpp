#include "SortedList.h"
#include <sstream>
#include <stdexcept>
using namespace std;
using namespace SortedDS;

struct SortedList::Impl {
    struct Node {
        int data;
        Node* next;
        Node(int val) : data(val), next(nullptr) {}
    };
    Node* head;
    int size;
};

SortedList::SortedList() {
    pImpl = new Impl();
    pImpl->head = nullptr;
    pImpl->size = 0;
}

SortedList::SortedList(const SortedList& other) {
    pImpl = new Impl();
    pImpl->head = nullptr;
    pImpl->size = 0;
    Impl::Node* cur = other.pImpl->head;
    while (cur != nullptr) {
        *this += cur->data;
        cur = cur->next;
    }
}

SortedList& SortedList::operator=(const SortedList& other) {
    if (this == &other) return *this;
    !(*this);
    Impl::Node* cur = other.pImpl->head;
    while (cur != nullptr) {
        *this += cur->data;
        cur = cur->next;
    }
    return *this;
}

SortedList::~SortedList() {
    !(*this);
    delete pImpl;
}


SortedList& SortedList::operator+=(int value) {
    Impl::Node* newNode = new Impl::Node(value);

    if (pImpl->head == nullptr || value < pImpl->head->data) {
        newNode->next = pImpl->head;
        pImpl->head = newNode;
    } else {
        Impl::Node* cur = pImpl->head;
        while (cur->next != nullptr && cur->next->data <= value) {
            cur = cur->next;
        }
        newNode->next = cur->next;
        cur->next = newNode;
    }
    pImpl->size++;
    return *this;
}


SortedList& SortedList::operator-=(int value) {
    if (pImpl->head == nullptr)
        throw invalid_argument("ERROR: list is empty");

    if (pImpl->head->data == value) {
        Impl::Node* tmp = pImpl->head;
        pImpl->head = pImpl->head->next;
        delete tmp;
        pImpl->size--;
        return *this;
    }

    Impl::Node* cur = pImpl->head;
    while (cur->next != nullptr && cur->next->data != value) {
        cur = cur->next;
    }

    if (cur->next == nullptr)
        throw invalid_argument("ERROR: number doesn't exist!");

    Impl::Node* tmp = cur->next;
    cur->next = tmp->next;
    delete tmp;
    pImpl->size--;
    return *this;
}


SortedList& SortedList::operator*=(pair<int,int> p) {
    int oldVal = p.first;
    int newVal = p.second;

    bool found = false;
    Impl::Node* cur = pImpl->head;
    while (cur != nullptr) {
        if (cur->data == oldVal) { found = true; break; }
        cur = cur->next;
    }
    if (!found)
        throw invalid_argument("ERROR: number doesn't exist!");

    *this -= oldVal;
    *this += newVal;
    return *this;
}

SortedList& SortedList::operator%=(pair<int,int> p) {
    return *this *= p;
}

SortedList& SortedList::operator!() {
    while (pImpl->head != nullptr) {
        Impl::Node* tmp = pImpl->head;
        pImpl->head = pImpl->head->next;
        delete tmp;
    }
    pImpl->size = 0;
    return *this;
}

int SortedList::operator[](int value) const {
    int index = 0;
    Impl::Node* cur = pImpl->head;
    while (cur != nullptr) {
        if (cur->data == value) return index;
        if (value < cur->data) return -1;
        cur = cur->next;
        index++;
    }
    return -1;
}


bool SortedList::operator==(const SortedList& other) const {
    if (pImpl->size != other.pImpl->size) return false;
    Impl::Node* a = pImpl->head;
    Impl::Node* b = other.pImpl->head;
    while (a != nullptr) {
        if (a->data != b->data) return false;
        a = a->next;
        b = b->next;
    }
    return true;
}

bool SortedList::operator!=(const SortedList& other) const {
    return !(*this == other);
}

bool SortedList::operator<(const SortedList& other) const {
    Impl::Node* a = pImpl->head;
    Impl::Node* b = other.pImpl->head;
    while (a != nullptr && b != nullptr) {
        if (a->data < b->data) return true;
        if (a->data > b->data) return false;
        a = a->next;
        b = b->next;
    }
    return (a == nullptr && b != nullptr);
}

bool SortedList::operator<=(const SortedList& other) const {
    return !(other < *this);
}

bool SortedList::operator>(const SortedList& other) const {
    return other < *this;
}

bool SortedList::operator>=(const SortedList& other) const {
    return !(*this < other);
}

int SortedList::getSize() const {
    return pImpl->size;
}

bool SortedList::isEmpty() const {
    return pImpl->size == 0;
}

string SortedList::toString() const {
    stringstream ss;
    ss << "SortedList [size=" << pImpl->size << "] { ";
    Impl::Node* cur = pImpl->head;
    while (cur != nullptr) {
        ss << cur->data;
        if (cur->next != nullptr) ss << ", ";
        cur = cur->next;
    }
    ss << " }";
    return ss.str();
}

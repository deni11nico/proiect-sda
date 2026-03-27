#include <iostream>
#include "IteratorMultime.h"

template<typename T>
IteratorMultime<T>::IteratorMultime(const TranzactieMultime<T>& m) : multime(m), currentNode(nullptr) {
    first();
}

template<typename T>
IteratorMultime<T>::IteratorMultime(const IteratorMultime<T>& other) : multime(other.multime), currentNode(other.currentNode) {}

template<typename T>
IteratorMultime<T>& IteratorMultime<T>::operator=(const IteratorMultime<T>& other) {
    if (this != &other) {
        currentNode = other.currentNode;
    }
    return *this;
}

template<typename T>
void IteratorMultime<T>::first() {
    currentNode = multime.head;
}

template<typename T>
void IteratorMultime<T>::next() {
    if (currentNode != nullptr) {
        currentNode = currentNode->next;
    }
}

template<typename T>
bool IteratorMultime<T>::valid() const {
    return currentNode != nullptr;
}

template<typename T>
T IteratorMultime<T>::current_value() const {
    if (!valid()) {
        throw std::runtime_error("Invalid iterator position!");
    }
    return currentNode->data;
} 
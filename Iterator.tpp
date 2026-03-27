#include <iostream>

template<typename T>
Iterator<T>::Iterator() : current(nullptr) {}

template<typename T>
Iterator<T>::Iterator(const Collection<T>& c) : colection(c) {
    first();
}

template<typename T>
Iterator<T>::Iterator(const Iterator<T>& other) : colection(other.colection) {
    if (other.current == nullptr) {
        current = nullptr;
    } else {
        first();
        while (current != nullptr && current->data.valoare != other.current->data.valoare) {
            next();
        }
    }
}

template<typename T>
Iterator<T>& Iterator<T>::operator=(const Iterator<T>& other) {
    if (this != &other) {
        colection = other.colection;
        if (other.current == nullptr) {
            current = nullptr;
        } else {
            first();
            while (current != nullptr && current->data.valoare != other.current->data.valoare) {
                next();
            }
        }
    }
    return *this;
}

template<typename T>
void Iterator<T>::init(Collection<T> col) {
    colection = col;
    first();
}

template<typename T>
void Iterator<T>::first() {
    current = colection.head;
}

template<typename T>
void Iterator<T>::next() {
    if (current != nullptr) {
        current = current->next;
    }
}

template<typename T>
bool Iterator<T>::valid() {
    return current != nullptr;
}

template<typename T>
T Iterator<T>::current_value() {
    if (!valid()) {
        throw std::runtime_error("Iterator invalid!");
    }
    return current->data.valoare;
}

template<typename T>
int Iterator<T>::current_occurrences() {
    if (!valid()) {
        throw std::runtime_error("Iterator invalid!");
    }
    return current->data.frecventa;
}

template<typename T>
Collection<T>& Iterator<T>::getCollection() {
    return colection;
} 
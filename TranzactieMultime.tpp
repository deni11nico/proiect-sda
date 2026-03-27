#include <iostream>
#include "TranzactieMultime.h"

template<typename T>
TranzactieMultime<T>::TranzactieMultime(Comparator<T> cmpFunc) : head(nullptr), noElems(0), cmp(cmpFunc) {}

template<typename T>
TranzactieMultime<T>::TranzactieMultime(const TranzactieMultime<T>& other) : head(nullptr), noElems(0), cmp(other.cmp) {
    TranzactieNode<T>* current = other.head;
    while (current != nullptr) {
        add(current->data);
        current = current->next;
    }
}

template<typename T>
TranzactieMultime<T>& TranzactieMultime<T>::operator=(const TranzactieMultime<T>& other) {
    if (this != &other) {
        while (head != nullptr) {
            TranzactieNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
        
        noElems = 0;
        cmp = other.cmp;
        
        TranzactieNode<T>* current = other.head;
        while (current != nullptr) {
            add(current->data);
            current = current->next;
        }
    }
    return *this;
}

template<typename T>
TranzactieMultime<T>::~TranzactieMultime() {
    while (head != nullptr) {
        TranzactieNode<T>* temp = head;
        head = head->next;
        delete temp;
    }
}

template<typename T>
TranzactieNode<T>* TranzactieMultime<T>::findNode(const T& e) const {
    TranzactieNode<T>* current = head;
    while (current != nullptr) {
        if (!cmp(current->data, e) && !cmp(e, current->data))
            return current;
        if (cmp(e, current->data))
            break;
        current = current->next;
    }
    return nullptr;
}

template<typename T>
void TranzactieMultime<T>::insertSorted(TranzactieNode<T>* newNode) {
    if (head == nullptr || cmp(newNode->data, head->data)) {
        newNode->next = head;
        head = newNode;
        return;
    }
    
    TranzactieNode<T>* current = head;
    while (current->next != nullptr && cmp(current->next->data, newNode->data)) {
        current = current->next;
    }
    
    newNode->next = current->next;
    current->next = newNode;
}

template<typename T>
bool TranzactieMultime<T>::ifExist(const T& e) const {
    return findNode(e) != nullptr;
}

template<typename T>
void TranzactieMultime<T>::add(const T& e) {
    TranzactieNode<T>* newNode = new TranzactieNode<T>(e);
    insertSorted(newNode);
    noElems++;
}

template<typename T>
int TranzactieMultime<T>::remove(const T& e) {
    if (head == nullptr) return 0;
    
    if (!cmp(head->data, e) && !cmp(e, head->data)) {
        TranzactieNode<T>* temp = head;
        head = head->next;
        delete temp;
        noElems--;
        return 1;
    }
    
    TranzactieNode<T>* current = head;
    while (current->next != nullptr) {
        if (!cmp(current->next->data, e) && !cmp(e, current->next->data)) {
            TranzactieNode<T>* temp = current->next;
            current->next = temp->next;
            delete temp;
            noElems--;
            return 1;
        }
        if (cmp(e, current->next->data)) break;
        current = current->next;
    }
    
    return 0;
}

template<typename T>
int TranzactieMultime<T>::size() const {
    return noElems;
}

template<typename T>
T TranzactieMultime<T>::getElem(int poz) const {
    if (poz < 0 || poz >= noElems) {
        std::cout << "Invalid position in getElem!" << std::endl;
        return T();
    }
    
    TranzactieNode<T>* current = head;
    for (int i = 0; i < poz && current != nullptr; i++) {
        current = current->next;
    }
    
    return current ? current->data : T();
} 
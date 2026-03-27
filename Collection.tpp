#include <iostream>

template<typename T>
Collection<T>::Collection() {
    head = nullptr;
    nrElements = 0;
}

template<typename T>
Collection<T>::~Collection() {
    destroy();
}

template<typename T>
Node<T>* Collection<T>::findNode(const T& valoare) {
    Node<T>* current = head;
    while (current != nullptr) {
        if (current->data.valoare == valoare)
            return current;
        current = current->next;
    }
    return nullptr;
}

template<typename T>
void Collection<T>::add(const T& valoare) {
    Node<T>* found = findNode(valoare);
    if (found != nullptr) {
        // daca e gasita bancnota ii crestem frecventa
        found->data.frecventa++;
    } else {
        // daca nu e gasita aceasta bancnota devine noul head cu next la bancnota anterioara
        Node<T>* newNode = new Node<T>(valoare);
        newNode->next = head;
        head = newNode;
        nrElements++;
    }
}

template<typename T>
bool Collection<T>::remove(const T& valoare) {
    if (head == nullptr) return false;
    
    Node<T>* current = head;
    Node<T>* prev = nullptr;
    
    // cautam nodul
    while (current != nullptr && current->data.valoare != valoare) {
        prev = current;
        current = current->next;
    }
    
    if (current == nullptr) return false;  // nu l am gasit
    
    if (current->data.frecventa > 1) {
        current->data.frecventa--;
        return true;
    }
    
    // stregem nodul
    if (prev == nullptr) {  // primul nod
        head = current->next;
    } else {
        prev->next = current->next;
    }
    
    delete current;
    nrElements--;
    return true;
}

template<typename T>
bool Collection<T>::search(const T& valoare) {
    return findNode(valoare) != nullptr;
}

template<typename T>
int Collection<T>::size() {
    int total = 0;
    Node<T>* current = head;
    while (current != nullptr) {
        total += current->data.frecventa;
        current = current->next;
    }
    return total;
}

template<typename T>
int Collection<T>::nrOcurencies(const T& valoare) {
    Node<T>* node = findNode(valoare);
    return node ? node->data.frecventa : 0;
}

template<typename T>
Element<T> Collection<T>::getAt(int position) {
    if (position < 0 || position >= nrElements) {
        std::cout << "Pozitie invalida!\n";
        return Element<T>{};
    }
    
    Node<T>* current = head;
    for (int i = 0; i < position && current != nullptr; i++) {
        current = current->next;
    }
    
    return current ? current->data : Element<T>{};
}

template<typename T>
void Collection<T>::destroy() {
    while (head != nullptr) {
        Node<T>* temp = head;
        head = head->next;
        delete temp;
    }
    nrElements = 0;
}

template<typename T>
int Collection<T>::totalSize() {
    return size();
}

template<typename T>
Collection<T>::Collection(const Collection<T>& other) : head(nullptr), nrElements(0) {
    Node<T>* current = other.head;
    while (current != nullptr) {
        Node<T>* newNode = new Node<T>(current->data.valoare, current->data.frecventa);
        newNode->next = head;
        head = newNode;
        nrElements++;
        current = current->next;
    }
    
    // inversam lista sa pastram aceeasi ordine initiala
    if (head != nullptr) {
        Node<T>* prev = nullptr;
        Node<T>* current = head;
        Node<T>* next = nullptr;
        while (current != nullptr) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        head = prev;
    }
}

template<typename T>
Collection<T>& Collection<T>::operator=(const Collection<T>& other) {
    if (this != &other) {
        destroy();
        
        Node<T>* current = other.head;
        while (current != nullptr) {
            Node<T>* newNode = new Node<T>(current->data.valoare, current->data.frecventa);
            newNode->next = head;
            head = newNode;
            nrElements++;
            current = current->next;
        }
        
       // inversam lista sa pastram aceeasi ordine initiala
        if (head != nullptr) {
            Node<T>* prev = nullptr;
            Node<T>* current = head;
            Node<T>* next = nullptr;
            while (current != nullptr) {
                next = current->next;
                current->next = prev;
                prev = current;
                current = next;
            }
            head = prev;
        }
    }
    return *this;
}

template<typename T>
int Collection<T>::uniqueSize() const {
    return nrElements;
} 
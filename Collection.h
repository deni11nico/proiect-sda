#ifndef COLLECTION_H
#define COLLECTION_H

template<typename T>
struct Element {
    T valoare;
    int frecventa;
};

template<typename T>
struct Node {
    Element<T> data;
    Node* next;
    
    Node(const T& val, int freq = 1) : next(nullptr) {
        data.valoare = val;
        data.frecventa = freq;
    }
};

template<typename T>
class Collection {
private:
    Node<T>* head;
    int nrElements; 

    Node<T>* findNode(const T& valoare);
public:
    Collection();
    Collection(const Collection<T>& other);
    Collection<T>& operator=(const Collection<T>& other); 
    ~Collection();
    
    void add(const T& valoare);
    bool remove(const T& valoare);
    bool search(const T& valoare);
    int size();
    int uniqueSize() const;
    int totalSize();
    int nrOcurencies(const T& valoare);
    void destroy();
    Element<T> getAt(int position);
    
    template<typename U>
    friend class Iterator;
};

#include "Collection.tpp"

#endif //COLLECTION_H
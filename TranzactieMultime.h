#ifndef TRANZACTIEMULTIME_H
#define TRANZACTIEMULTIME_H

#include <vector>
#include <utility>

using namespace std;

template<typename T>
using Comparator = bool (*)(const T&, const T&);  

template<typename T>
struct TranzactieNode {
    T data;
    TranzactieNode* next;
    
    TranzactieNode(const T& val) : data(val), next(nullptr) {}
};

template<typename T>
class TranzactieMultime {
private:
    TranzactieNode<T>* head;
    int noElems;
    Comparator<T> cmp;

    TranzactieNode<T>* findNode(const T& e) const;
    void insertSorted(TranzactieNode<T>* newNode);

public:
    TranzactieMultime(Comparator<T> cmpFunc);
    TranzactieMultime(const TranzactieMultime<T>& other);
    TranzactieMultime<T>& operator=(const TranzactieMultime<T>& other);
    ~TranzactieMultime();

    void add(const T& e);
    int remove(const T& e);
    bool ifExist(const T& e) const;
    int size() const;
    T getElem(int poz) const;
    
    template<typename U>
    friend class IteratorMultime;
};

#include "TranzactieMultime.tpp"

#endif //TRANZACTIEMULTIME_H 
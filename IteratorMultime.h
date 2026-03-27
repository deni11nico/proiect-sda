#ifndef ITERATORMULTIME_H
#define ITERATORMULTIME_H

#include "TranzactieMultime.h"

template<typename T>
class IteratorMultime {
private:
    const TranzactieMultime<T>& multime;
    TranzactieNode<T>* currentNode;

public:
    IteratorMultime(const TranzactieMultime<T>& m);
    IteratorMultime(const IteratorMultime<T>& other);
    
    IteratorMultime<T>& operator=(const IteratorMultime<T>& other);

    void first();
    void next();
    bool valid() const;
    
    T current_value() const;
};

#include "IteratorMultime.tpp"

#endif //ITERATORMULTIME_H 
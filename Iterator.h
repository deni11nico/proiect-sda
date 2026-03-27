#ifndef ITERATOR_H
#define ITERATOR_H

#include "Collection.h"

template<typename T>
class Iterator {
protected:
    Node<T>* current;              

private:
    Collection<T> colection;       

public:
    Iterator();
    Iterator(const Collection<T>& c);
    Iterator(const Iterator<T>& other);
    
    Iterator<T>& operator=(const Iterator<T>& other);
    
    void init(Collection<T> colection);
    void first();
    void next();
    bool valid();

    T current_value();

    int current_occurrences();
    
    Collection<T>& getCollection();
};

#include "Iterator.tpp"

#endif //ITERATOR_H

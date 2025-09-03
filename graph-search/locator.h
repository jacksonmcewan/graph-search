//
//  locator.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#ifndef locator_h
#define locator_h

#include "heapnode.h"
#include "heap.h"
#include "graph.h"
#include "errors.h"

/*
 * locator.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

template <typename K, typename T> class Heap;

// Locator (GTM 8.4.2)

template<typename K, typename T>
class Locator {

  friend class Heap<K,T>;

  public:
    Locator();
    T &getObject();
    bool isPresent() const;  // return entry != null
    void release();          // entry = nullptr;
    void setObject(const T &object);

  private:
    HeapNode<K,T> *entry;

}; // Locator class



template <typename K, typename T>
Locator<K,T>::Locator()
{
    
    entry = nullptr;
    
}


template <typename K, typename T>
T & Locator<K,T>::getObject()
{
    
    if (entry->getObject() == nullptr)
    {
        throw NoSuchObject("ERROR: object not found");
    }
    
    return entry->getObject();
    
}


template <typename K, typename T>
bool Locator<K,T>::isPresent() const
{
    
    return (entry != nullptr);
    
}


template <typename K, typename T>
void Locator<K,T>::release()
{
    
    entry = nullptr;
    
}


template <typename K, typename T>
void Locator<K,T>::setObject(const T &v)
{
    
    entry->setObject(v);
    
}


#endif /* locator_h */

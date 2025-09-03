//
//  heapnode.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//



// KEY is the weight
// OBJECT is the index on the D vector (?)
// LOCATION is the index on the heap



#ifndef heapnode_h
#define heapnode_h

#include <string>

#include "graph.h"
#include "heap.h"
#include "locator.h"

using namespace std;

/*
 * heapnode.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

// Location-aware entry (GTM 8.4.2)

/*=========================================================================*/

template<typename K, typename T>
class HeapNode {

  public:
    HeapNode(const K & = K(), const T & = T(), const size_t location = 0);
    void setLocation(const size_t);
    size_t getLocation();
    void setObject(const T &);
    T &getObject();
    void setKey(const K &);
    K &getKey();

  private:
    K key;
    T object;
    size_t location;

}; // HeapNode class


template<typename K, typename T>
HeapNode<K,T>::HeapNode(const K &k, const T& obj, const size_t loc)
{
    
    key = k; // weight
    object = obj; // index of the vertex on the vector of vertices
    location = loc; // index on the array of heap vector
    
}


template<typename K, typename T>
void HeapNode<K,T>::setLocation(const size_t loc)
{
        
    location = loc;
    
}


template<typename K, typename T>
size_t HeapNode<K,T>::getLocation()
{
        
    return this->location;
    
}


template<typename K, typename T>
void HeapNode<K,T>::setObject(const T &obj)
{

    this->object = obj;
    
}


template<typename K, typename T>
T & HeapNode<K,T>::getObject()
{
        
    return this->object;
    
}


template<typename K, typename T>
void HeapNode<K,T>::setKey(const K& k)
{
    
    this->key = k;
    
}


template<typename K, typename T>
K & HeapNode<K,T>::getKey()
{
    
    return this->key;
    
}


#endif /* heapnode_h */

//
//  heap.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#ifndef heap_h
#define heap_h

#include <vector>

#include "locator.h"
#include "heapnode.h"
#include "graph.h"
#include "errors.h"

using namespace std;

/*
 * heap.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

template <typename K, typename T> class Locator;
template <typename K, typename T> class HeapNode;

template <typename K, typename T>
class Heap {

  public:
    Heap();
    ~Heap();
    
    void changeKey( const K &, const Locator<K,T> & );
    
    void clear();
    bool empty() const;
    // priorities/keys are not unique
    
    Locator<K,T> insert( const K &, const T & );
    T remove(); // throws NoSuchObject
    
  private:
    // It's better to move around pointers instead of nodes of big objects
    vector< HeapNode<K,T> * > heap;
    int last;

    int getLeftChild( const int ) const;
    int getRightChild( const int ) const;
    int getParent( const int ) const;
    
    void upHeapBubble( int );
    void downHeapBubble( int  );

};


template <typename K, typename T>
Heap<K,T>::Heap()
{
        
    last = -1;
    
}


template <typename K, typename T>
Heap<K,T>::~Heap()
{
    
    clear();
    
}


template <typename K, typename T>
void Heap<K,T>::changeKey(const K &k, const Locator<K,T> &loc)
{
    
    int i = loc.entry->getLocation() * 1.0;
    
    K oldKey = heap[i]->getKey();
    loc.entry->setKey(k);
    
    if (k < oldKey)
    {
        upHeapBubble(i);
    }
    
    else if (k > oldKey)
    {
        downHeapBubble(i);
    }
    
}


template <typename K, typename T>
void Heap<K,T>::clear()
{
    
    for (int i = 0; i < heap.size(); i++)
    {
        delete heap[i];
    }
    
    heap.clear();
    last = -1;
    
}


template <typename K, typename T>
bool Heap<K,T>::empty() const
{
    
    return (heap.size() == 0);

}


template <typename K, typename T>
Locator<K,T> Heap<K,T>::insert(const K &k, const T &obj)
{
                
    int loc = heap.size() * 1.0; // multiplying fixes warning with accuracy
    
    HeapNode<K,T> *newNode;
    newNode = new HeapNode<K,T>(k, obj, loc);
    
    heap.push_back(newNode);
    
    Locator<K,T> inserted;
    inserted.entry = newNode;
    
    last++;
        
    upHeapBubble(loc);
                                
    return inserted;
    
}


template <typename K, typename T>
T Heap<K,T>::remove() // throws NoSuchObject
{

    if (empty())
    {
        throw NoSuchObject("ERROR: heap is empty!\n");
    }
    
    if (heap.size() == 1)
    {
        
        T minObj = heap[0]->getObject();
        clear();
        return minObj;
        
    }
    
    T minObj = heap[0]->getObject();
    
    delete(heap[0]);
    
    heap[0] = heap[last];
    heap[0]->setLocation(0);

    last--;

    heap.pop_back();

    downHeapBubble(0);
        
    return minObj;

}


template <typename K, typename T>
int Heap<K,T>::getLeftChild(const int pos) const
{
    
    if (pos < 0 || pos > heap.size())
    {
        throw IllegalState("ERROR: invalid parameters in getLeftChild()");
    }
    
    int l = ((2*pos) + 1);
    
    int heapSize = heap.size() * 1.0;
    
    if (l >= heapSize) // change this to > if I have an issue, test more
    {
        l = -1;
    }
    
    return l;
    
}


template <typename K, typename T>
int Heap<K,T>::getRightChild(const int pos) const
{
    
    if (pos < 0 || pos > heap.size())
    {
        throw IllegalState("ERROR: invalid parameters in getRightChild()");
    }
    
    int r = ((2*pos) + 2);
    
    int heapSize = heap.size() * 1.0;
    
    if (r >= heapSize) // change this to > if I have an issue, test more
    {
        r = -1;
    }
    
    return r;
    
}


template <typename K, typename T>
int Heap<K,T>::getParent(const int pos) const
{

    if (pos < 0 || pos > heap.size())
    {
        throw IllegalState("ERROR: invalid parameters in getParent()");
    }

    int p = ((pos - 1)/2);
    return p;
    
}


template <typename K, typename T>
void Heap<K,T>::upHeapBubble(int index)
{

    if (index < 0 || index > heap.size())
    {
        throw IllegalState("ERROR: invalid parameters in upHeapBubble()");
    }
    
    int parent = getParent(index);

    while (heap[index]->getKey() < heap[parent]->getKey() && heap[parent]->getLocation() >= 0)
    {

        size_t tempLoc = heap[index]->getLocation();
        heap[index]->setLocation(heap[parent]->getLocation());
        heap[parent]->setLocation(tempLoc);

        HeapNode<K,T> *temp = heap[index];

        heap[index] = heap[parent];
        heap[parent] = temp;

        index = getParent(index);
        parent = getParent(parent);

    }

}




template<typename K, typename T>
void Heap<K,T>::downHeapBubble(int index)
{

    if (index < 0 || index > heap.size())
    {
        throw IllegalState("ERROR: invalid parameters in downHeapBubble()");
    }
    
    int leftChild = getLeftChild(index);
    int rightChild = getRightChild(index);

    if (leftChild == -1 && rightChild == -1)
    {
        return;
    }

    int swapIndex = 0; // index of the node to be swapped

    if (rightChild == -1) // has only a left child
    {
        swapIndex = leftChild;
    }
     
    else if (leftChild == -1) // has only a right child
    {
        swapIndex = rightChild;
    }
    
    else // has two childreen
    {
    
        if (heap[leftChild]->getKey() <= heap[rightChild]->getKey()) // only one will be off: which one is smaller?
        {
            swapIndex = leftChild;
        }
        
        else
        {
            swapIndex = rightChild;
        }
     
    }

    if (heap[swapIndex]->getKey() < heap[index]->getKey())
    {
        
        HeapNode<K,T> *temp = heap[swapIndex];
        
        heap[swapIndex] = heap[index];
        heap[index] = temp;
        
        downHeapBubble(swapIndex);
        
        size_t tempLoc = heap[index]->getLocation();
        heap[index]->setLocation(heap[swapIndex]->getLocation());
        heap[swapIndex]->setLocation(tempLoc);
        
    }

}


#endif /* heap_h */

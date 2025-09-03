//
//  path.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#ifndef path_h
#define path_h

#include <iostream>
#include <vector>
#include "vertex.h"

using namespace std;

/*
 * path.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

class Path {

  friend ostream &operator<<( ostream & , const Path & );

  public:
    Path();
    void push_back( const Vertex & );
    void pop_back();
    size_t size() const;
    void clear();

  private:
    vector<Vertex> vertices;

}; // Path class


#endif /* path_h */

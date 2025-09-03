//
//  edge.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#ifndef edge_h
#define edge_h

#include "vertex.h"

using namespace std;

/*
 * edge.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

enum class EdgeLabel { visited, unvisited, discovery, back, cross };

class Edge
{

  public:
    string name;
    int w;
    int a;
    int b;
    EdgeLabel label;

    Edge();
    Edge( int a, int b, int w = 0 );
    string labelToString() const;
    int opposite( const Vertex &v ) const;
    
};



#endif /* edge_h */



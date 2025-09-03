//
//  vertex.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#ifndef vertex_h
#define vertex_h

#include <string>
#include <iostream>
#include <vector>

using namespace std;

/*
 * vertex.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

enum class VertexLabel { visited, unvisited };

class Vertex
{

  public:
    string name;
    VertexLabel label;
    int index;
    vector<int> incidentList;

    Vertex();
    Vertex( const string & );
    string labelToString() const;
    bool operator==( const Vertex & ) const;
    bool unvisited() const;
};


#endif /* vertex_h */

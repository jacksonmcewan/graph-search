//
//  path.cpp
//  Project5
//
//  Created by Jackson McEwan on 11/16/21.
//

#include "path.h"

Path::Path()
{
    
}


void Path::push_back(const Vertex &v)
{
    
    vertices.push_back(v);
    
} // insert into vertex


void Path::pop_back()
{
    
    vertices.pop_back();
    
} // remove last vertex


size_t Path::size() const
{
        
    return vertices.size();
    
}


void Path::clear()
{
    
    for (int i = 0; i < vertices.size(); i++)
    {
        vertices.pop_back();
    }
    
    vertices.resize(0);
    
}


ostream & operator<<( ostream &out, const Path &p)
{

    for (int i = 0; i < p.size(); i++)
    {
        cout << p.vertices[i].index << " ";
    }

    cout << endl;
    
    return out;
    
}


// implement the overloaded operator

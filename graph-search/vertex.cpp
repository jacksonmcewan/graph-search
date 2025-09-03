//
//  vertex.cpp
//  Project5
//
//  Created by Jackson McEwan on 11/16/21.
//

#include <string>
#include <iostream>
#include "vertex.h"
#include "graph.h"

using namespace std;


Vertex::Vertex()
{
    
    name = "";
    label = VertexLabel::unvisited;
    
    index = 0;
    
}


Vertex::Vertex(const string &vertexName)
{
    
    name = vertexName;
    label = VertexLabel::unvisited;
    
    index = 0;
    
}


string Vertex::labelToString() const
{
    
    string labelName = "";
    
    if (label == VertexLabel::visited)
    {
        labelName = "Visited";
    }
    
    else if (label == VertexLabel::unvisited)
    {
        labelName = "Unvisited";
    }
    
    return labelName;

}


bool Vertex::operator==(const Vertex &v) const
{
    
    if (this->name == v.name)
    {
        return true;
    }
    
    return false;
    
}


bool Vertex::unvisited() const
{
        
    return (label == VertexLabel::unvisited);
    
}

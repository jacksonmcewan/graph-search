//
//  edge.cpp
//  Project5
//
//  Created by Jackson McEwan on 11/16/21.
//

#include "edge.h"
#include <string>

Edge::Edge()
{
   
    name = "UNNAMED";
    a = 0;
    b = 0;
    w = 0;
    label = EdgeLabel::unvisited;
    
}


Edge::Edge(int aVertex, int bVertex, int weight)
{
    
    a = aVertex;
    b = bVertex;
    w = weight;
    
    name = "UNNAMED"; // set name after constructor is called in graph
    label = EdgeLabel::unvisited;
    
}


string Edge::labelToString() const
{
    
    string labelName = "";
    
    if (label == EdgeLabel::visited)
    {
        labelName = "Visited";
    }
    
    else if (label == EdgeLabel::unvisited)
    {
        labelName = "Unvisited";
    }
    
    else if (label == EdgeLabel::discovery)
    {
        labelName = "Discovery";
    }
    
    else if (label == EdgeLabel::back)
    {
        labelName = "Back";
    }
    
    else if (label == EdgeLabel::cross)
    {
        labelName = "Cross";
    }
    
    return labelName;

}


int Edge::opposite(const Vertex &v) const
{
    
    if (v.index == a)
    {
        return b;
    }
    
    return a;
    
}

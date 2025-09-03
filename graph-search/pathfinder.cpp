//
//  pathfinder.cpp
//  Project5
//
//  Created by Jackson McEwan on 11/16/21.
//

#include "pathfinder.h"

PathFinder::PathFinder() : Graph()
{
    
    
}


PathFinder::PathFinder(string fileName) : Graph(fileName)
{
    
    
}


Path PathFinder::find(Vertex &orig, Vertex &dest)
{

    path.clear();
        
    done = false;
    initialize();
    
    target = dest;
    dfsTraversal(orig);
                
    return path;
    
}


void PathFinder::startVisit(Vertex &v)
{
    
    path.push_back(v);
    
    if (v==target)
    {
        done = true;
    }
    
} // call on where you want the path to start


void PathFinder::finishVisit(Vertex &v)
{
    
    if (!done)
    {
        path.pop_back();
    }
    
} // call on where you want the path to end


bool PathFinder::isDone() const
{
       
    return done;
    
}

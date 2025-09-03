//
//  pathfinder.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#ifndef pathfinder_h
#define pathfinder_h

#include "graph.h"
#include "path.h"

/*
 * pathfinder.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

// After GTM Code Fragments 13.10-13.12.

class PathFinder : public Graph
{
    
  public:
    PathFinder();
    PathFinder( string );
    Path find( Vertex &, Vertex & );

  protected:
    virtual void startVisit( Vertex & );
    virtual void finishVisit( Vertex & );
    virtual bool isDone() const;

  private:
    Path path;
    Vertex target;
    bool done;
    
};



#endif /* pathfinder_h */

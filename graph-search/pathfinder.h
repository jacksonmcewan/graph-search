
#ifndef pathfinder_h
#define pathfinder_h

#include "graph.h"
#include "path.h"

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

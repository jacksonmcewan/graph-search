//
//  graph.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//




// create adjacency matrix in this class
// in read function, populate an adjacency matrix
    // call edge and vertex constructors
        // edges when you hit a non-zero element in the given matrix
        // vertices on the line that lists the number and names of the vertices

// when I read in a file, call the parameterized constructor for edge instead of using <<

#ifndef graph_h
#define graph_h

#include "vertex.h"
#include "edge.h"
#include "heap.h"
#include <vector>

using namespace std;


/*
 * graph.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

class Graph
{
  public:
    Graph();
    Graph(string filename);
    virtual ~Graph();
    int components(); // GTM Code Fragment 13.9, p. 617
    void dft( Vertex& ); // initialize() -> dfsTraversal
    
    int getDistance( const Vertex & ) const; // for Djikstra's algorithm

    Vertex &getVertexByName( const string &s );
    virtual void print();
    void read( istream &in = cin );
    void shortestPath( const Vertex& ); // Djikstra's algorithm

  protected:
    void dfsTraversal( Vertex & );  // GTM Code Fragment 13.7, p. 616
    //
    // Modifications of Code Fragments 13.4, 13.5, and 13.6
    //
    void initialize();              // resets vertex and edge labels
    virtual void startVisit( Vertex & ) {}
    virtual void traverseBack( Edge &e, Vertex& from ) { e.label = EdgeLabel::back; }
    virtual void traverseCross( Edge &e, Vertex& from ) { e.label = EdgeLabel::cross; }
    virtual void traverseDiscovery( Edge &e, Vertex& from ) { e.label = EdgeLabel::discovery; }
    virtual void finishVisit( Vertex & ) {}
    virtual bool isDone() const { return false; }
    void visit( Vertex &v ) { v.label = VertexLabel::visited; }
    void visit( Edge &e ) { e.label = EdgeLabel::visited; }
    void unvisit( Vertex &v ) { v.label = VertexLabel::unvisited; }
    void unvisit( Edge &e ) { e.label = EdgeLabel::unvisited; }
    bool isVisited( const Vertex &v ) const { return v.label == VertexLabel::visited; }
    bool isVisited( const Edge & e ) const { return e.label != EdgeLabel::unvisited; }
    
    bool isDirected; // adding this for my print function
    
  private:
    /** vertices */
    vector<Vertex> V;
    // ? vector<Vertex *> V;
    /** edges */
    vector<Edge> E;
    // ? vector<Edge *> E;
    /** adjacency list or adjacency matrix */
    vector<vector<int>> M;

    /** distances */
    vector<int> D; // for Djikstra's algorithm

}; // Graph class



#endif /* graph_h */

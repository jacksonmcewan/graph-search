//
//  graph.cpp
//  Project5
//
//  Created by Jackson McEwan on 11/16/21.
//

#ifndef GRAPH_CPP
#define GRAPH_CPP

#include "graph.h"
#include "errors.h"
#include "vertex.h"
#include "heap.h"
#include "heapnode.h"
#include "locator.h"

#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <climits>

using namespace std;

Graph::Graph()
{
    
        
}



Graph::Graph(string filename)
{
    
    ifstream inFile;
    inFile.open(filename.c_str());
    
    if (!inFile)
    {
        throw invalid_argument("ERROR: could not open file");
    }
                    
    read(inFile);
    
    inFile.close();

}



Graph::~Graph() // destructor
{
        
    
}

 

int Graph::components()
{
            
    initialize();
    
    unsigned int nComponents = 0;
    
    for (size_t i = 0; i < V.size(); i++)
    {
        
        if (!isVisited(V[i]))
        {
            
            dfsTraversal(V[i]);
            nComponents++;
            
        }
        
    }

    return nComponents;
    
}


void Graph::dft(Vertex &v) // public DFS method
{
    
    if (v.index > V.size() || v.index < 0)
    {
        throw IllegalState("ERROR: invalid parameters in dft()");
    }

    initialize();
    dfsTraversal(v);
    
}


int Graph::getDistance(const Vertex &z) const // used for Dijkstra's algorithm
{

    if (z.index > V.size() || z.index < 0)
    {
        throw IllegalState("ERROR: invalid parameters in getDistance()");
    }
    
    int distance = D[z.index];
    return distance;

}



Vertex & Graph::getVertexByName(const string &s)
{
    
    size_t i = 0;
    
    while (i <= V.size() && s != V[i].name)
    {
        i++;
    }
    
    if (i == V.size())
    {
        throw NoSuchObject("ERROR: vertex not found");
    }
    
    return V[i];
    
}


void Graph::print() // prints matrix
{
        
    if (isDirected)
    {
        cout << "\nDirected Graph" << endl;
    }
    
    else
    {
        cout << "\nUndirected Graph" << endl;
    }

    cout << endl << "Size: " << V.size() << endl;

    cout << "Vertices: ";

    for (size_t i = 0; i < V.size(); i++)
    {
        cout << V[i].name << " ";
    }

    cout << endl << "\nAdjacency Matrix: \n\n";
    
    cout << "     ";
    
    for (size_t i = 0; i < V.size(); i++)
    {
        cout << setw(4) << i;
    }
        
    cout << endl << endl;
    
    for (size_t i = 0; i < M.size(); i++)
    {
        
        cout << setw(3) << i << ":  ";
        
        for (size_t j = 0; j < M.size(); j++)
        {
            cout << setw(3) << M[i][j] << " ";
        }
        
        cout << endl;
        
    }
        
}


void Graph::read(istream &in) // reads data file
{
        
    char label;
    int vertexCount = -1;
    string vertexName;
    int weight = -1;
    
    in >> label; // reading in label for undirected or directed
    in >> vertexCount; // reading in number of vertices
        
    if (label == 'D')
    {
        isDirected = true;
    }
    
    else
    {
        isDirected = false;
    }
    
    M.resize(vertexCount); // resizing horizontal aspect of M
    
    for (size_t i = 0; i < M.size(); i++)
    {
        M[i].resize(vertexCount); // resizing vertical aspect of M
    }
                    
    for (int i = 0; i < vertexCount; i++) // reading in and naming each vertex
    {
        
        in >> vertexName;
        
        Vertex v(vertexName);
        V.push_back(v);
        V[i].index = i;
        
    }
        
    unsigned int index = 0;
    
    for (int i = 0; i < vertexCount; i++)
    {
        for (int j = 0; j < vertexCount; j++)
        {
            M[i][j] = -1;
        }
    }

    for (int i = 0; i < vertexCount; i++) // reading in the edges from the matrix
    {

        for (int j = 0; j < vertexCount; j++) // j is the horizontal axis --> passed into a
        {

            in >> weight;

            if (weight != 0)
            {
                
                string iName = V[i].name;
                string jName = V[j].name;
                
                string arrow = "<->";
                
                if (isDirected)
                {
                    arrow = "->";
                }
                
                string edgeName = iName + arrow + jName;

                Edge e = Edge(i, j, weight); // should i or j come first?
                                        
                if (isDirected == false)
                {
                    
                    if (M[i][j] == -1)
                    {
                    
                        E.push_back(e);
                
                        E[index].name = edgeName;
                        index++;
                        
                        M[i][j] = E.size() - 1.0;
                        M[j][i] = E.size() - 1.0;
                                                        
                    }
                    
                    V[i].incidentList.push_back(E.size() - 1.0);
                    
                }
                
                else
                {
                    
                    E.push_back(e);

                    E[index].name = edgeName;
                    index++;
                        
                    M[i][j] = E.size() - 1.0;
                    V[i].incidentList.push_back(E.size() - 1.0);
                
                }
                
            }
            
            else
            {
                
                M[i][j] = -1;
                V[i].incidentList.push_back(-1);
                
            }

        }
                
    }
    
}



void Graph::shortestPath(const Vertex &vec) // Dijkstra's algorithm
{

    if (vec.index > V.size() || vec.index < 0)
    {
        throw IllegalState("ERROR: invalid parameters in shortestPath()");
    }
    
    D.resize(V.size());
    Heap<int,int> Q;

    Locator<int, int> locVector[V.size()]; // vector of locators to be updated

    D[vec.index] = 0;
    locVector[vec.index] = Q.insert(0, vec.index);

    for (int x = 0; x < V.size(); x++)
    {

        if (x != vec.index)
        {
            D[x] = INT_MAX;
            locVector[x] = Q.insert(D[x], x);
        }

    }

    while (!Q.empty())
    {

        int u = Q.remove(); // index of removed node
        locVector[u].release();

        for (int z = 0; z < D.size(); z++)
        {

            if (V[u].incidentList[z] != -1) // for every vertex z adjacent to u
            {
            
                // E[M[u][z].w is the weight between u and z
                if ((D[u] + E[M[u][z]].w) < D[z] && locVector[z].isPresent() && D[u] != INT_MAX)
                {

                    D[z] = D[u] + E[M[u][z]].w;
                    Q.changeKey(D[z], locVector[z]);

                }
                
            }

        }

    }
    
}



void Graph::dfsTraversal(Vertex &v) // private method for DFS
{
    
    if (v.index > V.size() || v.index < 0)
    {
        throw IllegalState("ERROR: invalid parameters in dfsTraversal()");
    }

    startVisit(v);
    visit(v);

    int i = 0;
    
    while (!isDone() && i < M[v.index].size())
    {
      
        if (v.incidentList[i] != -1) // if i is in v's incident list
        {
                        
            int edge = M[v.index][i];
            
            if (!isVisited(E[edge]))
            {
                
                visit(E[edge]);
                
                unsigned int w = E[edge].opposite(v);
                                
                if (!isVisited(V[w]))
                {
                    traverseDiscovery(E[edge], v);
                    
                    if (!isDone())
                    {
                        dfsTraversal(V[w]);
                    }
                    
                }
                                
                else
                {
                    traverseBack(E[edge], v);
                }
                
            }
    
        }
                       
        i++;
        
    }
    
    if (!isDone())
    {
        finishVisit(v);
    }
    
}



void Graph::initialize() // initialize for DFS
{

    for (size_t i = 0; i < V.size(); i++)
    {
        unvisit(V[i]);
    }

    for (size_t i = 0; i < E.size(); i++)
    {
        unvisit(E[i]);
    }

}


#endif


#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include "sqll.h" //- for traversals
#include "dsu.h"  // for cycle detection / connected components

using namespace std;

struct vertex;
// the neighbors or edge list
struct edge
{
    vertex* dest;  // int data;
    edge* eNext;   // node* next;

    int weight; // weighed graph
};

struct vertex
{
    char data;
    vertex* vNext;
    edge* aHead;

    // bool visted;
};

class Graph
{
    private:
        vertex* vertices; // the head of our vertex linked list
        int** adjMatrix; // adj matrix - an array of pointers
        bool* visited; // for traversal
        int maxVertices; // limit
        int numVertices; // current no of vertices we have

    public:
        Graph(int maxV);
        ~Graph();

        // core operations
        void addVertex(char data);
        void addEdge(char src, char dest, int weight);
        void removeVertex(char data);
        void removeEdge(char src, char dest);

        // display
        void displayList();
        void displayAdjMatrix();

        // traversal algorithms
        void bfsL(char start);
        void bfsM(char start);
        void dfsL(char start);
        void dfsM(char start);

        // union find based algorithms
        bool detectCycle();
        int connectedComponents();
};

#endif
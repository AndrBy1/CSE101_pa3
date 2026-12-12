/***
* Andrew Byi
* abyi
* 2024 Winter CSE101 PA3
* Graph.h
* header functions for graphs
***/ 
#ifndef GEOMETRY_BASE_H
#define GEOMETRY_BASE_H

#include "List.h"

#define UNDEF -2 //undefined
#define NIL -211 //null int

typedef struct GraphObj * Graph;
/*** Constructors-Destructors ***/
Graph newGraph(int n);
void freeGraph(Graph* pG);
/*** Access functions ***/
int getOrder(Graph G);
int getParent(Graph G, int u);
int getDiscover(Graph G, int u);
int getFinish(Graph G, int u);
/*** Manipulation procedures ***/
void addEdge(Graph G, int u, int v);
void addArc(Graph G, int u, int v);
void DFS(Graph G, List s);
/*** Other operations ***/
Graph transpose(Graph G);
Graph copyGraph(Graph G);
void printGraph(FILE* out, Graph G);

#endif
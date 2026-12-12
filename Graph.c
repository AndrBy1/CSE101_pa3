/***
* Andrew Byi
* abyi
* 2024 Winter CSE101 PA3
* Graph.c
* uses List.h to create graph data structure and functions to control it include DFS algorithm
***/ 

#include "Graph.h"

void Visit(Graph G, List S, int u, int* time);
typedef struct GraphObj
{
    List* neighbors; //ith element contains the neighbors of vertex i
    int* color; //ith element is the color (0 = white, 1 = gray, 2 = black) of vertex i
    int* parent; //ith element is the parent of vertex i
    int* Dtime; //discover time
    int* Ftime; //finish time
    int order; //# of vertices
    int size; //# of edges
    int vertex; 
    bool DFSran;
}GraphObj;

/*** Constructors-Destructors ***/
Graph newGraph(int n)
{
    Graph G = malloc(sizeof(GraphObj));
    assert(G != NULL);
    G->neighbors = malloc((n + 1) * sizeof(List)); //only indices 1 through n be used
    G->color = malloc((n + 1) * sizeof(int));
    G->parent = malloc((n + 1) * sizeof(int));
    G->Dtime = malloc((n + 1) * sizeof(int));
    G->Ftime = malloc((n + 1) * sizeof(int));
    for(int i = 1; i <= n; i++)
    {
        G->neighbors[i] = newList(); 
        G->Dtime[i] = UNDEF;
        G->Ftime[i] = UNDEF;
        G->color[i] = 0;
        G->parent[i] = NIL;
    }
    G->size = 0;
    G->order = n;
    G->DFSran = false;
    return(G);
}
void freeGraph(Graph* pG)
{
    if(pG != NULL && *pG != NULL)
    {
        //printf("%s%d\n", "pG->order: ", (*pG)->order);
        for(int i = 1; i <= (*pG)->order; i++)
        {
            freeList(&((*pG)->neighbors[i]));
        }
        free(((*pG)->neighbors));
        free(((*pG)->color));
        free(((*pG)->parent));
        free(((*pG)->Dtime));
        free(((*pG)->Ftime));
        (*pG)->neighbors = NULL;
        (*pG)->color = NULL;
        (*pG)->parent = NULL;
        (*pG)->Dtime = NULL;
        (*pG)->Ftime = NULL;
    }
    free(*pG);
    *pG = NULL;
}
/*** Access functions ***/
int getOrder(Graph G)
{
    return G->order;
}
int getSize(Graph G)
{
    return G->size;
}
int getParent(Graph G, int u)
{
    //will return the parent of vertex u in the DFS tree 
    //created by DFS(), or NIL if DFS() has not yet been called
    if(G == NULL)
    {
        printf("Graph error: at getParent(), NULL graph");
        exit(EXIT_FAILURE);
    }
    if(u < 0)
    {
        printf("Graph error: at getParent(), u < 0");
        exit(EXIT_FAILURE);
    }
    if(u > getOrder(G))
    {
        printf("Graph error: at getParent(), u > order");
        exit(EXIT_FAILURE);
    }
    if(!(G->DFSran))
    {
        //printf("SFS algorithm not yet ran\n");
        return NIL;
    }
    return G->parent[u];
}
int getDiscover(Graph G, int u) /* Pre: 1<=u<=n=getOrder(G) */
{
    if(1 > u)
    {
        printf("Graph error: at getDiscover(), u < 1");
        exit(EXIT_FAILURE);
    }
    if(u > getOrder(G))
    {
        printf("Graph error: at getDiscover(), u > n");
        exit(EXIT_FAILURE);
    }
    return G->Dtime[u];
}
int getFinish(Graph G, int u) /* Pre: 1<=u<=n=getOrder(G) */
{
    if(1 > u)
    {
        printf("Graph error: at getFinish(), u < 1");
        exit(EXIT_FAILURE);
    }
    if(u > getOrder(G))
    {
        printf("Graph error: at getFinish(), u > n");
        exit(EXIT_FAILURE);
    }
    return G->Ftime[u];
}

/*** Manipulation procedures ***/
void addEdge(Graph G, int u, int v)
{
    //u is added to the adjacency List of v, 
    //and v to the adjacency List of u
    if(u < 0 || v < 0)
    {
        printf("Graph error: at addEdge(), parameters < 0");
        exit(EXIT_FAILURE);
    }
    if(u > getOrder(G) || v > getOrder(G))
    {
        printf("Graph error: at addEdge(), parameters > order");
        exit(EXIT_FAILURE);
    }
    addArc(G, u, v);
    addArc(G, v, u);
    G->size--;
}
void addArc(Graph G, int u, int v)
{
    //v is added to the adjacency List of u
    
    if(u <= 0 || v <= 0)
    {
        printf("Graph error: at addArc(), parameters <= 0");
        exit(EXIT_FAILURE);
    }
    if(u > getOrder(G) || v > getOrder(G))
    {
        printf("Graph error: at addArc(), parameters > order");
        exit(EXIT_FAILURE);
    }
    if(length(G->neighbors[u]) == 0) //segmentation fault when checking length()
    {
        append(G->neighbors[u], v);
        G->size++;
    }
    else
    {
        moveFront(G->neighbors[u]);
        if(get(G->neighbors[u]) > v)
        {
            insertBefore(G->neighbors[u], v);
            G->size++;
        }
        
        else
        {
            while((get(G->neighbors[u]) < v) && (get(G->neighbors[u]) != back(G->neighbors[u])))
            {
                moveNext(G->neighbors[u]);
            }
            if(get(G->neighbors[u]) != v)
            {
                insertAfter(G->neighbors[u], v); 
                G->size++;
            }
            
        }
    }
    //printf("%s%d\n", "Size: ", G->size);
}

void DFS(Graph G, List S) /* Pre: length(S)==getOrder(G) */
{
    //𝑆 has two purposes, 
    //1: defines the order in which vertices are to be processed in the main loop (5-7) of DFS
    //2: when DFS is complete, it will store the vertices by decreasing finish times (hence 𝑆 is considered to be a stack).
    //use order of s to find SCCs of G and topological sort of SCCs of G
    int time;
    int x;
    if(length(S) != getOrder(G))
    {
        printf("Graph error: at DFS(), length(S) != getOrder(G)");
        exit(EXIT_FAILURE);
    }
    for(x = 1; x <= getOrder(G); x++)
    {
        G->color[x] = 0;
        G->parent[x] = NIL;
    }
    time = 0;
    for (moveBack(S); front(S) != get(S); deleteFront(S))
    { //go through the array index
        if(G->color[front(S)] == 0)
        {
            Visit(G, S, front(S), &time);
        }
    }
    if(G->color[get(S)] == 0)
    {
        Visit(G, S, get(S), &time);
    }
    moveNext(S);
    deleteFront(S);
    G->DFSran = true;
}

void Visit(Graph G, List S, int u, int* time)
{
    G->Dtime[u] = (++*time);
    G->color[u] = 1;
    if(length(G->neighbors[u]) > 0)
    {
        for(moveFront(G->neighbors[u]); index(G->neighbors[u]) >= 0; moveNext(G->neighbors[u]))
        { //goes to the node the index of the array is connected to
            if(G->color[get(G->neighbors[u])] == 0)
            {
                G->parent[get(G->neighbors[u])] = u;
                Visit(G, S, get(G->neighbors[u]), time);
            }
        }
    }
    G->color[u] = 2;
    G->Ftime[u] = (++*time);
    insertAfter(S, u); //adds finished data to stack
}

/*** Other operations ***/
Graph transpose(Graph G)
{
    Graph GT = newGraph(getOrder(G));
    for(int i = 1; i <= getOrder(G); i++)
    {
        if(length(G->neighbors[i]) > 0)
        {
            for(moveFront(G->neighbors[i]); index(G->neighbors[i]) >= 0; moveNext(G->neighbors[i]))
            {
                addArc(GT, get(G->neighbors[i]), i);
            }
        }
    }
    return GT;
}

Graph copyGraph(Graph G)
{
    Graph newG = newGraph(getOrder(G));
    for(int i = 1; i <= getOrder(G); i++)
    {
        newG->neighbors[i] = copyList(G->neighbors[i]);
        newG->Dtime[i] = G->Dtime[i];
        newG->Ftime[i] = G->Ftime[i];
    }
    newG->order = G->order;
    newG->size = G->size;
    printf("%s%d%s%d\n", "length G = ", G->order, " length newG = ", newG->order);
    return newG;
}

void printGraph(FILE* out, Graph G)
{
    if(getOrder(G) < 0)
    {
        printf("Graph error: at printGraph(), empty Graph");
        exit(EXIT_FAILURE);
    }
    for(int i = 1; i <= getOrder(G); i++) //start from 1 to graph size
    {
        fprintf(out, "%d", i);
        fprintf(out, "%s", ": ");
        if(length(G->neighbors[i]) > 0 )
        {
            moveFront(G->neighbors[i]);
            for(int n = 0; n < length(G->neighbors[i]); n++)
            {
                fprintf(out, "%d", get(G->neighbors[i]));
                fprintf(out, "%s", " ");
                moveNext(G->neighbors[i]);
            }
        }
        fprintf(out, "%s", "\n");
    }
}

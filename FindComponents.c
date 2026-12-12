/***
* Andrew Byi
* abyi
* 2024 Winter CSE101 PA3
* Graph.c
* uses Graph.h to display strong components in a graph
***/ 

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "Graph.h"

void printSCC(FILE* out, Graph GT, List S, int num);

int main(int argc, char* argv[])
{
    /*
    • Read the input file.
    • Assemble a graph object 𝐺 using newGraph() and addArc().
    • Print the adjacency list representation of G to the output file.
    • Run DFS on 𝐺 and 𝐺^𝑇, processing the vertices in the second call by decreasing finish times from 
    the first call.
    • Determine the strong components of 𝐺.
    • Print the strong components of 𝐺 to the output file in topologically sorted order.
    */
    FILE *in, *out;
    if( argc != 3 ){
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        exit(1);
    }
    in = fopen(argv[1], "r");
        if( in==NULL ){
        printf("Unable to open file %s for reading\n", argv[1]);
        exit(1);
    }
    out = fopen(argv[2], "w");
    if( out==NULL ){
        printf("Unable to open file %s for writing\n", argv[2]);
        exit(1);
    }
    int n;
    fscanf(in, "%d", &n);
    Graph G = newGraph(n);
    Graph GT = newGraph(n);
    List S = newList();
    int num1;
    int num2;
    for(int i = 1; i <= n; i++)
    { //add elements in S from 1 to length of list
        append(S, i);
    }
    while((!feof(in)))
    {
        fscanf(in, "%d", &num1);
        fscanf(in, "%d", &num2);
        if(((num1 == 0) && (num2 == 0)))
        {
            break;
        }
        else
        {
            addArc(G, num1, num2);
        }
    }
    fprintf(out, "Adjacency list representation of G:\n");
    printGraph(out, G);
    DFS(G, S); //DFS run for G
    GT = transpose(G); //create transpose
    DFS(GT, S); //DFS run for G transpose
    /*print strong components*/
    int numSCC = 0;
    for(moveBack(S); index(S) >= 0; movePrev(S))
    {
        if(getParent(GT, get(S)) == NIL)
        {
            numSCC++;
        }
    }
    fprintf(out, "\n%s%d%s", "G contains ", numSCC, " strongly connected components: \n");
    printSCC(out, GT, S, numSCC);
    freeGraph(&G);
    freeGraph(&GT);
    freeList(&S);
}

void printSCC(FILE* out, Graph GT, List S, int num)
{
    int scan = num;
    int track = 0;
    while(scan > 0)
    {
        track = 0;
        moveFront(S);
        while(track != scan)
        {
            //printf("%s%d\n", "check ", get(S));
            //printf("%s%d\n", "index: ", index(S));
            if(getParent(GT, get(S)) == NIL)
            {
                track++;
            }
            moveNext(S);
        }
        /**/
        //("%s%d\n", "index: ", index(S));
        //printf("%s", "check2\n");
        if(index(S) >= 0)
        {
            movePrev(S);
        }
        else
        {
            moveBack(S);
        }
        
        if(track == scan)
        {
            fprintf(out, "%s%d%s", "Component ", num - scan + 1, ": ");
            fprintf(out, "%d%s", get(S), " ");
            moveNext(S);
        }
        while((index(S) >= 0))
        {
            if(getParent(GT, get(S)) != NIL)
            {
                fprintf(out, "%d%s", get(S), " ");
            }
            else
            {
                break;
            }
            moveNext(S);
        }
        fprintf(out, "\n");
        scan--;
    }
}

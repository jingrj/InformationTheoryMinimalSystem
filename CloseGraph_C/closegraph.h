/*
 * Created by: Yan-Feng Xie and Rui-Juan Jing
 * Contact: rjing@ujs.edu.cn
 */

#ifndef CLOSEGRAPH_H
#define CLOSEGRAPH_H

#ifndef CLOSE_H
#include "close.h"
#endif

typedef struct vertex
{
	CloseSet A;
	int index;
	struct vertex* next;
}vertex;

typedef struct edge
{
	int from;
	int to;
	struct edge* next;
}edge;

typedef struct Graph
{
	int vernum;
	int edgenum;
	int n;
	vertex* verhead;
	edge* edgehead;
}Graph;

vertex* makeVer(int n);

edge* makeEdge(int n);

Graph makeGraph(int n);

int addVer(Graph* G, CloseSet A); // Add A to G and return its index

void addVer_index(Graph* G, CloseSet A, int index);

void addEdge(Graph* G, int from, int to);

void fdisplayVer(FILE* file, Graph G);

void fdisplayEdge(FILE* file, Graph G);

void freeVer(vertex* head);

void freeEdge(edge* head);

void freeGraph(Graph* G);

#endif

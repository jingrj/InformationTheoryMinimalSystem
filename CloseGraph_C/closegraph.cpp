/*
 * Created by: Yan-Feng Xie and Rui-Juan Jing
 * Contact: rjing@ujs.edu.cn
 */

#include "closegraph.h"

vertex* makeVer(int n)
{
	vertex* V = (vertex*)malloc(sizeof(vertex));
	V->A = makeLeast(n);
	V->index = 0;
	V->next = NULL;
	return V;
}

edge* makeEdge(int n)
{
	edge* E = (edge*)malloc(sizeof(edge));
	E->from = 0;
	E->to = 0;
	E->next = NULL;
	return E;
}

Graph makeGraph(int n)
{
	Graph G;
	G.n = n;
	G.vernum = 0;
	G.edgenum = 0;
	G.verhead = makeVer(n);
	G.edgehead = makeEdge(n);
	return G;
}

int addVer(Graph* G, CloseSet A)
{
	vertex* current = G->verhead;
	while(current->next != NULL)
	{
		if( equalCloseSet(current->next->A, A) )
			return current->next->index;
		current = current->next;
	}

	current->next = makeVer(G->n);
	current->next->A = A;
	current->next->index = current->index + 1;
	G->vernum++;

	return current->next->index;
}

void addVer_index(Graph* G, CloseSet A, int index)
{
	vertex* current = G->verhead;
	while(current->next != NULL)
	{
		current = current->next;
	}

	current->next = makeVer(G->n);
	current->next->A = A;
	current->next->index = index;
	G->vernum++;
}

void addEdge(Graph* G, int from, int to)
{
	edge* current = G->edgehead;
	while(current->next != NULL)
	{
		if( current->next->from == from && current->next->to == to )
			return ;
		current = current->next;
	}
	
	current->next = makeEdge(G->n);
	current->next->from = from;
	current->next->to = to;
	G->edgenum++;
}

void fdisplayVer(FILE* file, Graph G)
{
//	fprintf(file, "there are %d vertexs.\n", G.vernum);
	vertex* current = G.verhead->next;
	while(current != NULL)
	{
		Set S = Close2Set(current->A);
//		fprintf(file, "index %d:\n", current->index);
		fdisplay(file, S);
		current = current->next;
	}
}

void fdisplayEdge(FILE* file, Graph G)
{
//	fprintf(file, "there are %d edges.\n", G.edgenum);
	edge* current = G.edgehead->next;
	while(current != NULL)
	{
		fprintf(file, "(%d, %d)\n", current->from, current->to);
		current = current->next;
	}
}

void freeVer(vertex* head)
{
	if(head != NULL)
	{
		freeClose(&head->A);
		freeVer(head->next);
		free(head);
	}
}

void freeEdge(edge* head)
{
	if(head != NULL)
	{
		freeEdge(head->next);
		free(head);
	}
}

void freeGraph(Graph* G)
{
	if(G != NULL)
	{
		freeVer(G->verhead->next);
		freeEdge(G->edgehead->next);

		G->vernum = 0;
		G->edgenum = 0;
		G->verhead->next = NULL;
		G->edgehead->next = NULL;

	}
}


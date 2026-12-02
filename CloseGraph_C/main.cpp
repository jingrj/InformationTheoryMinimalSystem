/*
 * Created by: Yan-Feng Xie and Rui-Juan Jing
 * Contact: rjing@ujs.edu.cn
 */

#include "set.h"
#include "close.h"
#include "closegraph.h"

using namespace std;

int main(int argc, char* argv[])
{
	if(argc <= 1 || argc >= 7)
	{
		cout << "Wrong Command!!!" << endl;
		cout << "Command: ./makegraph [n] <set file> <edge file> <system file> <constraint file>" << endl;
		return 0;
	}

	int n = atoi(argv[1]);
	FILE* verfile;
       	FILE* edgefile; 
	FILE* sysfile; 
	FILE* confile;
	if(argc >= 3)
		verfile = fopen(argv[2],"w");
	else
		verfile = fopen("set.txt", "w");
	if(argc >= 4)
		edgefile = fopen(argv[3],"w");	
	else
		edgefile = fopen("edge.txt", "w");
	if(argc >= 5)
		sysfile = fopen(argv[4],"w");
	else
		sysfile = fopen("system.txt", "w");
	if(argc >= 6)
		confile = fopen(argv[5],"w");
	else
		confile = fopen("constraint.txt", "w");

	int N = n * n;

	Graph G = makeGraph(n);
	CloseSet Empty = makeCloseSet(n);
	addVer(&G,Empty);

	Graph res = makeGraph(n);
	addVer(&res, Empty);

	int* c = (int*)malloc(n * sizeof(int));
	int* r = (int*)malloc(n * sizeof(int));

	int* k = (int*)malloc((n+1) * sizeof(int));
	int m = 0;

	Graph GA = makeGraph(n);
	int ineqnum = 0;
	int connum = 0;

	fprintf(confile, "%d\n", n);

	int numdata = 0;
	while(res.vernum != 0)
	{
		CloseSet A = res.verhead->next->A;
		cout << "A:" << endl;
		displayCloseSet(A);
		cout << endl;
		int Aindex = res.verhead->next->index;
		int Atype = CheckVar(A);
		if(Atype == 1)
		{
			connum++;
			fprintf(confile, "A %d\n", Aindex);
		}
		if(Atype == 2)
		{
			connum++;
			fprintf(confile, "B %d\n", Aindex);
		}
		if(Atype == 3)
		{
			connum++;
			fprintf(confile, "1 %d\n", Aindex);
		}
		Accord(A, c, r);
		for(int v = 1; v <= n; v++)
		{
			if( c[v-1] == 0 || c[v-1] == -1)
			{
				for(int s = 0; s < A.C[v-1].size; s++)
				{
					int u = A.C[v-1].data[s];
	
					CloseSet P = copyCloseSet(A);
					Remove(&P.C[v-1], u);
					Remove(&P.R[u-1], v);

					int vernum = G.vernum;
					int Pindex = addVer(&G, P);
					addEdge(&G, Aindex, Pindex);

					CloseSet Pcopy = copyCloseSet(P);
					addVer_index(&GA, Pcopy, Pindex);

					if(G.vernum > vernum)
						addVer_index(&res, P, Pindex);
				}
			}
			else if( c[v-1] > 0)
			{
				m = 0;
				k[0] = c[v-1];
				k[1] = v;
				int flag = 1;
				if( r[k[0]-1] != k[1] )
					flag = 0;
				else
				{
					while(k[m+1] != k[0])
					{
						m++;
						k[m+1] = r[k[m]-1];
						if(k[m+1] <= 0)
						{
							flag = 0;
							break;
						}
						else
						{
							if( k[m] != c[k[m+1]-1])
							{
								flag = 0;
								break;
							}
						}
					}
					m++;
				}
				if(flag == 1)
				{
					CloseSet P = copyCloseSet(A);
					for(int s = 0; s < m; s++)
					{
						c[k[s]-1] = -2;
						AddElement(&P.I, k[s]);
						Remove(&P.R[k[s]-1], k[s+1]);
						Remove(&P.C[k[s+1]-1], k[s]);
					}
	
					int vernum = G.vernum;
					int Pindex = addVer(&G, P);
					addEdge(&G, Aindex, Pindex);

					CloseSet Pcopy = copyCloseSet(P);
					addVer_index(&GA, Pcopy, Pindex);

					if(G.vernum > vernum)
						addVer_index(&res, P, Pindex);
				}
				else
					c[v-1] = -2;
			}
		}
		for(int u = 1; u <= n; u++)
		{
			if( r[u-1] == 0 )
			{
				CloseSet P = copyCloseSet(A);
				AddElement(&P.I, u);

				int vernum = G.vernum;
				int Pindex = addVer(&G, P);
				addEdge(&G, Aindex, Pindex);

				CloseSet Pcopy = copyCloseSet(P);
				addVer_index(&GA, Pcopy, Pindex);

				if(G.vernum > vernum)
					addVer_index(&res, P, Pindex);
			}
		}

		vertex* v = res.verhead->next;
		res.verhead->next = v->next;
		free(v);
		res.vernum--;

		printf("the number of inseparable edge: %d\n", GA.vernum);

		if(GA.vernum == 1)
		{
			ineqnum++;
			fprintf(sysfile, "(%d, %d, 1)\n", ineqnum, GA.verhead->next->index);
			fprintf(sysfile, "(%d, %d, -1)\n", ineqnum, Aindex);
			numdata = numdata + 2;
		}
		else if(GA.vernum > 1)
		{
			vertex* P = GA.verhead->next;
			vertex* Q = GA.verhead->next;
			while(P->next != NULL)
			{
				Q = P->next;
				while(Q != NULL)
				{
					CloseSet ComClose = combineClose(P->A, Q->A);

					int vernum = G.vernum;
					int Comindex = addVer(&G, ComClose);

					if(G.vernum > vernum)
						addVer_index(&res, ComClose, Comindex);

					ineqnum++;
					fprintf(sysfile, "(%d, %d, 1)\n", ineqnum, P->index);
					fprintf(sysfile, "(%d, %d, 1)\n", ineqnum, Q->index);
					fprintf(sysfile, "(%d, %d, -1)\n", ineqnum, Comindex);
					fprintf(sysfile, "(%d, %d, -1)\n", ineqnum, Aindex);
					numdata = numdata + 4;

					Q = Q->next;
				}
				P = P->next;
			}
		}
		
		cout << endl;

		freeGraph(&GA);
	}
	fclose(sysfile);
	fclose(confile);

	printf("inequality number: %d\n", ineqnum);

	fdisplayVer(verfile, G);
	fdisplayEdge(edgefile, G);
	fclose(verfile);
	fclose(edgefile);

	FILE* numfile = fopen("DataNum.txt","w");
	fprintf(numfile,"%d %d %d", ineqnum, G.vernum, numdata);
	fclose(numfile);

	return 0;
}

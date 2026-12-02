/*
 * Created by: Yan-Feng Xie and Rui-Juan Jing
 * Contact: rjing@ujs.edu.cn
 */

#include "close.h"

CloseSet makeCloseSet(int n)
{
	CloseSet A;
	A.n = n;
	A.I = makeSet(n);
	A.R = (Set*)malloc(n * sizeof(Set));
	A.C = (Set*)malloc(n * sizeof(Set));
	for(int i = 1; i <= n; i++)
	{
		A.R[i-1] = makeSet(n);
		A.C[i-1] = makeSet(n);
		for(int k = 1; k <= n; k++)
		{
			if(k != i )
			{
				AddElement(&A.R[i-1], k);
				AddElement(&A.C[i-1], k);
			}
		}
	}
	return A;
}

CloseSet makeLeast(int n)
{
	CloseSet A;
	A.n = n;
	A.I = makeSet(n);
	A.R = (Set*)malloc(n * sizeof(Set));
	A.C = (Set*)malloc(n * sizeof(Set));
	for(int i = 1; i <= n; i++)
	{
		A.R[i-1] = makeSet(n);
		A.C[i-1] = makeSet(n);
	}
	return A;
}

CloseSet copyCloseSet(CloseSet A)
{
	CloseSet copy = makeLeast(A.n);
	copy.I = copySet(A.I);
	for(int i = 0; i < copy.n; i++)
	{
		copy.C[i] = copySet(A.C[i]);
		copy.R[i] = copySet(A.R[i]);
	}
	return copy;
}

CloseSet Set2Close(Set S, int n)
{
	CloseSet A = makeLeast(n);
	for(int k = 1; k <= n * n; k++)
	{
		int i = (k - 1)/n + 1;
		int j = (k - 1)%n + 1;
		if( IsIn(S, k) )
		{
			if(i == j)
				AddElement(&A.I, i);
		}
		else
		{
			if(i != j)
			{
				AddElement(&A.R[i - 1], j);
				AddElement(&A.C[j - 1], i);
			}
		}
	}

	return A;
}

Set Close2Set(CloseSet A)
{
	int n = A.n;
	Set S = makeSet(n * n);
	for(int i = 0; i < n; i++)
	{
		for(int j = 0; j < n; j++)
		{
			if(i != j)
			{
				if( !IsIn(A.R[i],j+1) )
				{
					int k = i * n + j + 1;
					AddElement(&S, k);
				}
			}
		}
	}
	for(int j = 0; j < A.I.size; j++)
	{
		int k = (A.I.data[j]-1) * n + A.I.data[j];
		AddElement(&S,k);
	}
	return S;
}

void displayCloseSet(CloseSet A)
{
	printf("Diags:");
	display(A.I);
	for(int i = 1; i <= A.n; i++)
	{
		printf("%d col:",i);
		display(A.C[i-1]);
	}
	for(int i = 1; i <= A.n; i++)
	{
		printf("%d row:",i);
		display(A.R[i-1]);
	}
}

int equalCloseSet(CloseSet P, CloseSet Q)
{
	if(P.n != Q.n)
		return 0;
	else
	{
		if( !IsEqual(P.I, Q.I) )
			return 0;
		for(int i = 0; i < P.n; i++)
		{
			if( !IsEqual(P.C[i],Q.C[i]) )
				return 0;
		}
	}
	return 1;
}

void Accord(CloseSet A, int* c, int* r)
{
	for(int i = 1; i <= A.n; i++)
	{
		if( IsIn(A.I,i) )
			c[i-1] = 0;
		else
		{
			if(A.C[i-1].size > 1)
				c[i-1] = -1;
			else
				c[i-1] = A.C[i-1].data[0];
		}

	}
	for(int j = 1; j <= A.n; j++)
	{
		if(A.R[j-1].size == 0)
		{
			if( !IsIn(A.I,j) )
				r[j-1] = 0;
			else
				r[j-1] = -1;
		}
		else if(A.R[j-1].size == 1)
			r[j-1] = A.R[j-1].data[0];
		else
			r[j-1] = -1;
	}
}

CloseSet combineClose(CloseSet A, CloseSet B) // A.n = B.n
{
	CloseSet comS = makeLeast(A.n);
	comS.I = Combine(A.I, B.I);
	for(int i = 0; i < A.n; i++)
	{
		comS.C[i] = Intersect(A.C[i], B.C[i]);
		comS.R[i] = Intersect(A.R[i], B.R[i]);
	}

	Set NeedCheck = makeSet(A.n);
	for(int i = 1; i <= A.n; i++)
	{
		if( !IsIn(comS.I, i) )
		{
			NeedCheck.data[NeedCheck.size] = i;
			NeedCheck.size++;
		}
	}

	int flag = 1;
	while(flag != 0)
	{
		flag = 0;
		for(int i = 0; i < NeedCheck.size; i++)
		{
			int v0 = NeedCheck.data[i];
			if(comS.C[v0-1].size == 0)
			{
				flag = 1;
				AddElement(&comS.I, v0);
				Remove(&NeedCheck, v0);
				for(int k = 0; k < comS.R[v0-1].size; k++)
				{
					int v = comS.R[v0-1].data[k];
					Remove(&comS.C[v-1], v0);
				}
				freeSet(&comS.R[v0-1]);
				comS.R[v0-1] = makeSet(comS.n);
				break;
			}
		}
	}


	return comS;
}

void freeClose(CloseSet* A)
{
	if(A != NULL)
	{
		freeSet(&A->I);
		for(int i = 0; i < A->n; i++)
		{
			freeSet(&A->C[i]);
			freeSet(&A->R[i]);
		}
	}
}

int CheckVar(CloseSet A)
{
	if(A.I.size == 0)
	{
		int count = 0;
		for(int k = 0; k < A.n; k++)
		{
			if(A.C[k].size == A.n - 2)
				count++;
			else if(A.C[k].size < A.n - 2)
				return 0;
		}
		if(count == 1)
			return 2;
	}
	else if(A.I.size == 1)
	{
		int w = A.I.data[0];
		for(int k = 0; k < A.n; k++)
		{
			if(k != w - 1)
			{
				if(A.C[k].size < A.n - 2)
					return 0;
			}
			else
			{
				if(A.C[k].size < A.n - 1)
					return 0;
			}
		}
		return 1;
	}
	else if(A.I.size == A.n)
		return 3;
	else
		return 0;

	return 0;
}

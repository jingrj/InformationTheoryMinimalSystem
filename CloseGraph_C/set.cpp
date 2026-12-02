/**/
#include "set.h"

Set makeSet(int MaxSize)
{
	Set S;
	S.size = 0;
	S.MaxSize = MaxSize;
	S.data = (int*)malloc(MaxSize * sizeof(int));
	return S;
}

void AddElement(Set* S, int a)
{
	int i;
	for(i = 0; i < S->size; i++)
	{
		if(S->data[i] == a)
			break;
	}
	if(i == S->size)
	{
		S->data[S->size] = a;
		S->size++;
	}
}

int IsIn(Set S, int a)
{
	for(int i = 0; i < S.size; i++)
	{
		if(S.data[i] == a)
			return 1;
	}
	return 0;
}

Set Combine(Set S1, Set S2) //S1 and S2's MaxSize are same and the combination's MaxSize is also the same number
{
	Set comS = makeSet(S1.MaxSize);
	for(int i = 0; i < S1.size; i++)
	{
		comS.data[i] = S1.data[i];
		comS.size++;
	}
	for(int i = 0; i < S2.size; i++)
	{
		if( !IsIn(S1, S2.data[i]))
		{
			comS.data[comS.size] = S2.data[i];
			comS.size++;
		}
	}

	return comS;
}

Set Intersect(Set S1, Set S2)
{
	Set interS = makeSet(S1.MaxSize);
	for(int i = 0; i < S1.size; i++)
	{
		if( IsIn(S2, S1.data[i]) )
		{
			interS.data[interS.size] = S1.data[i];
			interS.size++;
		}
	}

	return interS;
}

void Remove(Set* S, int a)
{
	if(S == NULL || S->size == 0 || S->data == NULL)
		return ;

	int i;
	for( i = 0; i < S->size; i++)
	{
		if(S->data[i] == a)
			break;
	}

	if( i < S->size )
	{
		for(int j = i; j < S->size; j++)
			S->data[j] = S->data[j + 1];
		S->size--;
	}
}

Set copySet(Set S)
{
	Set cS = makeSet(S.MaxSize);
	cS.size = S.size;
	for(int i = 0; i < S.size; i++)
		cS.data[i] = S.data[i];

	return cS;
}

void display(Set S)
{
	printf("{");
	for(int i = 0; i < S.size; i++)
	{
		printf(" %d,", S.data[i]);
	}
	printf("} \n");
}

void fdisplay(FILE* file, Set S)
{
	fprintf(file, "{ ");
	if(S.size != 0)
	{
		for(int i = 0; i < S.size - 1; i++)
		{
			fprintf(file, "%d, ", S.data[i]);
		}
		fprintf(file, "%d}\n", S.data[S.size - 1]);
	}
	else
	{
		fprintf(file, "}\n");
	}
}
int Subset(Set S1, Set S2)//S1 is in S2 or not
{
	for(int i = 0; i < S1.size; i++)
	{
		if( !IsIn(S2, S1.data[i]) )
			return 0;
	}
	return 1;
}

Dual makeDual(int MaxSize)
{
	Dual D;
	D.size = 0;
	D.row = (int*)malloc(MaxSize * sizeof(int));
	D.col = (int*)malloc(MaxSize * sizeof(int));
	D.MaxSize = MaxSize;

	return D;
}

void AddElement_Dual(Dual* D, int row, int col)
{
	int i;
	for(i = 0; i < D->size; i++)
	{
		if(D->row[i] == row && D->col[i] == col)
			break;
	}
	if(i == D->size)
	{
		D->row[D->size] = row;
		D->col[D->size] = col;
		D->size++;
	}
}

int IsIn_Dual(Dual D, int row, int col)
{
	for(int i = 0; i < D.size; i++)
		if(D.row[i] == row && D.col[i] == col)
			return 1;
	return 0;
}

void display_Dual(Dual D)
{
	printf("{");
	for(int i = 0; i < D.size; i++)
		printf(" (%d, %d),", D.row[i], D.col[i]);
	printf("}\n");
}

void ClearDual(Dual* D)
{
	D->size = 0;
	free(D->row);
	free(D->col);
	D->row = (int*)malloc(D->MaxSize * sizeof(int));
	D->col = (int*)malloc(D->MaxSize * sizeof(int));
}

void dual2set(Set* S, Dual D, int n)
{
	S->size = D.size;
	for(int i = 0; i < D.size; i++)
	{
		S->data[i] = n * (D.row[i] - 1)+ D.col[i];
	}
}

void set2dual(Dual* D, Set S, int n)
{
	D->size = S.size;
	for(int i = 0; i < S.size; i++)
	{
		D->row[i] = (S.data[i] - 1)/n + 1;
		D->col[i] = (S.data[i] - 1)%n + 1;
	}

}

int set2int(Set S)
{
	int a = 0;
	for(int i = 0; i < S.size; i++)
		a = a + pow(2, S.data[i] - 1);

	return a;
}

int IsEqual(Set S1, Set S2)
{
	int a1 = set2int(S1);
	int a2 = set2int(S2);
	if(a1 == a2)
		return 1;
	else
		return 0;
}

void Closure(Dual* CloseD, Dual D, int n)
{
	for(int k = 0; k < D.size; k++)
		AddElement_Dual(CloseD, D.row[k], D.col[k]);

	Set cDone = makeSet(n);
	Set aDone = makeSet(n);

	int cflag = 1;
	int cAdd = 0;
	int aAdd = 0;

	while(1)
	{
		cAdd = 0;
		aAdd = 0;
		for(int k = 1; k <= n; k++)
		{
			if( !IsIn(cDone, k) )
			{
				cflag = 1;
				for(int s = 1; s <= n; s++)
				{
					if(s != k)
					{
						if( !IsIn_Dual(*CloseD, s, k) )
						{
							cflag = 0;
							break;
						}
					}
				}
				if(cflag == 1)
				{
					for(int s = 1; s <= n; s++)
						AddElement_Dual(CloseD, k, s);
					AddElement(&cDone, k);
					AddElement(&aDone, k);
					cAdd++;
				}
			}
		}
		for(int k = 1; k <= n; k++)
		{
			if( !IsIn(aDone, k) )
			{
				if( IsIn_Dual(*CloseD, k, k) )
				{
					for(int s = 1; s <= n; s++)
					{
						if(s != k)
						{
							AddElement_Dual(CloseD, k, s);
						}
					}
					AddElement(&aDone, k);
					aAdd++;
				}
			}
		}
		if(cAdd == 0 && aAdd == 0)
			break;
	}

}
/*
void Closure_Add(Dual* CloseD, Dual D, int row, int col, int n, int* type)//D is a close set
{
	type[0] = 1;

	for(int k = 0; k < D.size; k++)
		AddElement_Dual(CloseD, D.row[k], D.col[k]);
	AddElement_Dual(CloseD, row, col);
	display_Dual(*CloseD);

	int count = 0;
	int lastcount = 0;
	int lastadd = 0;
	Set cDone = makeSet(n);
	int s;

	if(row == col)
	{
		int addnum = 0;
		lastadd = row;
		for(s = 1; s <= n; s++)
		{
			if(s != row)
			{
				if( !IsIn_Dual(D, row, s) )
				{
					AddElement_Dual(CloseD, row, s);
					count++;
					lastadd = s;
				}
			}
		}
		if(count > 1)
			type[0] = 2;
		if(count != 0)
			addnum++;

		if(type[0] == 1)
		{
			while(1)
			{
				int cadd = 0;
				for(int i = 1; i <= n; i++)
				{
					count = 0;
					if( !IsIn(cDone, i) )
					{
						int cflag = 1;
						for(int j = 1; j <= n; j++)
						{
							if(j != i)
							{
								if( !IsIn_Dual(*CloseD, j, i) )
								{
									cflag = 0;
									break;
								}
							}
						}
						if(cflag == 1)
						{
							cadd++;
							AddElement(&cDone, i);
							if( !IsIn_Dual(*CloseD, i, i) )
							{
								AddElement_Dual(CloseD, i, i);
								addnum++;
								for(s = 1; s <= n; s++)
								{
									if(s != i)
									{
										if( !IsIn_Dual(*CloseD, i, s) )
										{
											AddElement_Dual(CloseD, i, s);
											count++;
											lastadd = s;
										}
									}
								}
							}
							lastcount = count;
						}
					}
					if(count > 1)
					{
						type[0] = 2;
						break;
					}
				}
				if(cadd == 0 || type[0] == 2)
				{
					break;
				}
			}
			if(type[0] == 1)
			{
				if(addnum > 0)
				{
					if(lastadd != row)
						type[0] = 2;
					else
					{
						int cflag = 1;
						for(int j = 1; j <= n; j++)
						{
							if(j != row)
							{	
								if( !IsIn_Dual(*CloseD, j, row) )
								{
									cflag = 0;
									break;
								}
							}
						}
						if( cflag == 0 )
							type[0] = 2;
					}
				}
			}
		}
	}
	else
	{
		int addnum = 0;
		lastadd = row;
		lastcount = 0;
		while(1)
		{
			int cadd = 0;
			for(int i = 1; i <= n; i++)
			{
				count = 0;
				if( !IsIn(cDone, i) )
				{
					int cflag = 1;
					for(int j = 1; j <= n; j++)
					{
						if( j != i)
						{
							if( !IsIn_Dual(*CloseD, j, i) )
							{
								cflag = 0;
								break;
							}
						}
					}
					if(cflag == 1)
					{
						cadd++;
						AddElement(&cDone, i);
						if( !IsIn_Dual(*CloseD, i, i) )
						{
							AddElement_Dual(CloseD, i, i);
							addnum++;
							lastadd = i;
							for(s = 1; s <= n; s++)
							{
								if(s != i)
								{
									if( !IsIn_Dual(*CloseD, i, s) )
									{
										AddElement_Dual(CloseD, i, s);
										count++;
									}
								}
							}
						}
						lastcount = count;
					}
					if(count > 1)
					{
						type[0] = 2;
						break;
					}
				}
			}
			if(cadd == 0 || type[0] == 2)
			{
				break;
			}
		}
		printf("%d %d %d\n", type[0], lastcount, lastadd);
		if(type[0] == 1)
		{
			if(lastcount != 0)
			{
				type[0] = 2;
			}
			else
			{
				if(lastadd != row)
					type[0] = 2;
			}
		}
	}
}
*/

void Closure_Add(Dual* CloseD, Dual D, int row, int col, int n, int* type)//D is a close set
{	type[0] = 1;

	for(int k = 0; k < D.size; k++)
		AddElement_Dual(CloseD, D.row[k], D.col[k]);
	AddElement_Dual(CloseD, row, col);

	int* Done = (int*)malloc((n+1) * sizeof(int));
	int m = 0;

	int count = 0;
	int cflag = 0;

	if(row == col)
	{
		Done[m] = row;
		m++;
		for(int j = 1; j <= n; j++)
		{
			if(j != row)
			{
				if( !IsIn_Dual(D,row,j) )
				{
					count++;
					if(count > 1)
					{
						type[0] = 2;
						return ;
					}
					AddElement_Dual(CloseD, row, j);
					Done[m] = j;
				}
			}
		}
		if(count == 0)
			return ;
		while(1)
		{
			cflag = 1;
			for(int i = 1; i <= n; i++)
			{
				if(i != Done[m])
				{
					if( !IsIn_Dual(*CloseD, i, Done[m]) )
					{
						cflag = 0;
						break;
					}
				}
			}
			if(cflag == 0)
			{
				type[0] = 2;
				return ;
			}
			if( IsIn_Dual(D,Done[m],Done[m]))
			{
				type[0] = 2;
				return;
			}
			if( Done[m] == row)
				return;
			AddElement_Dual(CloseD, Done[m], Done[m]);
			count = 0;
			for(int j = 1; j <= n; j++)
			{
				if(j != Done[m])
				{
					if( !IsIn_Dual(D,Done[m],j) )
					{
						count++;
						if(count > 1)
						{
							type[0] = 2;
							return;
						}
						AddElement_Dual(CloseD, Done[m], j);
						Done[m+1] = j;
					}
				}
			}
			if(count == 0)
			{
				type[0] = 2;
				return ;
			}
			m++;
		}
	}
	else
	{
		Done[m] = col;
		cflag = 1;
		for(int i = 1; i <= n; i++)
		{
			if(i != Done[m])
			{
				if( !IsIn_Dual(*CloseD, i, Done[m]) )
				{
					cflag = 0;
					break;
				}
			}
		}
		if(cflag == 0)
			return ;
		if( IsIn_Dual(D,Done[m],Done[m]) )
			return ;
		AddElement_Dual(CloseD, Done[m], Done[m]);
		count = 0;
		for(int j = 1; j <= n; j++)
		{
			if(j != Done[m])
			{
				if(!IsIn_Dual(D, Done[m], j))
				{
					count++;
					if(count > 1)
					{
						type[0] = 2;
						return ;
					}
					AddElement_Dual(CloseD, Done[m], j);
					Done[m+1] = j;
				}
			}
		}
		m++;
		while(1)
		{
			cflag = 1;
			for(int i = 1; i <= n; i++)
			{
				if(i != Done[m])
				{
					if( !IsIn_Dual(*CloseD, i, Done[m]) )
					{
						cflag = 0;
						break;
					}
				}
			}
			if(cflag == 0)
			{
				type[0] = 2;
				return ;
			}
			if( IsIn_Dual(D,Done[m],Done[m]))
			{
				type[0] = 2;
				return;
			}
			AddElement_Dual(CloseD, Done[m], Done[m]);
			count = 0;
			for(int j = 1; j <= n; j++)
			{
				if(j != Done[m])
				{
					if( !IsIn_Dual(D,Done[m],j) )
					{
						count++;
						if(count > 1)
						{
							type[0] = 2;
							return;
						}
						AddElement_Dual(CloseD, Done[m], j);
						Done[m+1] = j;
					}
				}
			}
			if(count == 0)
			{
				type[0] = 2;
				return ;
			}
			if(count == 1 && Done[m] == row)
				return ;
			m++;
		}
	}
}

void freeSet(Set* S)
{
	if(S != NULL)
	{
		if(S->data != NULL)
		{
			free(S->data);
		}
		S->size = 0;
	}
}

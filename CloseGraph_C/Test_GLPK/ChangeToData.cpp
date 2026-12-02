/*
 * Created by: Yan-Feng Xie and Rui-Juan Jing
 * Contact: rjing@ujs.edu.cn
 */

#include "stdio.h"
#include "stdlib.h"
#include <iostream>
#include <time.h>
#include <math.h>
#include <string.h>
#include <fstream>

using namespace std;

/***********get number from file**********/
ifstream file;

double get_num()
{
	char ch = ' ';
	double tmp_num = 0;
	bool isnumber = false;
	bool tmp_neg = false;
	bool decimal = false;
	int dec_len = 0;
	for (; (!file.eof()) && (isspace(ch)); file.get(ch));
	while (!file.eof()){
		if (isdigit(ch)){
			if (decimal) dec_len++;
			tmp_num = tmp_num * 10 + ch - 48;
			isnumber = true;
		}else if (ch == '-') tmp_neg = true;
		else if (ch == '.')	decimal = true;
		else if (isspace(ch) || ch == ',' || ch == ')') break;
		else if (ch == '(') ;
		else{
			cout << "error: unknown identifier \'" << ch << "\'." << endl;
			exit(1);
		}
		file.get(ch);
	}
	if (!isnumber){
		cout << "error: input file is incomplete, please check the size of data." << endl;
		exit(1);
	}
	if (tmp_neg) tmp_num = -tmp_num;
	if (dec_len > 0) tmp_num /= pow((double)10, dec_len);
	return tmp_num;

}
/******************************************/
int main(int argc, char *argv[]){

	file.open(argv[1]);

	int rows = (int)get_num();
	int cols = (int)get_num();
	int NumData = (int)get_num();

	int* rowindex = (int*)malloc( NumData * sizeof(int) );
	int* colindex = (int*)malloc( NumData * sizeof(int) );
	int* data = (int*)malloc( NumData * sizeof(int) );

	int rmNumData = 0;

	for(int k = 0; k < NumData; k++)
	{
		rowindex[rmNumData] = (int)get_num();
		colindex[rmNumData] = (int)get_num() - 1;
		data[rmNumData] = (int)get_num();
		if(colindex[rmNumData] != 0)
		{
			rmNumData++;
		}
	}
	file.close();

	file.open(argv[2]);
	int n = (int)get_num();
	int Anum = n;
	int Bnum = n * (n - 1);
	int coni;
	int* conA = (int*)malloc( Anum * sizeof(int) );
	int* conB = (int*)malloc( Bnum * sizeof(int) );
	int Acount = 0;
	int Bcount = 0;

	int connum = Anum + Bnum + 1;

	char ch = ' ';

	for(int k = 0; k < connum; k++)
	{
		file.get(ch);
		if(ch == 'A')
		{
			conA[Acount] = (int)get_num() - 1;
			Acount++;
		}
		if(ch == 'B')
		{
			conB[Bcount] = (int)get_num() - 1;
			Bcount++;
		}
		if(ch == '1')
			coni = (int)get_num() - 1;
	}
	file.close();

	FILE* Data = fopen("Data.dat","w");

	fprintf(Data, "param varnum:= %d;\n", cols - 1);
	fprintf(Data, "param ineqnum:= %d;\n\n", rows);

	fprintf(Data, "param Anum:= %d;\n", Anum);
	fprintf(Data, "param Bnum:= %d;\n", Bnum);
	fprintf(Data, "param coni:= %d;\n\n", coni);

	fprintf(Data, "param conA:=\n");
	for(int i = 0; i < Anum; i++)
	{
		fprintf(Data, "%d %d\n", i+1, conA[i]);
	}
	fprintf(Data, ";\n\n");

	fprintf(Data, "param conB:=\n");
	for(int i = 0; i < Bnum; i++)
	{
		fprintf(Data, "%d %d\n", i+1, conB[i]);
	}
	fprintf(Data, ";\n\n");

	fprintf(Data, "set Position:=\n");
	for(int i = 0; i < rmNumData; i++)
	{
		fprintf(Data, "(%d,%d)\n",rowindex[i],colindex[i]);
	}
	fprintf(Data, ";\n\n");

	fprintf(Data, "param Data:=\n");
	for(int i = 0; i < rmNumData; i++)
	{
		fprintf(Data, "%d,%d %d\n",rowindex[i],colindex[i], data[i]);
	}
	fprintf(Data, ";\n\n");

	fprintf(Data, "end;\n");

	return 0;
}

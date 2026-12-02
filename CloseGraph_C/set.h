/*
 * Created by: Yan-Feng Xie and Rui-Juan Jing
 * Contact: rjing@ujs.edu.cn
 */

#ifndef SET_H
#define SET_H

#include "stdio.h"
#include "stdlib.h"
#include <iostream>
#include <math.h>

typedef struct Set{
	int size;
	int* data;
	int MaxSize;
}Set;

typedef struct Dual{
	int size;
	int* row;
	int* col;
	int MaxSize;
}Dual;

Set makeSet(int MaxSize);

void AddElement(Set* S, int a);

int IsIn(Set S, int a);

void Remove(Set* S, int a);

Set copySet(Set S);

Set Combine(Set S1, Set S2);

Set Intersect(Set S1, Set S2);

void display(Set S);

void fdisplay(FILE* file, Set S);

int Subset(Set S1, Set S2);

Dual makeDual(int Maxsize);

void AddElement_Dual(Dual* D, int row, int col);

int IsIn_Dual(Dual D, int row, int col);

void display_Dual(Dual D);

void ClearDual(Dual* D);

void set2dual(Dual* D, Set S, int n);

void dual2set(Set* S, Dual D, int n);

int IsEqual(Set S1, Set S2);

void Closure(Dual* CloseD, Dual D, int n);

void Closure_Add(Dual* CloseD, Dual D, int row, int col, int n, int* type);

void freeSet(Set* S);

#endif

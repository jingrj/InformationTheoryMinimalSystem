/*
 * Created by: Yan-Feng Xie and Rui-Juan Jing
 * Contact: rjing@ujs.edu.cn
 */

#ifndef CLOSE_H
#define CLOSE_H

#ifndef SET_H
#include "set.h"
#endif

typedef struct CloseSet{
	int n;
	Set I;  //the indexes of diags in CloseSet
	Set* C; //the row indexes of elements in each col and not in CloseSet
	Set* R; //the col indexes of elements in each row and not in CloseSet
}CloseSet;

CloseSet makeCloseSet(int n); // make a close set equal to empty set

CloseSet makeLeast(int n); // make a close set which has no data

CloseSet copyCloseSet(CloseSet A);

CloseSet Set2Close(Set S, int n);

Set Close2Set(CloseSet A);

void displayCloseSet(CloseSet A);

int equalCloseSet(CloseSet P, CloseSet Q);// 1 means equal, 0 means inequal

void Accord(CloseSet A, int* c, int* r);

CloseSet combineClose(CloseSet A, CloseSet B); // A.n = B.n

void freeClose(CloseSet* A);

int CheckVar(CloseSet A);

#endif

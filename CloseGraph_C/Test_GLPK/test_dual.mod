# Created by: Yan-Feng Xie and Rui-Juan Jing
# Contact: rjing@ujs.edu.cn

param varnum;
param ineqnum;

param Anum;
param Bnum;

param Acoef;
param Bcoef;

set Position,dimen 2;

param Data{Position};

param conA{k in 1..Anum};
param conB{k in 1..Bnum};
param coni;

set A_value := setof{k in 1..Anum} conA[k];
set B_value := setof{k in 1..Bnum} conB[k];
set Others := setof{i in 1..varnum: i not in A_value and i not in B_value and i!= coni} i;

var y{i in 1..ineqnum} >= 0;
var a{k in 1..Anum} >= 0;
var b{k in 1..Bnum} >= 0;
var e >= 0;

maximize obj: e;
s.t.
ca: sum{k in 1..Anum} a[k] <= Acoef;
cb: sum{k in 1..Bnum} b[k] <= Bcoef;
c1{k in 1..Anum}: sum{(i,conA[k]) in Position} Data[i,conA[k]] * y[i] - a[k] <= 0;
c2{k in 1..Bnum}: sum{(i,conB[k]) in Position} Data[i,conB[k]] * y[i] - b[k] <= 0;
c3: sum{(i,coni) in Position} Data[i,coni] * y[i] + e <= 0;
c4{j in Others}: sum{(i,j) in Position} Data[i,j] * y[i] <= 0;

solve;

end;


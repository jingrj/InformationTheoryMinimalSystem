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

param conA{a in 1..Anum};
param conB{b in 1..Bnum};
param coni;

var x{j in 1..varnum} >= 0;
var A >= 0;
var B >= 0;

minimize obj: Acoef * A + Bcoef * B;
s.t.
e{j in 1..ineqnum}: sum{(j,i) in Position} Data[j,i]*x[i] >= 0;
cA{a in 1..Anum}: x[conA[a]] <= A;
cB{b in 1..Bnum}: x[conB[b]] <= B;
ci: x[coni] >= 1;

solve;

end;


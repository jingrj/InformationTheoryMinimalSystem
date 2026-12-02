# Created by: Yan-Feng Xie and Rui-Juan Jing
# Contact: rjing@ujs.edu.cn

all: change

change:
	g++ ChangeToData.cpp -o Change

testchange:
	./Change ../system.txt ../constraint.txt 

test:
	time glpsol -m test.mod -d ../Data.dat target.dat -o target.so

testdual:
	time glpsol -m test_dual.mod -d ../Data.dat target.dat -o target.so


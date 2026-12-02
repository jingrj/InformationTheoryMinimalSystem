# Created by: Yan-Feng Xie and Rui-Juan Jing
# Contact: rjing@ujs.edu.cn

DataNum_FILE := DataNum.txt

all: Sys

Sys:
	g++ main.cpp set.cpp close.cpp closegraph.cpp -o makeSys

GetData: clean
	./makeSys $(n) set.txt edge.txt system.txt constraint.txt
	bash add.sh DataNum.txt system.txt
	./Test_GLPK/Change system.txt constraint.txt 

clean:
	rm -f set.txt edge.txt system.txt constraint.txt Data.dat DataNum.txt

#the command of Get Data is 'make n=(set number)' GetData to get a file named 'Data.dat'

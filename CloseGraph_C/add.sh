#!/bin/bash
# Created by: Yan-Feng Xie and Rui-Juan Jing
# Contact: rjing@ujs.edu.cn

DataNum_FILE=$1
System_FILE=$2

sed -i "1i $(cat $DataNum_FILE)" $System_FILE

#ifndef CLION1_SOLUTION_H
#define CLION1_SOLUTION_H

#include <vector>
#include "node.h"
#include"supplier.h"
class node;

using namespace  std;

class node;
class supplier;

class solution {

    //记录路径


public:
//记录一个时期的补货节点
    vector<vector<vector<int>>> routes;
    vector<vector<int>>   currentcapacity;    //表示每条路径已经装了多少
    double transcost;
    double inventorycost;
    double sellbenefit;

    int goodornot(solution hope2, vector<node> retailers1, vector<node> retailers2, supplier zero);

    void construction();

//计算目标函数
    double onetimetrans(int t, vector<node> retailers); //某一个决策时期t的运输成本， t =1 2.。。。
    double sumtrans(int T, vector<node> retailers); //总决策时期T内总的运输成本， t = 1  2
    double sumallbenefit(supplier zero, vector<node> retailers);

    //扰动算子
   void LNS(int vehiclenum,int times,vector<node> retailers,int maxcapacity);

    void tobeshort(int vehiclenum, int times,vector<node> retailers, supplier zero);
    void init(vector<node> &retailers,int times,int vnum); // 根据 solution里面的解






};






#endif
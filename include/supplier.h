#ifndef CLION1_SUPPLIER_H
#define CLION1_SUPPLIER_H

#include<istream>
#include<vector>
#include<list>
#include"node.h"
#include "solution.h"
using namespace std;

class node;
class solution;

class supplier{
    //存储坐标，node数量，决策周期，数量，和车辆的承载力，数量
public:
    int id ;
    int x,y;
    int num;
    int T;
    int S;
    int k;
    int capacity; //车辆最大承载力
    vector<double> distance;
    vector<vector<int>> y0; // t阶段，k辆车是否被使用


    friend istream &operator>>(istream &in, supplier &zero);
    void  createdistance(vector<node>& retailers);                                   //计算距离
    int insert(vector<node> &retailers, solution &hope,int t);            //生成t时期的路径
    double suminventorycost(vector<node> retailers);
    void updatey0(vector<node> retailers);  //根据新的路径choose更新 y0
    double sumbenefit(vector<node> retailers); //总共的利润

};
#endif
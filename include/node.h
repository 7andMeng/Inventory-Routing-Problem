#ifndef CLION1_NODE_H
#define CLION1_NODE_H

#include <vector>
#include<iostream>
#include <list>
#include "supplier.h"
using namespace std;

class supplier; //因为和supplier那里交叉引用了
class solution;

//节点类
class node {
public:
    int id;  // 0中心仓库   1 2  3零售店
    double x, y;
    int maxlevel;
    int I0;            //I0的水平
    vector<int> demand; //需求        第一个是 t=1 时候的
    vector<int> price;   //价格
    vector<double> distance;   //距离矩阵
    double Icost; //仓库价格，这里考率不变

    vector<int> choose; // 定义节点是否在 路径之内,从车辆 1开始

    vector<vector<int>> yi; //表示每个车辆是否补货，比choose更细致
    vector<vector<double>> remove;   // 时期 车辆  从 这个 移除 获得 的
    vector<vector<double>> insert;

    vector<int> wi;                //消耗变量，只是初始化时候，后续通过 level 和reallevel维护
    vector<int> level;    //当前水平，真实情况的水平，不可以为负，第一项是 t=1时候的水平（随着补货而变化）  都是扣除了需求之后
    vector<int> reallevel; // 可以为负,第1项为 t=1时候的水平（该腐烂还是腐烂）
    vector<int> level0;
    vector<int> reallevel0; //带0的存储还没补货之前的数据
    vector<int> q; //补货量
    vector<int> pai; //倾向参数
    vector<vector<int>>   Ageproduct;       // 存储每个时期对应的不同年龄的产品数量
    vector<vector<int>>  Ageproductconsume; //存储每个时期消耗的部分
    vector<list<int>> route;

    vector<int> currentdemand; //用来维护两个矩阵
    //与初始化有关的值
    vector<int> H;    //对应论文中的h{i，t}
    node();  //需要一个初始化函数 《- 暂未完全实现
    void Distance();//可以在类里给一个map初始化我们的距离

    node(istream&in,int id,int T,int S);//来一个初始化函数

    vector<int> updatereallevel(supplier zero,int t, int q); //不需要 加node了，因为这是node的类

    double oneinventory(int T); //返回一个点的库存成本，输入决策时期
    void determineageproduct(supplier zero, int t, int q);//根据补货时候和补货量维护两个矩阵，确定销售的情况
   double onetimebenefit(int t);//返回一个时期t的利润
   double oneretailerbenefit(int T); //返回一个retailer T 总的利润

};


#endif
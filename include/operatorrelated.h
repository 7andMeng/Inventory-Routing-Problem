//
// Created by Lenovo on 2024/4/6.
//

#ifndef CLION1_OPERATORRELATED_H
#define CLION1_OPERATORRELATED_H


#include <vector>
#include "node.h"
#include "SI.h"
using namespace  std;
class node;
class supplier;

//帮助计算距离的函数   retailers 和 i  和 route 返回 左右的距离
double nodetrans(int i, vector<int> route, vector<node> retailers);
//计算左边和右边
double lefttrans(int i, vector<int> route, vector<node> retailers);
double righttrans(int i, vector<int> route, vector<node> retailers);
//更新shift算子的操作-》 从一个路径中插入，另外一个路径中删去
void shiftinsert(vector<int> id,int p,vector<int> & temp); //插入算子  id从1开始s
void shiftdelete(int k,int i,vector<int> & temp);//删除算子




//插入到最便宜的位置
int cheapest(vector<int> route, vector<node> retailers,int id);
//找到route中最贵的位置
int expensive(vector<int> route, vector<node> retailers);

//构建destroy的集合
void delete1(vector<int> & wait,vector<int> & waittime,vector<int>&route,vector<node>& retailers,int t, int v,solution& hope,int times,int vnum); //从 一个route中找到需要delete的   随机或者  maxcost 后两个参数是 t时期和 第几辆车
//destroy 算子  要更新 yi, choose=>在delete1中实现
int randomdelete(vector<int> &route);
int randomdelte(supplier &hope);
int maxcostdelete(vector<int> &route,vector<node> retailers);
//上面两个的yi是在外面更新的，后面的会在函数里更新，所以把 retailer传进去，用引用(y0在lp前更新就行)
//前两个虽然返回了id，但是 还是在里面删去了，返回的id是放在wait里
int emptyoneperiod(solution &hope,vector<node> & retailers,int vnum, int trand);     //随机选择一个 t 清楚里面所有的
int emptyonevehicle(solution &hope,vector<node> & retailers,int times,int vrand); //随机选一个车辆，清除里面所有的
//以上两个 成功就返回1

//这个是要返回 一个 要删除的vector
int shawremove(solution &hope,vector<node> & retailers,supplier & zero);  //删除一些比较近的cluster，奇怪

//repair 算子  目前都是插入一个，后面可以改成插入两个等等 // 目前 t都是随机选的，后续可以按照按照demand去选行不行
void repair(solution &hope,vector<int> &temp,vector<int> &waittime,int vehiclenum,int times,vector<node>& retailers);
//这里的repair是同一时期的repair
int randomrepair(solution &hope,vector<int> &temp,vector<int> & waittime,int vehiclenum,int times,vector<node> &retailers);
int cheapestrepair(solution &hope,vector<int> &temp,vector<int> & waittime,int vehiclenum,int times,vector<node> &retailers);
//前两个repair还是 插入到 删除前的 t， 但是v可能不一样

int directrepair(solution &hope,vector<int> &temp,vector<int>& waittime,int vehiclenum,int times,vector<node> &retailers); // 不插入进去，直接 pop的repair，直接把那个去掉
int zerorepair(solution &hope,vector<int> &temp,vector<int>& waittime,int vehiclenum,int times,vector<node> &retailers);//在一个决策时期，插入一个新的点

int swaprepair();// 应该也是同一时期的swap，不是同一时期会有问题。在 vector 里找 t 一样 但是 v 不一样的数？
int shawrepair();


//初始化权重 vector
void initdeletescore(vector<double> &weight, vector<double> &score,int deletenum);
void initrepairscore(vector<double> &weight, vector<double> &score,int repairnum);


void f(vector<int> &route,vector<node> retailers);
#endif //CLION1_OPERATORRELATED_H

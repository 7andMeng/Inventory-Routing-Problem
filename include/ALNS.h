//
// Created by Lenovo on 2024/4/11.
//

#ifndef CLION1_ALNS_H
#define CLION1_ALNS_H

#include<istream>
#include<vector>
#include<list>
#include"node.h"
#include "solution.h"
using namespace std;

class node;
class solution;


int LNS(int vehiclenum,int times,vector<node>& retailers,int maxcapacity,solution & hope, supplier & zero, double best,double temp0, double ct);


#endif //CLION1_ALNS_H

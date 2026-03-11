//
// Created by Lenovo on 2024/4/26.
//

#ifndef CLION1_SI_H
#define CLION1_SI_H

#include "node.h"
#include  "gurobi_c++.h"

class node;
class supplier;
using namespace std;

void SI(vector<node>retailers,supplier zero, int &obj0,int trans,int best);
double oneroutetrans(vector<int> route, vector<node> retailers);
#endif //CLION1_SI_H

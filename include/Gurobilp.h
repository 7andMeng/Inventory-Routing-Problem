

#ifndef CLION1_GUROBILP_H
#define CLION1_GUROBILP_H


#include "node.h"
#include  "gurobi_c++.h"

class node;


void lp(vector<node>retailers,supplier zero, int &obj0,int trans,int best,int &test);

#endif //CLION1_GUROBILP_H
